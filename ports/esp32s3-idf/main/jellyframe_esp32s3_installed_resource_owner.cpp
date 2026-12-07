#include "jellyframe_esp32s3_installed_resource_owner.h"

#if JELLYFRAME_SCRIPT_TASK_TEXT_RESOURCE_API
#include "app_runtime/script_task_frame_renderer.h"
#include "script/script_task_worker_runtime.h"

namespace jellyframe_esp32s3 {

void InstalledAppResources::bind_worker_resources(
    jellyframe::ScriptTaskWorkerRuntimeOptions& options) const noexcept {
    options.text_catalog = text_catalog;
    options.image_provider = image_provider;
#if JELLYFRAME_RUNTIME_SHAPED_TEXT_API
    options.shaped_text_binding = shaped_text_binding;
#endif
}

void InstalledAppResources::bind_ui_resources(
    jellyframe::ScriptTaskFrameRendererOptions& options) const noexcept {
    options.text_catalog = text_catalog;
    options.image_provider = image_provider;
#if JELLYFRAME_RUNTIME_SHAPED_TEXT_API
    options.shaped_text_binding = shaped_text_binding;
#endif
}

} // namespace jellyframe_esp32s3
#endif

#if JELLYFRAME_SCRIPT_TASK_TEXT_RESOURCE_API

#include <array>
#include <mutex>
#include <new>
#include <stdexcept>
#include <string>
#include <utility>
#include "render_core/text_backend.h"

namespace jellyframe_esp32s3 {
namespace {

const InstalledResourceSnapshotEntry* find_installed_font(
    const InstalledResourceSnapshot& snapshot, const jellyframe::DeviceBundleFont& metadata) {
    if (metadata.source.back() != '\0' || metadata.family.back() != '\0') return nullptr;
    const std::string_view path(metadata.source.data());
    if (path.size() < 8 || path.substr(path.size() - 8) != ".jffont2") return nullptr;
    std::string normalized;
    if (!resolve_local_resource_url(path, "/", normalized) || normalized != path) return nullptr;
    for (const unsigned char ch : std::string_view(metadata.family.data()))
        if (ch < 0x20) return nullptr;
    const InstalledResourceSnapshotEntry* match = nullptr;
    for (const auto& entry : snapshot.entries) {
        if (entry.url != path) continue;
        if (match || entry.kind != jellyframe::HostResourceKind::Font ||
            entry.bytes.empty() || entry.bytes.size() > kInstalledResourceMaxBytes) return nullptr;
        match = &entry;
    }
    return match;
}

#if JELLYFRAME_RUNTIME_IMAGE_API && defined(CONFIG_JELLYFRAME_ESP32S3_ENABLE_BMP_IMAGE_ADAPTER) && CONFIG_JELLYFRAME_ESP32S3_ENABLE_BMP_IMAGE_ADAPTER
class InstalledSnapshotImageSource final : public jellyframe::RuntimeImageProviderSource {
public:
    InstalledSnapshotImageSource(std::shared_ptr<const InstalledResourceSnapshot> snapshot,
                                 const jellyframe::HostBudgets& budgets,
                                 std::string_view base_url,
                                 BmpImageAdapter::Clock clock)
        : snapshot_(std::move(snapshot)), base_url_(base_url) {
        adapter_.configure(budgets, base_url_, snapshot_ ? &snapshot_->bundle : nullptr, clock);
    }

    std::uint64_t generation() const noexcept override { return 1; }

    bool contains(std::uint32_t handle) const noexcept override {
        std::lock_guard<std::mutex> lock(mutex_);
        for (std::size_t i = 0; i < handle_count_; ++i) if (images_[i].image_handle == handle) return true;
        return false;
    }

