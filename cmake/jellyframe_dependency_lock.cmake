# Pinned public dependencies for the JellyFrame Runtime repository boundary.
#
# Keep these values independent from the top-level JellyFrame development
# version. An extracted Render Core may iterate more frequently while the
# Runtime only accepts an explicitly reviewed package/ABI pair.

set(JELLYFRAME_RENDER_CORE_LOCKED_VERSION "0.15.0")
set(JELLYFRAME_RENDER_CORE_LOCKED_ENGINE_ABI "12")
# This is the deterministic source identity exported by the 0.15.0 release
# package. Package consumers must match it exactly; archive checksums remain
# release-artifact metadata because they are not available from an installed
# CMake package.
set(JELLYFRAME_RENDER_CORE_LOCKED_SOURCE_HASH
    "d2ed5ae353050f968dfddb0b8d579a6dceeea9e72177799e9827a3a140500ba8")