    bool resolve(std::string_view package_url,
                 jellyframe::RuntimeResolvedImage& output) const override {
        output = {};
        if (package_url.empty() || package_url.size() > 256) return false;
        try {
            std::string resolved_url;
            if (!resolve_local_resource_url(package_url, base_url_, resolved_url)) return false;
            std::lock_guard<std::mutex> lock(mutex_);
            jellyframe::Node image(jellyframe::NodeType::Element);
            image.tag_name = "img";
            image.attributes["src"] = std::move(resolved_url);
            if (!adapter_.resolve(image, jellyframe::ImageResolveKind::Content, 0, output)) return false;
            for (std::size_t i = 0; i < handle_count_; ++i) if (images_[i].image_handle == output.image_handle) return true;
            if (handle_count_ == images_.size()) { output = {}; return false; }
            images_[handle_count_++] = output;
            return true;
        } catch (const std::bad_alloc&) {
            output = {};
            return false;
        }
    }

#if !JELLYFRAME_SCRIPT_TASK_CANONICAL_TEXT_API
    bool intrinsic_size(std::uint32_t handle, int& width, int& height) const override {
        std::lock_guard<std::mutex> lock(mutex_);
        for (std::size_t i = 0; i < handle_count_; ++i) {
            if (images_[i].image_handle != handle) continue;
            width = images_[i].width;
            height = images_[i].height;
            return width > 0 && height > 0;
        }
        return false;
    }
#endif

    bool preflight() const {
        if (!snapshot_) return false;
        for (const InstalledResourceSnapshotEntry& entry : snapshot_->entries) {
            if (entry.kind != jellyframe::HostResourceKind::Image) continue;
            jellyframe::RuntimeResolvedImage resolved;
            if (!resolve(entry.url, resolved)) return false;
        }
        return true;
    }

    bool paint(jellyframe::FrameBuffer& target,
               const jellyframe::RuntimeImagePaintRequest& request) const override {
        std::lock_guard<std::mutex> lock(mutex_);
        bool known = false;
        for (std::size_t i = 0; i < handle_count_; ++i) known = known || images_[i].image_handle == request.image_handle;
        return known && adapter_.paint(target, request);
    }

#if JELLYFRAME_SCRIPT_TASK_FRACTIONAL_IMAGE_SAMPLING_API
    bool paint_fractional(
        jellyframe::FrameBuffer& target,
        const jellyframe::ImagePaintFractionalRequest& request) const override {
        std::lock_guard<std::mutex> lock(mutex_);
        bool known = false;
        for (std::size_t i = 0; i < handle_count_; ++i) {
            known = known || images_[i].image_handle == request.image_handle;
        }
        return known && adapter_.paint_fractional(target, request);
    }
#endif

private:
    std::shared_ptr<const InstalledResourceSnapshot> snapshot_;
    std::string base_url_;
    mutable std::mutex mutex_;
    mutable BmpImageAdapter adapter_;
    mutable std::array<jellyframe::RuntimeResolvedImage, 16> images_{};
    mutable std::size_t handle_count_ = 0;
};
#endif

} // namespace

bool attach_installed_app_fonts(const InstalledResourceSnapshot& snapshot,
                                jellyframe::AppFontSet& fonts) {
    if (snapshot.fonts.size() > jellyframe::kDeviceBundleMaxFonts) return false;
    // A retained UI task owns a fresh font set for exactly one app instance.
    constexpr std::uint32_t app_instance = 1;
    try {
        for (const auto& metadata : snapshot.fonts) {
            const auto* font = find_installed_font(snapshot, metadata);
            if (!font || !fonts.attach_core_font_view(app_instance, font->bytes.data(),
                    font->bytes.size(), metadata.family.data()).loaded()) return false;
        }
    } catch (const std::bad_alloc&) {
        return false;
    }
    return true;
}

bool create_installed_app_resources(InstalledResourceSnapshot&& snapshot,
                                    const jellyframe::HostBudgets& budgets,
                                    std::string_view entry_path,
                                    const jellyframe::CoreFontResourceView* core_fonts,
                                    std::size_t core_font_count,
                                    std::shared_ptr<const void> core_font_owner,
                                    std::int64_t (*clock)(),
                                    InstalledAppResources::Handle& output) {
#if JELLYFRAME_RUNTIME_IMAGE_API && defined(CONFIG_JELLYFRAME_ESP32S3_ENABLE_BMP_IMAGE_ADAPTER) && CONFIG_JELLYFRAME_ESP32S3_ENABLE_BMP_IMAGE_ADAPTER
    if (!clock) return false;
#else
    (void)clock;
    (void)entry_path;
    // A text-only profile must refuse referenced image resources, not drop them.
    for (const auto& entry : snapshot.entries)
        if (entry.kind == jellyframe::HostResourceKind::Image) return false;
#endif
    if (snapshot.entries.size() > kInstalledResourceSnapshotMaxEntries) return false;
    std::size_t snapshot_bytes = 0;
    for (const auto& entry : snapshot.entries) {
        if (entry.bytes.size() > kInstalledResourceMaxBytes ||
            entry.bytes.size() > budgets.max_resource_bytes ||
            entry.bytes.size() > kInstalledResourceSnapshotMaxBytes - snapshot_bytes) return false;
        snapshot_bytes += entry.bytes.size();
    }
    try {
        auto candidate = std::make_shared<InstalledAppResources>();
        auto owned_snapshot = std::make_shared<InstalledResourceSnapshot>(std::move(snapshot));
        if (!owned_snapshot->rebuild_views()) return false;
        candidate->snapshot = owned_snapshot;

        using namespace jellyframe;
        if (!core_fonts || !core_font_count || !core_font_owner ||
            core_font_count > RuntimeFontCatalog::max_faces ||
            owned_snapshot->fonts.size() > RuntimeFontCatalog::max_faces - core_font_count) return false;
        std::vector<RuntimeFontRegistration> registrations;
        registrations.reserve(core_font_count + owned_snapshot->fonts.size());
        for (std::size_t i = 0; i < core_font_count; ++i) {
            RuntimeFontResource::Handle core_font;
            if (RuntimeFontResource::retain(core_fonts[i].data, core_fonts[i].size,
                                            core_font_owner, core_font) != RuntimeFontStatus::Ready) return false;
            registrations.push_back({std::move(core_font), 0});
        }
        if (owned_snapshot->fonts.size() > kDeviceBundleMaxFonts) return false;
        for (const auto& metadata : owned_snapshot->fonts) {
            const auto* match = find_installed_font(*owned_snapshot, metadata);
            if (!match) return false;
            RuntimeFontResource::Handle resource;
            if (RuntimeFontResource::retain(match->bytes.data(), match->bytes.size(), owned_snapshot, resource) !=
                RuntimeFontStatus::Ready) return false;
            const auto family_hash = normalized_font_family_hash(metadata.family.data());
            registrations.push_back({std::move(resource), family_hash, family_hash});
        }
        if (RuntimeFontCatalog::create(registrations.data(), registrations.size(), candidate->text_catalog) != RuntimeFontStatus::Ready)
            return false;

#if JELLYFRAME_RUNTIME_IMAGE_API && defined(CONFIG_JELLYFRAME_ESP32S3_ENABLE_BMP_IMAGE_ADAPTER) && CONFIG_JELLYFRAME_ESP32S3_ENABLE_BMP_IMAGE_ADAPTER
        auto source = std::make_shared<InstalledSnapshotImageSource>(
            candidate->snapshot, budgets, entry_path, clock);
        if (!source->preflight()) return false;
        if (RuntimeImageProvider::create(std::move(source), candidate->image_provider) !=
                RuntimeImageProviderStatus::Ready) return false;
#endif
        output = std::move(candidate);
        return true;
    } catch (const std::bad_alloc&) {
        return false;
    } catch (const std::length_error&) {
        return false;
    }
}

} // namespace jellyframe_esp32s3
#endif
