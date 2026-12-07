# Changelog

> Last updated: 2026-11-16; Applies to: 0.6.0-dev

All notable changes to JellyFrame Engine are tracked here.

The project uses lightweight semantic versioning. See `docs/versioning.md`.

## 0.6.0-dev - In progress

### Planned

- Start the external-developer trial line with build-profile/module evidence,
  package and launcher workflows, and targeted capability-gap work. No new
  browser-compatibility promise is implied until its capability matrix entry,
  profile gate and regression coverage land together.

### Changed

- Runtime now pins the signed Render Core `0.15.0` package (ABI `12`) by exact
  source identity and archive checksum. First-party app manifests and authoring
  templates target the adopted Core line. The installed Worker uses canonical
  frame v14 for fractional image sampling with owned packet and sampling-anchor
  transport, strict layer-budget admission, and immutable image-resource
  snapshots.

- The opt-in owner-token contract for Render Trace command/node attribution is
  now frozen. It prohibits pointers and addresses in DisplayCommand/trace data,
  requires actual raster timing, bounded aggregation, pixel equivalence and
  profiling-overhead disclosure. Core now provides default-off frame-local token
  stamping and a value-only raster command observer; no bounded aggregation or
  producer is enabled yet, so the viewer does not guess element costs.

- Render Trace now carries up to 32 final dirty rectangles per captured frame,
  with an explicit truncation marker. The VS Code viewer lists their stable
  integer bounds alongside dirty coverage, and overlays them on the corresponding
  frame capture while keeping the list bounded.

- The Render Trace panel now links each captured frame to its sibling BMP/PPM/PNG
  image when available, reports missing captures explicitly, and visualizes dirty
  coverage. New traces carry a bounded relative `captureFile` field.

- The VS Code extension now generates a bounded Render Trace during `.jfcapture`
  playback and provides a frame-by-frame panel for desktop-shell stage timing,
  dirty-region metrics and available paint-command attribution. The panel clearly
  states that this data is not a real-device FPS measurement.

- The ABI4 integration branch advances Runtime's package lock to Render Core
  `0.9.0` (ABI `4`, source identity
  `d7873ce8c0b25e1012fb151811c9d502533bad00c5c439f82f1ad6628303d0d4`) and adds
  full/cropped installed-package consumer CI. The current Core archive checksum
  is pinned; Runtime master switches only after the signed release is available
  and the lock PR passes CI.

- First-party app manifests, templates and App Packaging guide examples on the
  ABI4 integration branch follow the locked Render Core `0.9.0` package line. Regression tests
  verify these author-facing inputs against the active Runtime/Core versions.

- CSS custom-property expansion now has a bounded resolved-value budget
  (`StyleResolverOptions::max_resolved_value_bytes`, 16 KiB by default), so
  repeated `var()` references cannot create an unbounded intermediate string.
  Over-budget values keep the existing safe fallback behavior.

- Inline style parsing now has independent source and declaration budgets
  (`StyleResolverOptions::max_inline_style_bytes` and
  `max_inline_declarations`). When the source is oversized, only complete
  declarations before the bounded cutoff are parsed and an actionable
  diagnostic is emitted.

- Render Core Flex layout now applies cross-axis `stretch` only to auto-sized
  items, preserves explicit cross-axis dimensions, accounts for margins,
  padding and borders, and aligns wrapped items within their own flex line.
  The responsive layout matrix and cross-axis regression coverage run in full,
  reduced and Flex-disabled profiles.

- `flex-wrap: wrap-reverse` is now rejected with the normal style diagnostic
  instead of being silently approximated as `wrap`.

- Script-task sealed frame and service-payload leases now use a 64-bit opaque
  ID with a 16-bit slot index and 48-bit reuse generation. This prevents an
  old lease from aliasing a freshly published value after the former 16-bit
  generation cycle. Service completion value packets are version 3 and carry
  the 64-bit payload lease ID; ports must rebuild against this contract.

- Script-task service bridging now verifies a returned handle's app/token
  ownership before invoking provider copy or release callbacks. A malformed
  queue entry becomes a terminal `HandleRejected` value without touching a
  different consumer's resource.

- Script-task worker-inbox reception is now named `take_worker_packet(...)` to
  reflect that it receives input and service completions. It always requires an
  explicit `ScriptAppSession`; the old current-session convenience receive path
  has been removed so a delayed worker cannot consume a newer lifetime's input.
  `ScriptTaskSupervisorOptions::worker_inbox` and teardown's
  `discarded_worker_inbox_packets` replace names that incorrectly implied this
  shared channel carried raw input only.

- App Runtime now rejects a nonzero `result_handle`, including one on an
  unsolicited event, unless it belongs to the completion's app instance;
  handles explicitly scoped to a nonzero client token must also match that
  consumer. A rejected request-bound completion leaves its in-flight request
  intact for the correct provider result. Stale completions whose handle was
  already released by teardown remain accepted solely to retire their old
  request. Audio close now returns no released handle. Worker pump reports a
  rejected completion separately from `completion_queue_full`.

- JerryScript runtime initialization and cleanup now serialize the process-wide
  single-runtime gate, preventing concurrent worker startup from racing into
  multiple VM initializations.

- Script workers now receive inbox packets through their own session identity,
  so a stale worker cannot consume a new worker lifetime's input even if a
  port delays its shutdown incorrectly.

- The desktop system-survival smoke now injects its intentional lifecycle test
  completions directly into the bounded queue. It no longer conflicts with the
  host API's exact in-flight completion validation.

- Worker-local script service callbacks now have an explicit
  `max_service_callbacks` budget and are included in script runtime statistics;
  rejected registrations never create an outbound service request.

- Script-worker service completion handling now converts a rejected sealed
  payload lease into one terminal failed callback instead of silently
  abandoning the worker-local callback registration.

- Script-task service bridging now rejects malformed completion identity without
  retiring the matching in-flight request. Completion matching includes service
  kind as well as job, app-instance and client-token identity.

- Script workers now retry an already rebuilt dirty value frame when the UI
  mailbox regains capacity, so a transient frame-mailbox rejection cannot
  permanently strand an interaction update.

- Script workers now expose a terminal `Fatal` initialization result rather
  than allowing a failed worker to create another private realm. Service
  payload intake also releases its sealed lease when copying is rejected
  during teardown.

- Multi-stage form input now retains the initiating control identity across
  `input`, `change`, keyboard activation and synthesized click dispatch. A
  listener that destroys the control or moves focus suppresses the remaining
  stages instead of targeting a new focus node or stale address.

- Destroying a bound document now cancels its pending script timers and
  animation-frame callbacks, preventing background JavaScript from continuing
  after the document lifecycle has ended.

- One-shot event listeners now suppress recursive dispatch while their first
  callback is still active, then remove themselves when that outer callback
  returns.

- Input dispatch now treats each pointer-event alias and hover transition as a
  DOM-mutation boundary. If a listener destroys the active or newly hovered
  node, later alias events are suppressed and interaction state is cleared
  instead of retaining a stale node address.

- Script event listeners now defer physical removal while a callback is on the
  stack, including nested dispatch. A callback may safely remove and replace
  itself through either `addEventListener` or an `on*` property; listener
  budgets continue to count only active registrations.

- DOM subtree replacement now detaches removed nodes before their destruction
  observers run. Child-parent links are established only after insertion or
  replacement ownership succeeds, so observer callbacks cannot observe a
  transiently attached node after a failed mutation.

- Host-service completions with a nonzero `job_id` now stage only after an
  exact in-flight `job_id`, kind, app-instance and client-token match. This
  prevents malformed completions from freeing an unrelated request; zero-ID
  host events remain explicitly supported.

- Script-task supervisor teardown now holds an explicit retiring-session gate:
  it rejects new workers until `complete_teardown()` releases all session-owned
  leases, tombstones and queued release intents.

- `ScriptAppSessionController::current_snapshot()` now returns a value rather
  than exposing its internal session object by reference, matching the
  supervisor's value-only session-boundary contract.

- Renamed script-task cross-task contracts by ownership rather than historical
  implementation detail. The worker-to-UI queue is `frame_mailbox`, packets
  carry `frame_lease_id`, and service-bridge telemetry distinguishes completion
  sources, copied payload leases and late in-flight completions. This is an
  intentional pre-1.0 API replacement; no legacy aliases are retained.

- Clarified the Runtime frame scratch lifecycle: its raw host-queue staging
  vector is now `drained_completions`, distinct from lifecycle-filtered
  `accepted_completions`.

- Unified the build-gate vocabulary for the optional script-task runtime:
  `JELLYFRAME_BUILD_SCRIPT_TASK_RUNTIME` replaces
  `JELLYFRAME_ENABLE_SCRIPT_TASK_RUNTIME`. A stale old CMake cache variable is
  a configure error rather than a silent fallback during this pre-1.0 line.

- Renamed host-service `request_handle` to `input_handle`: the field identifies
  an optional supervisor-owned service input, while `job_id` remains the
  request identity.

- Renamed host-service completion `handle` to `result_handle`, making the
  direction of resource ownership explicit relative to request `input_handle`.
  The nonstandard script service gateway now uses matching JS option
  `inputHandle`, replacing `requestHandle` without an alias.

- App manifests now declare the Runtime/Core pair explicitly with
  `runtime.minJellyFrame` and `runtime.minRenderCore`. Both must exactly match
  the active pre-1.0 Runtime line and its locked Render Core package; the
  schema, packer, `.jfapp` registry and native desktop source-package parser
  reject a mismatch. This replaces the old unvalidated native source-manifest
  metadata path.

- Pre-1.0 package handling now has one active development line rather than a
  historical compatibility baseline. First-party manifests target `0.6.0`;
  the packer and registry reject any other `minJellyFrame` value, including
  hand-authored bundles. This is intentionally breaking while the project is
  pre-1.0 and prevents old experimental artifacts from bypassing the current
  package/runtime contract.

- Moved Runtime-side Render Core provider selection, package-lock validation,
  provenance generation and source-override handling into a dedicated CMake
  module. Standalone Render Core build modules remain owned by the Core source
  distribution, keeping the consumer policy separate from the exported engine.

- Added a disabled, desktop-only retained-diff replay correctness probe for
  value-frame v2. It owns bounded previous/candidate RGBA images only after a
  successful present, clears conservative old/new visual bounds, repaints all
  current intersecting commands in paint order, and requires exact canonical
  full-frame RGBA comparison. It is not wired into the Runtime or ports and
  makes no performance, dirty-rendering or framebuffer-reuse claim. The
  accompanying bilingual RFC records the eligibility, ownership and fallback
  contract before any hardware A/B is considered.

- Added a read-only adjacent value-frame diff report for retained-rendering
  measurement. It reports frame structure compatibility, command churn,
  stable prefix/suffix counts and candidate changed bounds, but never changes
  repaint or grants framebuffer-reuse permission. The first WS147 transform
  fixture recorded 0% structure-equal pairs and a 70.16% candidate changed
  area, so retained replay remains unimplemented pending a fixed-geometry,
  local-mutation workload.

- Rounded value-frame compositing now conservatively skips rounded clip-chain
  queries in per-row spans that are provably full coverage. Corner bounding
  boxes retain the exact existing antialiased coverage path. A WS147 hardware
  A/B measured a 31.14% reduction in sampled-coverage composite time and a
  3.64% render-p95 reduction with unchanged internal-RAM low water, zero
  transport/runtime errors and visual checks passing. The experimental
  full-frame fixture remains far from realtime and is not a default-path claim.

- Added a standalone Render Core build boundary: App Runtime and JerryScript
  can be disabled independently, and `JELLYFRAME_INSTALL_RENDER_CORE=ON`
  exports a versioned `JellyFrame::jellyframe_render_core` CMake package with
  public headers and the selected capability profile.

- Reintroduced VS Code embedded debugging through an isolated desktop-shell
  frame-stream session. Each published viewport snapshot has a strictly
  increasing sequence number and a complete per-session file, while pointer,
  wheel and key input are value-only messages back to that session. The tab's
  Stop action and disposal request a clean exit, then terminate only its process
  tree after a grace period. External-window debugging remains a separate path.
- Added the app-author desktop tooling layout: `tools/debug` now provides a
  stable launch/frame-script/capture facade, `project_tools` owns maintainer
  audits, and the VS Code extension gained automatic app/build discovery,
  diagnostics status view and capture/frame-script commands. The interactive
  native shell is now built only as `jellyframe_desktop_shell`; the old
  `jellyframe_win32_browser` entry points were intentionally removed while the
  project is still pre-1.0.
- Opened the `0.6.0-dev` line with a declarative Render Core feature catalog.
  CMake profiles and desktop feature checks now derive feature IDs and
  dependency metadata from the same registry; the mandatory `core.document`
  and `core.paint` source families remain build-compatible and unchanged at
  runtime.
- The P3 port integration guide now records its completed WS147 evidence and
  remaining ownership boundaries.

## 0.5.0 - 2026-08-09

### Changed

- The latest WS147 H4 archive completes four independent external power captures:
  active, screen-off idle, light sleep, and deep sleep, each longer than 60 seconds
  with USB serial/JTAG disconnected. The meter used automatic range selection and
  preserved average/minimum/maximum/voltage/duration/sample-count data. The meter
  does not export p95, so that field remains unrecorded rather than being inferred.

- Added the platform-neutral value-protocol foundation for the optional
  script-task runtime: session generation/epoch, fixed-slot mailboxes, sealed
  AppFrame/service-payload leases, a dedicated service-request channel,
  cancellation tombstones, two-stage teardown, and worker-local
  input/completion dispatch. The module builds only when both scripting and
  script-task-runtime gates are enabled; disabled profiles link no VM, RTOS,
  or renderer state.

- Upgraded script-service completion packets to V2. Workers receive only a
  session-scoped `payload_lease_id`, never a host handle. The supervisor copies
  result bytes through a bounded writer and releases source provider records
  exactly once through an adapter callback; cancellation, backpressure, stale
  completion and teardown paths are regression-tested. A real JerryScript App
  service gateway and port acceptance remain future work.

- The Win32 browser now prints a short usage message and exits successfully
  when started without arguments. Unknown options and excess positional
  arguments fail with a concise error and a `--help` hint instead of being
  misinterpreted as an HTML input path.

- Added the dedicated no-script `jelly_flex_grid_probe` desktop fixture and
  capture regression. Flex/Grid ON now checks real pixel placement; the same
  fixture was manually captured with the OFF profile to verify stable
  block/inline fallback without overlap.

- Completed the WS147 `forms.advanced` ON/OFF acceptance on `f472cbc`: basic
  controls remain usable in both profiles, ON submit/reset defaults execute,
  OFF defaults stay suppressed, and transient select overlays repaint locally
  using previous/current layer bounds without a full-frame workaround. The
  acceptance does not cover Canvas, JerryScript FormData, or visual sign-off.

- CTest now validates the generated Render Core test-executable link map against
  the active profile. CMake target metadata supplies the generated map path to
  the checker.

- The Windows JerryScript CI job now compiles and runs the `forms.advanced` OFF
  bridge test target, ensuring omitted form APIs remain buildable and absent.

- Added the build-time `forms.advanced` Render Core family gate. Disabled
  profiles retain basic form controls but link safe C++ no-op stubs, do not run
  submit/reset default actions, omit the advanced JerryScript form APIs, and
  record the choice in the generated profile and link-map evidence.

- Link-map reports now explicitly classify `css.flex-grid` as not applicable to
  object-marker verification because it is compile-gated inside shared units;
  generated-profile and ON/OFF behavior evidence remain mandatory.

- Render Core profile IDs are now derived from a fixed disabled-family order
  instead of a hand-maintained combination table. A configure-only regression
  covers all Canvas 2D, modern-paint and flex-grid combinations, including the
  generated features and compile notes.

- Added the build-time `css.flex-grid` family gate. The parser, style, layout and
  layer paths now share one ON/OFF boundary; disabled profiles reject flex/grid
  declarations and matching `@supports` conditions, then use block/inline fallback.
  Sample and Win32 regression registration can be disabled for minimal profiles,
  and all Canvas/modern-paint/flex-grid combinations now receive deterministic
  profile IDs.

- The ESP32-S3 packed RGB565 presentation sink is now an explicit opt-in port
  comparison path. The WS147 full-screen gradient A/B keeps the linear
  framebuffer sink as the default after packed conversion raised frame p95
  from 58 ms to 71 ms.

- Link-map validation now accepts explicit `--used-feature` workload scopes:
  enabled but uncalled families are reported as `not-tested` under linker GC,
  while a real Canvas smoke workload still requires Canvas symbols.

- Render Core feature IDs and dependency rules now use one desktop-tool registry;
  package preflight and linker-map validation reject incomplete profiles before
  an App or firmware evidence report can rely on them.

- Render Core now emits feature-family source metadata and desktop linker maps
  for the Canvas 2D and modern-paint build slices. The new link-map checker
  verifies that the generated profile agrees with the final executable and
  distinguishes real implementations from disabled stubs. The render-core
  microbench now reports wearable-sized modern-paint p50/p95 latency, display
  command count, surface bytes and an empty-page baseline; these remain desktop
  evidence rather than MCU performance claims.

- First-party Markdown now has a CTest freshness gate: every document carries
  a current-version edit marker, while generated support tables carry their
  current-version source-audit marker.
- Windows Clang sanitizer test binaries now receive the required ASan runtime
  DLL beside the executable; platform-neutral ASan/UBSan validation is
  reproducible with a `RelWithDebInfo` configuration.
- Clarified the 0.5 closeout state: platform-neutral core/tool/doc work is now
  a closeout candidate, while the official `0.5.0` cut still requires
  real-device WS147 sign-off. Added a hardware sign-off checklist for visual,
  font/image, scroll, recovery and input acceptance.
- Added the default-off `JELLYFRAME_ENABLE_SANITIZERS` CMake switch for
  Clang/GCC AddressSanitizer plus UndefinedBehaviorSanitizer builds. CI now
  runs the non-scripting core/tool suite on Linux with both sanitizers; this
  does not claim scripting-bridge sanitizer coverage.
- Clarified the current line as `0.5.0-dev` closeout: 0.5 closes device
  usability, diagnostics, host contracts and real-port evidence before the
  external-developer-trial `0.6.0-dev` stage. It does not promise broad browser
  compatibility.
- Unified the package-local CSS background-image contract across the app-author
  table and capability matrix: one image supports `cover`/`contain`/`100% 100%`,
  simple position and `no-repeat`, but not multiple layers, tiling or arbitrary
  size expressions.
- Declared `hostServices.audioPlayback` and `hostServices.canvas2d` for the
  official service-status and canvas-gauges target presets. The strict
  four-package external-trial doctor check now reports 4/4 passing packages
  without suppressing unsupported-target diagnostics.

### Fixed

- The script-task bridge now releases a cancelled in-flight completion's host
  source directly instead of needlessly copying payload bytes or allocating a
  lease.

- Modern-paint OFF builds no longer compile unused gradient/shadow helpers, and
  the core regression suite now tests profile-specific solid/no-command
  fallbacks instead of asserting that disabled features are present.

- The native `.jfapp` loader now requires the normalized bundle summary shape
  emitted by package validation and verifies every capability projection against
  its `permissions`/`capabilities` arrays. Direct Win32 loading can no longer
  interpret a rewritten summary differently from registry installation.
- Script-owned DOM mutation now uses one attached-plus-detached ledger for
  node count, tree depth, attributes per element and retained DOM string bytes.
  Creation, text replacement, attribute reflection and text insertion preflight
  their budgets; multi-value `append()` / `prepend()` reject atomically rather
  than leaving a partially changed subtree.
- Script-service teardown now carries an internal runtime client token through
  requests, completions and returned handles. Clearing script services releases
  only that runtime's network/location resources and still reclaims its late
  worker completion without releasing another consumer's app-local handle.
- Grid placement now retains at most 128 tracked rows. A larger implicit row or
  span falls back to non-overlapping block flow with `grid-placement-budget`
  instead of overlapping the final row or indexing beyond bounded storage.
- Document CSS and classic-script collection now enforces host-configured
  aggregate byte and item budgets. Later resources are skipped whole with
  stable diagnostics rather than being accumulated without bound or truncated.
- HTML DOM node limits now include synthesized `html`/`head`/`body` structure,
  and HTML text/CDATA plus CSS input, selector, at-rule prelude and declaration
  values are bounded before their temporary parser storage can grow without
  limit. Oversized fields are consumed or skipped with stable diagnostics.
- Worker-owned service requests remain charged through app teardown until their
  stale completion is posted; budget telemetry now counts queued and in-flight
  jobs together. This prevents a late worker result from silently reopening
  request capacity.
- Worker completions that encounter a full UI ring are retained in their fixed
  in-flight slot until delivery. Host handles now use synchronized copy-out
  lookup, and system-event producer/UI-pump access is synchronized around an
  atomic app-instance snapshot.
- The desktop `.jfapp` loader rejects oversized resource-index counts before
  multiplication or `reserve()`, reads manifest fields only from their direct
  JSON object level or an explicitly requested documented nested object, and
  `jellyframe_cli.py trial --clean` can only delete a descendant of the
  repository `build/` directory.
- Registry installation now requires the package's normalized manifest summary
  to contain complete typed fields and capability projections consistent with
  its `permissions` and `capabilities` arrays; malformed summaries are rejected
  before registry mutation.
- A transformed layer that exceeds its offscreen budget now reports and skips
  rather than silently painting an untransformed result. `text-overflow` now
  carries an explicit specified state, so nested elements no longer inherit a
  parent ellipsis unintentionally.
- Host budgets of zero now disable JavaScript timer, listener, detached-node and
  animation allocation as requested. Duplicate `addEventListener()` calls are
  ignored by node/type/callback/capture identity, and removal matches capture.
- Fixed square `outline`/offset painting and rounded stroke coverage so focus
  rings and bordered controls keep their straight edges instead of degenerating
  into corner-only strokes. Added render-core regressions for square outline
  geometry and rounded stroke edge coverage.
- HTML tokenizer tag-name, attribute-name and attribute-value byte limits now
  apply before DOM construction. Excess bytes are consumed with stable
  diagnostics instead of allowing token strings to keep growing; the existing
  per-tag attribute-count cap remains in place.
- `FormData` now applies independent entry and byte budgets during core form
  collection and JavaScript `append()`/`set()`. The default is 32 entries /
  4096 bytes; an overflow throws `RangeError`, and an oversized form leaves no
  partial entries behind.
- Location completions now detach their runtime request record and release the
  snapshot handle before entering a JavaScript success/error callback. A
  callback may safely start another location request, rebind a document or
  clear services without dereferencing the completed record.
- XHR completion and `Audio` event dispatch now resolve separately owned runtime
  records before entering JavaScript, so callback-created wrappers cannot
  invalidate a container entry held by the dispatcher.
- The Win32 validation shell now derives optional script-service bindings from
  `app_service_policies_for_app(...)`. Packaged apps without a declared network,
  storage, audio or location capability no longer receive the debug service
  merely because the shell has a fixture for it.
- Clipped text and image repaint temporary surfaces now share the compositor's
  offscreen pixel budget. Text is skipped and images use a clipped placeholder
  with `paint-transient-surface-budget` when that bounded allocation is refused.
- The source-package loader now rejects resources that resolve outside the app
  root, including symlinks, and rejects a symlinked manifest before parsing.

### Added

- Added `jellyframe_cli.py trial`, a Windows-only clean-directory release
  evidence flow. It records strict official trial checks, template creation,
  three-target check/package/preview evidence, an intentional missing-host
  service rejection, and install/update/rollback followed by a Win32 launch in
  one `external_trial.report.json`. The Windows CI uploads its Release artifact;
  this is desktop tooling only and adds no embedded runtime cost.
- Added bounded app-local route fragments: `location.hash`, `hashchange` and `onhashchange` now support tab/settings state within one running app, with no history, URL loading or browser navigation. Added the `jelly_route_tabs` package sample.
- Added package-time static local ES-module authoring V0. One external `type="module"` entry can use a bounded acyclic package-local `.js` graph; the packager emits a classic bundle and removes module sources from final package resources. `preview` now validates that prepared package through Win32, and `--debug-dir` includes a runnable manifest. Dynamic/remote loading and a runtime module loader remain absent.
- Added Form V0 for local embedded flows: `form.checkValidity()`,
  `form.reportValidity()`, `form.requestSubmit([submitter])`, cancellable
  `SubmitEvent`-shaped `submit` with `event.submitter`, and string-entry
  `FormData`. Required controls, text/textarea length bounds, required
  checkbox/radio groups and required select values now validate without a
  browser popup. Submit buttons and `HTMLElement.click()` use the same bounded
  default-action path. This deliberately does not add navigation, automatic
  HTTP POST, file upload, reset, full `ValidityState` or a persistent form-data
  snapshot.
- The desktop installed-app registry now has the first app-distribution V0
  state model: entries carry `status`, `enabled`, `updatedAtUtc` and optional
  `rollback` metadata. Updating a `.jfapp` keeps the previous bundle as a
  rollback target; `tools/app_registry.py rollback` and Win32
  `--rollback-app ID` validate rollback without changing app-private data.
- Registry installs can now emit a V0 install transaction report. `tools/app_registry.py
  install --report` writes a standalone report, while `jellyframe_cli.py install
  --root --report` merges `installTransaction` into the package/preflight report
  so app authors can see action, integrity, rollback availability and data
  policy in one file.
- Added `tools/schemas/jellyframe.installed_apps.registry.schema.json` for the
  desktop installed-app registry mock. The schema keeps persistent `status`
  values to `installed`, `disabled` and `failed`; `rollback-ready` remains a
  derived display state from rollback metadata.
- The desktop registry and Win32 shell now expose V0 enable/disable app-manager
  commands. Disabled apps keep their bundle and data but are rejected by launch
  lookup until re-enabled.
- App installs now apply the first update policy: replacing an installed app
  with a lower `versionCode` is rejected by default, reports `downgrade-blocked`
  when an install transaction report is requested, and requires explicit
  `--allow-downgrade`. Normal user-facing rollback should still use the
  rollback command.
- Installed-app registry entries now have a V0 `failure` record for failed apps.
  Failed apps are disabled for launch, the launcher can display a stable reason,
  and explicit enable clears the failure record.
- Added V0 host install candidates. `jellyframe_cli.py install --candidate` and
  `tools/app_registry.py install-candidate` validate a host-prepared local JSON
  containing the downloaded bundle path, SHA-256, host signature-verification
  status and user approval before committing the `.jfapp`.
- Added `tools/app_registry.py state`, a launcher-friendly app-manager state
  report with derived `launchable`, `rollbackReady`, summary counts and failure
  details. The Win32 system shell now consumes the same derived state helper for
  launchability and rollback badges.
- Updated host optional-service documentation to describe the current
  host-owned install/update flow: worker download, host signature verification,
  install candidate validation, transaction reports, derived launcher state and
  non-firmware fallback expectations.
- Added a rollback action to the sample Win32 launcher UI and changed its action
  row to a compact two-column grid for small watch screens.
- Win32 system-shell launcher actions now report unsupported `data-action`
  values in the shell status instead of silently swallowing them.
- Clarified the app lifecycle documentation for trusted launcher/system-shell
  roles: `system.launcher` and `system.appManager` are host-interpreted
  capabilities, and Win32 `data-action` handling is not available to ordinary
  installed apps.
- Clarified the authorized file-broker V0 UX/API decision. General file access
  remains a host/system-shell broker contract, ordinary apps keep using
  app-private storage by default, trusted file-manager/system roles are
  host-assigned, and mutating file operations must stage and roll back without
  requiring firmware reflashing.
- Added `--runtime-log` support to the CLI so Win32 frame-script capture logs
  can be merged into the same package report as `runtimeMetrics` and measured
  performance-summary fields.
- Added `--port-telemetry` support to the CLI so real board/port logs can be
  merged into package reports as `portTelemetry` plus measured performance
  fields for frame time, DMA wait, flush-done time and internal-RAM peaks.
  Port telemetry is desktop tooling input only and adds no embedded runtime
  parsing cost.
- Package reports now include `performanceSummary.bottlenecks[]`, a short
  app-author-oriented list of likely performance causes derived from preflight,
  Win32 capture or port telemetry data. `performanceAdvice[]` now also explains
  slow measured pipeline stages, unexpected full-frame repaint, scroll-strip
  telemetry, runtime overload, dirty area and port-side frame/DMA/flush/RAM
  pressure.
- `developerAdvice[]` now covers more runtime/render diagnostics with specific
  app-author repair text, including animation keyframe issues, package/script/
  stylesheet resource failures, image decode/cache diagnostics, app font
  resource failures, paint fallbacks, system event rejection and common HTML/CSS
  parser recovery.
- Unclassified pipeline diagnostics in `developerAdvice[]` now preserve the
  originating stage/source plus detail text, so a newly added diagnostic still
  tells app authors where to look before a dedicated advice template exists.
- `visual-vertical-paint-overflow` diagnostics now include the likely layout box
  node/path and top/bottom overflow metrics when a real layout box caused the
  overflow, matching the existing horizontal-overflow attribution style.
- `developerAdvice[]` now turns structured text, scroll-container, horizontal
  and vertical paint-overflow diagnostics into more specific actions that name
  the likely element/text and pixel overflow instead of only repeating the
  diagnostic code.
- `scriptApiDiagnostics.missingCapabilityCount` now counts only missing
  manifest capabilities; deferred/subset API warnings are reported through the
  new `warningCount` total instead of being mislabeled as capability gaps.
- Package reports now include `htmlApiDiagnostics`, a static preflight scan for
  browser-only markup such as `iframe`, `embed`, `object`, Shadow DOM `slot`,
  image maps and browser form submission.
- Script API preflight now also reports deferred browser communication,
  drag-and-drop and worker APIs such as `WebSocket`, `EventSource`,
  `BroadcastChannel`, `DataTransfer`, Web Workers and `serviceWorker`.
- `jellyframe_cli.py doctor` now accepts `--sample` and `--exclude-sample` so
  trial users and maintainers can run a focused sample subset without changing
  the default full sample health check.
- The `jelly_component_recipes` sample now includes a deterministic Win32 scroll
  capture script, and CTest verifies the sample's internal scroll path uses dirty
  repaint without a non-initial full repaint. This gives port authors a stable
  desktop baseline before comparing real panel flush telemetry.
- Layout text-overflow diagnostics now include a selector-like `path` field in
  addition to the compact `node` label. CLI reports and the VS Code helper carry
  that path into `diagnosticSamples[]` and `developerAdvice[]`, making narrow
  target fixes easier to locate.
- Internal scroll-container diagnostics now use structured `node`, `path`,
  `boxHeight`, `contentHeight` and `overflowY` fields, so scroll-list advice can
  point at the specific clipped container.
- Renamed the app manifest audio capability from the codec-specific
  `media.audio.mp3` wording to `media.audio.playback`. Audio resources now warn
  only when a package includes audio assets without declaring the playback
  capability; actual codecs remain a host/profile responsibility.
- JerryScript scripting builds now bind standard `Date.now()` to the host clock
  supplied by `set_host_time_ms(...)` or `TimeChanged` system snapshots. Time
  snapshots update the clock without dispatching an extra web event.
- Win32 frame scripts now support `event FRAME time-ms VALUE` for deterministic
  host-time injection. The watch-face sample now uses `new Date(Date.now())`
  and a real epoch capture start time so scripted captures are reproducible.
- Added `AppHostDataSnapshot` and `AppHostDataAccessPolicy` as the host/system
  boundary for fixed-size battery, weather, activity, location and sensor
  summaries. The filter strips every field by default and is not a JavaScript
  API yet.
- Win32 frame scripts can now inject debug host-data summaries with `battery`,
  `weather`, `activity`, `location` and `sensor` events, and frame capture
  reports the filtered `host_data` line for system-shell and future runtime-data
  validation.
- Added `tools/benchmark_guard.py`, a broad CI smoke guard for render-core and
  app-runtime microbenchmarks. CI now checks style/custom-property resolution,
  full pipeline, dirty-rect replay, scroll-blit planning, Canvas 2D path and
  gradient paths, font-family measurement and app-runtime queue/system-event
  helpers against intentionally wide catastrophic-regression thresholds.
- Added the `border-top` / `border-right` / `border-bottom` / `border-left`
  single-side shorthand subset. It parses simple width/color syntax such as
  `border-right: 1px solid #ddd`; the side width applies to that edge, while the
  color still maps to JellyFrame's single global border color.
- Started the `0.5.0-dev` device-usability line with a fixed-size storage
  lifecycle report for system shells. Hosts can now apply exit, crash, uninstall,
  update and memory-pressure storage policy through one helper and receive stable
  diagnostics such as `storage-flush-ok`, `storage-flush-failed`,
  `storage-drop-pending`, `storage-delete-data` and `storage-retain-data`.
- `AppBudgetSnapshot` can now carry lightweight localStorage-shadow item/byte
  counters when the host supplies them, and the Win32 shell prints those counters
  in scripted capture summaries.
- The desktop installed-app registry mock now models app-private data under
  `data/<sanitized-app-id>`. Removing an app deletes that data by default,
  `--keep-data` retains it, and `delete-data` / Win32 `--delete-app-data` can
  clear data without removing the installed bundle.
- Added fixed-size budget recovery classification. `AppBudgetRecoveryReport`
  maps exhausted runtime counters to `warn` or `terminate-app`; Win32
  system-shell validation now recovers request-queue exhaustion as
  `budget-exceeded` and returns to the launcher.
- Documented the authorized file-access boundary: ordinary apps still have no
  general filesystem access, while future file managers or system components
  should use a host-owned, user-authorized file broker with async budgets,
  rollback/fallback and no raw filesystem handles.
- Win32 frame-script summaries now include `layer_tree layers=N
  display_commands=N`, making retained-rendering and full-frame fallback
  sampling easier to compare across watch samples.
- `embedded_framebuffer` now offers optional `EmbeddedFrameBufferPresentStats`
  for board bring-up, reporting converted pixels, packed bytes, clipped/empty
  dirty rects and flush count. The virtual board benchmark prints these fields
  so port-side panel bytes and DMA wait time can be compared with core output.
- Added the first production image codec adapter shape. `AppImageCodecAdapter`
  and `AppImageCodecRequest`/`AppImageCodecResult` let product hosts connect
  PNG, JPEG, WebP or vendor decoders behind the existing image
  request/completion/handle path, while `app_image_codec_result_within_policy`
  validates decoded surfaces against app image budgets.
- Package reports now include `imageDiagnostics`, a packaging-time image codec
  and target-profile summary. The tool classifies package-local BMP, PNG, JPEG,
  WebP, GIF and unknown image resources, reads lightweight BMP/PNG metadata,
  reports the selected target's `hostServices.imageDecode` / `imageCodecs`
  support and warns when a package uses an unsupported or unvalidated codec.
- Added a package-image acceptance regression that checks `watch_weather`
  `imageDiagnostics`, captures the sample through the Win32 shell and inspects
  the output BMP pixels to make sure package-local BMP icons are actually
  painted.
- `jellyframe_virtual_bench` now reports typical dirty-rectangle and scroll-strip
  render/present/virtual-flush estimates in addition to full-frame RGB565
  presentation, giving ports a cheaper way to compare core packed bytes with
  panel/DMA flush data.
- Expanded the `jelly_font_policy` sample into a two-family `.jffont`
  validation package covering Chinese glyphs, common symbols, a deliberate
  missing-glyph warning and Win32 `--use-app-fonts` capture regression.
- Manifest app fonts now follow CSS `font-size` with bounded integer bitmap
  scaling and keep the existing synthetic-bold path for `font-weight >= 600`.
- Added the first authorized file-broker contract: standard `file.read`,
  `file.write` and `file.manage` capability names, platform-neutral request
  validation, stable diagnostics and the `AuthorizedFile` host-service job kind.
- Added Win32 `--authorized-file-smoke DIR` validation for denied writes,
  traversal rejection, staged commit/rollback and manage-operation gates.
- Added Win32 `--system-survival-smoke N` validation for repeated bad-app
  budget recovery, stale completion filtering and launcher event delivery.
- Added render-core `scroll_blit` planning helpers so hosts can share the same
  vertical-scroll fast-blit rectangles across Win32, framebuffer and panel
  implementations without adding steady-frame cost to non-scrolling apps.
- Implemented optional Canvas 2D V0. Render core now has a lazy bounded
  `Canvas2DRegistry`, layer trees can paint `<canvas>` through the existing
  image display command path, JerryScript builds expose `getContext("2d")`,
  rect drawing and simple stroked paths, and the Win32 shell can render canvas
  backing stores. Added canvas unit tests, script tests, microbench coverage and
  the `jelly_canvas_smoke` sample.
- Registered `graphics.canvas2d` as the standard optional Canvas 2D capability
  name. Package reports include Canvas target support; target profiles still
  opt in explicitly through `hostServices.canvas2d`.
- Expanded optional Canvas 2D to V0.1 with `globalAlpha`, `save`/`restore`,
  `arc`, `closePath`, `fill`, bounded path/state budgets and antialiased stroke
  coverage. Added the `jelly_canvas_gauges` package plus CLI, Win32, script,
  render-core and microbench regression coverage.
- Expanded optional Canvas 2D to V0.2 with the bounded `font`, `measureText`
  and `fillText` subset. Canvas text now reuses the host text backend when one
  is bound, falls back to JellyFrame's tiny bitmap text path otherwise, and is
  covered by render-core/script tests, microbench output and the gauges sample.
- Expanded optional Canvas 2D to V0.3 with a bounded standard
  `createLinearGradient` / `CanvasGradient.addColorStop` subset. Fill and stroke
  styles can now receive CanvasGradient objects; pure solid-color paths keep the
  existing fast fill route.

### Fixed

- Corrected public documentation freshness lines that had drifted to the future
  `0.6.0-dev` label while the source version is still `0.5.0-dev`.
- Release CTest is now a meaningful correctness gate: CMake explicitly keeps
  `assert(...)` enabled for C++ test binaries and the test entry points fail to
  compile if `NDEBUG` leaks back in. CI also runs a Debug CTest pass.
- Fixed previously hidden test/setup issues in Canvas 2D text painting,
  app-service worker budgets and storage lifecycle request cleanup.
- Fixed wraparound discard compaction in host completion and system-event ring
  queues, which could overwrite not-yet-read entries while removing stale app
  records.

### Changed

- Tightened the trial app-author path: the weather template and `watch_weather`
  sample no longer rely on unsupported generated-content font sizing, and
  smoke samples now avoid avoidable narrow-target overflow where it was cheap to
  fix. Documentation now distinguishes polished showcase/recipe packages from
  subsystem smoke packages that may intentionally carry explainable warnings.

- Low-depth embedded framebuffer conversion is now dispatched per rectangle and
  pixel format, reducing per-pixel branch and stride recomputation overhead on
  RGB565/BGR565-style targets.
- Canvas fill-path scanline intersections now reuse surface-owned scratch
  storage, avoiding a transient allocation on each `fill()` call.
- The Win32 browser shell binds the same GDI/app-font text backend into Canvas
  that it already uses for DOM text, so Canvas labels and DOM labels measure
  consistently during desktop validation.
- `jelly_canvas_gauges` now uses Canvas gradients in its rings and battery meter
  so the Win32 scripted capture exercises the new gradient path.
- App-runtime host completion delivery now uses a fixed-capacity ring buffer,
  and host handle allocation keeps a free-slot hint for release/reallocate
  churn. These changes keep the same bounded APIs while reducing avoidable
  queue shifting and repeated slot scans in embedded-style loops.
- App-runtime system-event delivery now uses the same fixed-capacity ring-buffer
  approach, preserving app-instance filtering while avoiding per-frame front
  erases when hosts inject time, battery, network or power-state snapshots.
- Render-core CSS declaration application is split into smaller sizing and
  box-model helpers, keeping the public CSS subset unchanged while making future
  property-family work easier to review and test.
- Render-core flex and grid layout internals are split into smaller row sizing,
  placement and auto-placement helpers. The supported layout subset is
  unchanged, but the code paths now have tighter regression tests for flex
  justify/align/wrap behavior and grid column/span placement.

## 0.4.0-dev - 2026-06-28

### Added

- Added an optional JerryScript execution watchdog. Runtime options and
  `HostBudgets` can now set a finite script execution-check budget; when linked
  against a JerryScript library built with `JERRY_VM_HALT=ON`, runaway evals,
  timers, rAF and event callbacks are interrupted with a stable
  `script execution budget exceeded` exception.
- Added stable app teardown reasons and `AppRuntimeHost::terminate_current(...)`
  so hosts can distinguish normal exit, app switch, user kill, runtime error,
  script watchdog, budget exceeded, load failure and system policy recovery
  while reusing the same bounded request/completion/handle/font cleanup path.
- `ScriptEvaluationResult` now carries a stable status, and the scripting
  runtime exposes a sticky watchdog-interrupt flag for callback paths. The Win32
  shell uses this to recover package apps after script watchdog interrupts.
- Added a low-cost CSS `background: linear-gradient(...)` paint subset. Two
  color vertical gradients now flow from style resolution into the layer display
  list and software rasterizer, while unsupported angles/stops keep earlier
  solid fallbacks alive.
- Extended the opt-in visual CSS subset with horizontal `linear-gradient(...)`,
  first-shadow `text-shadow` painting and non-layout `outline` strokes, and
  documented the standard-subset/opt-in-cost policy for future visual features.
- Added the first visual-quality/antialiasing path: rounded
  fill/stroke/linear-gradient commands use local coverage AA, composited layer
  scale defaults to bilinear sampling, `image-rendering: auto | pixelated |
  crisp-edges` is passed to image painters, and RGB565/BGR565 embedded
  framebuffer targets can enable 4x4 ordered dithering. Ordinary opaque square
  rectangles keep the fast fill path.
- Added opt-in bitmap-font antialiasing through `.jffont` V1 coverage glyphs.
  `jellyframe_font_pack_gen --coverage-bits 2|4` can emit 2bpp/4bpp glyph
  coverage into C++ `BitmapFont` headers or `.jffont` resources, while V0/1bpp
  fonts keep the compact no-extra-cost path. Package diagnostics now report the
  parsed font coverage depth for manifest `.jffont` resources.
- Added a cheap `text-decoration` / `text-decoration-line` subset for
  `underline`, `line-through` and `none`.
- Added the first bounded CSS `@keyframes` / `animation-*` subset. The parser
  stores `from`/`to` or `0%`/`100%` keyframes, style resolution keeps up to four
  animation entries per style, and `AnimationTimeline` samples `opacity`,
  `transform: translate()/scale()`, `background-color` and `color` under the
  shared active-animation budget.
- Added diagnostics and tests for unsupported keyframe properties, missing
  keyframe names and bounded keyframe sampling, plus a render-core
  `keyframe_animation_sample` microbenchmark.
- Updated `watch_weather` with a small standard CSS keyframe pulse so packaged
  app samples demonstrate supported animation without custom APIs.
- Added Jelly UI visual-system samples: the installable `jelly_controls`
  package, a focused `jelly_motion` fixture and a `jelly_launcher_mock` fixture.
  The sample launcher now follows the same gel panel/button style without
  relying on unsupported pseudo-element drawing.
- Added the installable `jelly_motion_lab` sample for LVGL/watch-style motion:
  icon-to-window expansion, bottom-sheet rise and jelly button feedback. It also
  updates a frame counter through `requestAnimationFrame` to validate JS/rAF.
- Added scripting-build CTest coverage for `jelly_motion_lab` deterministic
  captures: a 90-frame 30fps soak and a low-power budget run that verifies
  animation work stops while presentation remains safe.
- The Win32 browser shell now supports hidden deterministic frame capture with
  `--capture-frames DIR --frame-count 30 --frame-step-ms 33`, plus
  `--frame-event FRAME:kind[:x:y]` for click, pointer and system-state injection.
  The same path can now be driven by `--frame-script PATH`, including frame
  count, viewport, events, per-frame output and contact-sheet montage output.
- Main native command-line tools now accept `--help` / `-h`.
- Added the R1 responsive profile report: `jellyframe_cli.py check`/`preview`/
  `package`/`install` can explicitly pass `--targets` or `--all-targets`, run
  the render-core pseudo browser across multiple target presets and write
  `responsiveProfiles[]` into JSON reports, including viewport, content height,
  layout bounds, horizontal/vertical overflow, pipeline counts and diagnostic
  summaries. Single-target commands keep the older report shape.
- Added the generic `rect-172x320` target preset for narrow portrait wearable
  panels such as Waveshare ESP32-S3-Touch-LCD-1.47 class boards. The weather,
  controls, motion-lab and service-status sample packages now declare and pass
  `round-300`, `rect-320x240` and `rect-172x320` responsive profiles.
- Added font-family policy diagnostics for packages. `fontDiagnostics` now
  includes `fontFamilyUsage`, matching explicit CSS `font-family` declarations
  against manifest `.jffont` family metadata, generic fallback names and
  unmatched primary custom families. Added the `jelly_font_policy` sample
  package and an app-runtime font fallback microbenchmark. Runtime app-font
  selection now uses normalized `font-family` preferences so matching manifest
  `.jffont` resources are measured and painted consistently when enabled.
- Added manifest/profile policy merging for optional data services:
  `AppServiceManifestCapabilities`, `AppServiceHostProfile` and
  `app_service_policies_for_app(...)` now gate `network.fetch` and `storage.kv`
  before runtime mocks or JS bindings can submit work.
- Added `AppSystemEventQueue`, a bounded app-instance-scoped queue for
  host-injected time, timezone, network, battery, screen and low-power snapshots.
- `AppSystemEventQueue` now exposes `try_push_current(...)` and stable push
  status names so hosts/the Win32 shell can report system-event injection
  failures such as `empty-instance` and `queue-full` through diagnostics.
- The JerryScript bridge now maps accepted network status changes to the
  standard `window` `online`/`offline` event subset, with bounded function
  listeners, `removeEventListener` and `once` support.
- Added app-runtime microbench coverage for optional network fetch, KV storage,
  image-decode mock and system-event pumping.
- Added a static-table app host service worker group pump so cooperative MCU
  loops can pump network, storage and audio workers with per-service budgets
  without dynamic allocation or cross-service request consumption.
- `AppPrivateKvStorageMock` now exposes `complete_request(...)`, matching the
  network/image mock worker boundary so generic host workers can pop a
  `StorageKv` request, produce a normalized completion and leave queue posting
  to the shared pump. Regression coverage now soaks mixed network and storage
  mock workers across many ticks and verifies handle release.
- Package `serviceIntent` reports now include `targetSupport` for optional
  host services when a target preset declares `hostServices`; absent profile
  data remains `unknown`.
- Built-in target presets now declare conservative `hostServices` support, and
  packaging warns with `service-target-unsupported` when a requested service is
  explicitly unavailable on the selected target.
- Manifest font `sizes` and `weights` metadata now produce stable diagnostics:
  missing arrays report `font-axis-metadata-missing`, invalid arrays report
  `font-axis-metadata-invalid`, and normalized values appear in
  `fontDiagnostics.manifestFonts[]`.
- The Win32 debug shell now drives mock image decode and debug network fetch
  through the same host worker pump boundary used by ports, while keeping real
  resources and callbacks on the UI completion path.
- Added the B1 image-decode V0 helper: `ImageDecodePolicy`, `ImageDecodeMock`
  and `AppDecodedSurfaceRecord` define platform-neutral raw-surface fixtures,
  `Surface` handle lifetime, width/height/decoded-byte/pending budgets and
  release rules.
- Added a lightweight render-core image display command, `ImageHandleResolver`
  and `ImagePainter`; `<img src>` can now enter the display list when the host
  supplies a surface-handle resolver, and the host painter owns actual drawing.
  Real resource loading and production codecs remain host/runtime integration
  work.
- Added `AppImageSurfaceCache` to map `<img src>`/icon URLs to bounded async
  image-decode requests, completions, ready surface handles and release. The
  Win32 browser debug shell now wires `/debug/icon.raw` and `/debug/photo.raw`
  raw RGB565 fixtures, automatically submits mock decodes and schedules
  paint-dirty rerender after completion.
- The Win32 browser debug shell can load uncompressed 24/32-bit BMP resources
  from `.jfapp`/source packages as the in-bundle image V0 path, reusing the image
  surface cache and repaint flow.
- `AppImageSurfaceCache` now supports general ready-surface eviction by surface
  count and decoded-byte budgets while protecting surfaces referenced by the
  current display list. Render core now carries an `object-fit` subset
  (`fill`, `contain`, `cover`, `none`, `scale-down`) and a keyword/percentage
  one/two-value `object-position` subset through image display commands; the
  Win32 painter draws images using that position.
  The Win32 debug shell reports image-decode request rejections and completion
  failures through diagnostics, preserving the original `src`, stable failure
  reason and status for missing-resource, budget-rejection and decode-failure
  debugging. app-runtime now exposes `classify_app_image_failure(...)` /
  `app_image_failure_detail(...)` plus
  `AppImageSurfaceCache::diagnostic_detail_for_url(...)` so desktop tools and
  future embedded diagnostic ports can share the same image failure categories
  and stable cache-state fields after request or completion failures.
  PNG/JPEG/WebP, complex four-value/length-offset `object-position` and
  production MCU codecs remain future work.
- Hardened image cache lifecycle behavior: direct `AppImageSurfaceCache`
  completion handling now rejects stale app-instance completions, eviction can
  drop/report stale ready entries instead of stalling behind invalid handles,
  and the Win32 debug shell reports stale image-cache drops through diagnostics.
- Added `runtime_data_api.md` / `runtime_data_api_zh.md`, documenting the
  standard-subset runtime data API direction: asynchronous `XMLHttpRequest`
  first, `fetch()` only after bounded Promise/microtask support, tiny
  `localStorage` only when backed by a non-blocking app-private shadow, and
  system state mapped to web-adjacent events where possible.
- Added `AppLocalStorageShadow`, a compact in-memory helper for the standard
  `localStorage` V0 subset that enforces the app-private KV policy without
  performing host I/O on the UI task.
- Added `AppXmlHttpRequest`, a platform-neutral async XHR V0 state machine over
  `NetworkFetchMock`/host completions, covering GET, abort, readyState/status,
  response text and standard event sequencing used by the JS binding.
- Exposed an async `XMLHttpRequest` GET V0 subset through the JerryScript bridge
  and wired Win32 browser scripting builds to a debug network mock so host
  completions dispatch JavaScript callbacks on the main task.
- Exposed a tiny `localStorage` V0 subset through the JerryScript bridge when a
  host binds a non-blocking `AppLocalStorageShadow`; Win32 browser scripting
  builds provide a debug shadow cleared on active app instance changes.
- Extended the host-optional JerryScript `Audio()` V0 subset with
  `onended`/`onerror`, `addEventListener`/`removeEventListener` for `ended` and
  `error`, a public runtime dispatch hook for host status events and Win32
  debug-shell `ended` dispatch after local/package playback.
- Added `.jffont` V0 binary font supplement output to
  `jellyframe_font_pack_gen`, reusing the existing `BitmapFont` glyph data model
  without C++ pointers or compile-time symbols as groundwork for future dynamic
  in-bundle `.jfapp` fonts.
- Added `BitmapFontResource`, which parses `.jffont` bytes into a read-only
  `BitmapFont` view that reuses the existing bitmap font measurement and
  painting backend.
- Added `AppFontSet` and wired it into `AppRuntimeHost` so `.jffont` resources
  load, clear and switch with `app_instance_id`; the Win32 package loader reads
  manifest `fonts` declarations and attaches `.jffont` resources to the current
  runtime state.
- Added `--use-app-fonts` to the Win32 browser shell so in-bundle `.jffont`
  resources can explicitly participate in layout and paint for dynamic font
  supplement validation; the default path still uses GDI text.
- Completed the first A4 app lifecycle contract pass: `AppRuntimeHost::crash_current()`
  reuses the unified teardown rule, and the Win32 shell now binds package
  loading, scripting, timers, input and completion pumping to the active
  `app_instance_id`; app load failures release the instance and return to the
  system shell.
- Added B3/B4 platform-neutral mocks: `NetworkFetchMock` provides a
  fixture/handle/completion contract for future manifest/profile-gated runtime
  network data, and `AppPrivateKvStorageMock` provides app-id-isolated async KV
  storage semantics with budget checks.
- Added `storage.kv` capability summaries to package reports and the C++
  package manifest reader for later runtime storage gates.
- `jellyframe_cli.py package/check/preview/install` now runs font resource
  preflight by default; `--no-font-check` skips it explicitly.
- Added shared `PipelineStatistics` accounting for DOM, render, layout, layer,
  display-list, framebuffer, resource and arena usage.
- Added arena capacity and waste accounting so embedded benchmarks can separate
  live object bytes from block-allocation slack.
- Added low-cost `StyleResolver` candidate-cache statistics for entries,
  cached rule references, hits, misses and budget clears.
- Added a lightweight pipeline diagnostics sink. The HTML parser, CSS parser,
  style resolver, render tree, layout and layer tree now report budget caps,
  skipped input, ignored declarations and degraded pipeline events to desktop
  tools.
- Expanded diagnostics fallback coverage. The HTML tokenizer/tree builder now
  reports unusual tags, attributes, character references, unclosed raw text and
  unmatched end tags; script collection reports module/unknown script skips and
  external load failures; package/resource loading, inline style parsing and
  software renderer/paint fallbacks also report the triggering field.
- Added `jellyframe_pseudo_browser --diagnostics-json`, a structured desktop
  report for pipeline statistics, script status, package resource loads and
  component diagnostics.
- Added a GitHub Actions CI workflow that builds the Windows validation target,
  runs core tests, checks Python/VS Code tooling and exercises package pipeline
  diagnostics.
- Added README app-gallery screenshots rendered by the JellyFrame pseudo
  browser from the starter app templates.
- Added Host/HAL capability-profile fields for async, media, network and app
  bundles, preparing optional image/audio/lightweight-video services, runtime
  network data requests and installable bundles.
- Added an optional host-services contract that defines the V0 shape for generic
  jobs/completions, image surfaces, audio handles, lightweight video, fetch
  responses and installable-bundle registries.
- Added a `host_services` core helper module with bounded request/completion
  queues and a generation-checked host handle table for future installable apps,
  images, audio and network services.
- Added `AppLifecycleController` for active `app_instance_id` assignment,
  foreground/suspended state and request/completion/host-handle cleanup during
  app switch or exit.
- Added `AppRuntimeHost`, a bounded state container that combines app lifecycle,
  request/completion queues and the host handle table for desktop shells and MCU
  hosts wiring optional services.
- Added `.jfapp` V0 installable-bundle output. `tools/package_app.py` and
  `jellyframe_cli.py package` can now emit little-endian, uncompressed,
  fixed-index binary resource bundles and report bundle CRC/SHA-256 plus section
  sizes.
- The pseudo browser and Win32 browser shell can now load installable bundles
  directly with `--app path.jfapp`, making it possible to compare bundle output
  against source-package directories.
- Added a desktop installed-app registry mock. `jellyframe_cli.py registry
  install/list/path/remove` validates `.jfapp` bundles, installs through staging,
  atomically commits the registry and prepares the system-shell app-manager path.
- Added `samples/apps/system/sample_launcher` and modeled the Win32 App Manager
  launcher as a privileged JellyFrame App role; `--launcher-app` can point to a
  different trusted launcher app.
- Added ESP32-S3 N16R8 benchmark defaults and a 16 MB partition table, and
  recorded the 2026-06-19 real-chip baseline: 16 MB flash, 8 MB octal PSRAM and
  a passing 300x300 / 40 cards / 20 iterations full pipeline.
- Added an optional ESP32-S3 Waveshare 1.47-inch bring-up profile for
  `ESP32-S3-Touch-LCD-1.47`: Kconfig-selectable JD9853 SPI LCD initialization,
  AXS5106L touch probing, packed RGB565 dirty-rectangle flush and a 172x320
  timer resource fixture. The profile is disabled by default and remains a
  validation adapter, not a product backend.

### Changed

- CSS media query evaluation now receives the actual pseudo-browser/Win32
  viewport at page load. Recognized but non-matching `@media` blocks are
  reported as informational branch selection instead of warning-level skipped
  CSS, and responsive reports now include `paintBounds` so clipped layout boxes
  do not look like visible horizontal overflow.
- Public samples, templates and script/runtime tests now use package-local
  standard paths such as `/data/weather.json` and `/audio/tone.wav`; Win32-only
  debug fixtures stay shell internals. The old debug-only `app://...` fixture
  scheme was removed; before 1.0, JellyFrame intentionally avoids compatibility
  shims for private syntax that was never part of the documented Web subset.
- Package reports now include a stable `serviceIntent` summary for requested
  network, storage, audio and background-service manifest intent without
  implying host authorization.
- Host service workers can now pop requests by `HostServiceJobKind`, preventing
  network, storage, image and media workers from accidentally consuming each
  other's queued jobs.
- Updated HAL, host abstraction, run-loop, app-packaging and roadmap docs after
  reviewing ESP32-S3 decode experiments: MP3 and small MJPEG/image decode may
  be optional host services, H.264 is not in the default ESP32-S3 profile, and
  networking remains runtime data fetch only, not remote page-resource loading.
- App manifests/schemas now include a `role` field and reserved system
  capabilities. Declaring launcher/watchface/settings roles does not grant
  privileges; host/profile policy still owns authorization.
- Pseudo browser, pipeline dump, embedded host demo and virtual-board benchmark
  now report memory/budget-oriented pipeline statistics through the same helper.
- Render, layout and layer tree counting now use explicit work stacks instead
  of recursive helper walks.
- Software compositor users can now cap offscreen compositing pixels from
  `HostBudgets`; oversized opacity/composited layers degrade to direct
  per-command opacity instead of allocating a large temporary framebuffer.
- `SoftwareCompositor::render()` now rejects oversized primary framebuffers
  before allocation when a framebuffer pixel budget is configured.
- Microbench and virtual-board benchmark now print style candidate-cache
  statistics so computed-style sharing decisions can be based on app data.
- Retired the old text-search compatibility scanner. `jellyframe_font_resource_check`
  is now retained only for deterministic font resource work such as used-character
  collection, bitmap font budget estimates and font coverage checks.
- Renamed the former `jellyframe_capability_check` binary to
  `jellyframe_font_resource_check`; the old name remains only as historical
  wording.
- `jellyframe_cli.py package` and `check` now run pseudo-browser pipeline
  diagnostics by default. `preview` is itself a full pipeline run. Font resource
  checks still run only when font options are requested.
- CLI `check`, `preview` and `package` now merge pseudo-browser diagnostics into
  the JSON report under `pipelineDiagnostics`. Errors fail by default; warnings
  remain advisory unless `--strict` is passed.
- The VS Code helper now consumes `pipelineDiagnostics` in its report panel and
  inline diagnostics, makes `preview` write a report, and adds a command to open
  the selected package in the Win32 browser shell.
- Removed the loose `watch_calculator` fixture to avoid shipping an app that was
  intentionally close to a proprietary watch calculator design.
- ESP32-S3 resource bundle generation now runs as a build dependency instead of
  configure-time process execution, so edited HTML/CSS/JS/manifest resources
  can regenerate without forcing a full CMake reconfigure.
- Split `SoftwareCompositor` constructors to keep ESP-IDF C++ toolchains away
  from ambiguous/default aggregate option parameters while preserving the image
  painter path.
- JerryScript `XMLHttpRequest` and `Audio` constructors are now exposed only
  when the host has bound the matching network or audio adapter, so apps can
  use standard `typeof` capability checks and unsupported targets do not expose
  unusable APIs.
- Script event objects now use a lightweight event-kind tag instead of RTTI for
  mouse/wheel field projection. Base `Event("click")` remains a generic event
  and no longer risks being treated as a fake mouse event on embedded builds.
- Added stable `FrameUpdateReason`/`FrameUpdateStatistics` diagnostics and
  surfaced them in Win32 frame capture output, so full-frame fallback work can
  be attributed before adding retained rendering structures.
- `element.textContent` now updates an existing sole text child in place instead
  of replacing the child node, avoiding unnecessary `DomDirtyTree` full-frame
  planning for common timer/counter/rAF labels.
- Added the standard-shaped `element.className` reflection to the JerryScript
  DOM subset, backed by the existing `class` attribute and style/layout dirty
  path.
- Win32 animation pumping now sets only the root aggregate paint-dirty bit for
  timeline sampling instead of marking the document as a local dirty node. The
  `jelly_motion_lab` frame-capture probe now stays on dirty-rect repaint after
  the first frame instead of falling back to full-frame repaint.
- Win32 frame capture now reports attempted dirty fallback details, including
  attempted rect count, max attempted dirty area and the largest dirty node
  observed before a full-frame fallback.
- Added a Win32 motion-lab dirty-frame CTest regression that requires the
  90-frame animation soak to stay at one full frame followed by dirty-rect
  frames.

## 0.3.0-dev - 2026-06-18

### Added

- Refreshed the starter app templates and `samples/apps/packages/watch_weather` into
  modern watch-style UI fixtures, then verified their 300x300 output through
  the pseudo browser.
- Added Win32 `--app` package preview/capture parity with the pseudo browser,
  including manifest viewport loading, package-local CSS/script resources and
  fixed-viewport capture output.
- Moved the platform-neutral embedded host bring-up demo source under
  `ports/embedded_host_demo` while keeping the executable name unchanged.
- Consolidated sample resources under `samples/` and moved native C++ validation
  tools under `tools/native`, removing the mixed-purpose top-level `examples`
  directory.
- The render tree now skips pure formatting whitespace text nodes outside
  preserving contexts, which keeps indentation from polluting block/grid/flex
  layout and reduces wasted render/layout objects.
- Added support for `repeat(N, minmax(0, 1fr))` as a simplified fixed grid
  column template for common keypad/card UIs.
- Added PolyForm Noncommercial 1.0.0 licensing, a commercial-license contact
  note and README wording that clearly describes JellyFrame as noncommercial
  source-available software.
- Added README files to the public source, example, test, tool, preset, schema,
  template and port directories so cloned repositories are easier to review.
- Added the first M12 `DomOwner` prototype plus JerryScript detached-node
  statistics and budget enforcement for script-created or removed DOM nodes.
- Added platform-neutral budget stress tests and pseudo-browser script runtime
  diagnostics for timers, listeners and detached DOM node counts.
- Completed the current M10 text/font workflow scope with capability-check
  font profile recommendations for tiny, symbol-only, Chinese app subset,
  Chinese standard and global product font packs.
- Documented the ESP32-S3 audit conclusion that LVGL/vendor SDKs should
  remain optional thin panel/input/text hooks, not the primary JellyFrame
  renderer backend.
- Added the first M7.6 HTML parser compatibility batch: parser budget
  diagnostics for node/depth/attribute limits, a compact common named-entity
  table and Windows-1252 legacy numeric-reference remaps.
- Added shared render-time text normalization so DOM text keeps author
  whitespace while layout/layer output still collapses ordinary display text.
- Added first-time developer onboarding docs (`HOW_TO_START.md` /
  `HOW_TO_START_zh.md`) and a bilingual `docs/README` index that separates
  technical contracts from active project/process documents.
- Renamed the project to `JellyFrame`; `WearWeb` is now documented only as the
  early codename.
- Added platform-neutral `TextMeasureProvider` so layout can use host text
  metrics while keeping font APIs outside `jellyframe_render_core`.
- Added minimal text paint semantics to display commands: horizontal alignment
  and single-line versus wrapped text.
- Added Win32/GDI text measurement injection alongside the existing GDI text
  painter for more faithful UTF-8/Chinese desktop validation.
- Added bilingual text backend documentation covering measurement/painting
  contracts and fallback limits.
- Added font coverage support to `jellyframe_font_resource_check`: it can emit
  non-ASCII used characters and verify them against a UTF-8 font coverage file.
- Added button/crown-friendly focus navigation on `InputController`:
  `focus_next()`, `focus_previous()` and `activate_focused()`.
- Added bilingual embedded HAL API documentation for board ports, including
  ESP32-S3 mapping notes.
- Added bilingual porting work guides for ESP32-S3/RTOS/LVGL ports, covering
  phased tasks, implementation requirements, acceptance checks and boundaries
  that require core work first.
- Added a `ports/virtual_board` desktop virtual-board benchmark and normalized
  the ESP32-S3/QEMU experiment into a `ports/esp32s3-idf` bring-up project.
- Added a bounded ESP32-S3 static resource bundle hook for local HTML/CSS and
  classic-script assets, including a generated C++ table and P2 smoke resources.
- Added bilingual ESP32-S3 QEMU PSRAM gradient benchmark documentation with
  4M/8M/16M/32M timing data and memory-capacity recommendations.
- Added a platform-neutral static bitmap font backend with measurement and
  painting callbacks for generated embedded font packs.
- Added `jellyframe_font_pack_gen`, a desktop BDF subset generator that emits C++
  `BitmapFont` headers for embedded builds.
- Added `jellyframe_embedded_host_demo`, a platform-neutral static-resource demo
  that wires HTML/CSS parsing, bitmap text, focus activation and RGB565
  framebuffer presentation without Win32, files or hardware I/O.
- Added first host device capability structs for board ports, covering display,
  input, memory, budgets and optional host services.
- Added `render_core/budget.h` helpers that map `HostBudgets` into HTML/CSS parser,
  render/layout/layer/display-list, dirty-rectangle and JerryScript
  timer/listener limits.
- Replaced per-node DOM attribute `std::unordered_map` storage with a compact
  sequential `AttributeList`, reducing heap overhead for small embedded UI nodes
  while keeping the existing map-like call shape.
- Added a core `MonotonicArena` memory utility with block based linear
  allocation, reverse-order destruction and full arena reset as the base for
  future DOM/render/layout/layer lifetime allocation.
- Added an arena-backed render tree build path and exercised it from microbench,
  virtual board and ESP32-S3 benchmarks to validate document-lifetime
  allocation.
- Added an arena-backed layout tree build path, switched embedded-oriented
  benchmarks to it and covered it with core regression tests.
- Added an arena-backed layer tree build path, switched embedded-oriented
  benchmarks to it and covered it with layer-tree regression tests.
- Added a bounded `StyleResolver` candidate-rule cache for repeated id/class/tag
  patterns while preserving per-node selector matching and cascade semantics.
- Added iterative DOM subtree teardown and whole-subtree `textContent`
  replacement to reduce stack pressure on deeply nested generated documents.
- Added bilingual DOM arena feasibility notes documenting why direct DOM arena
  allocation is deferred for mutable/scripted documents.
- Added iterative `compute_dom_statistics()` instrumentation and surfaced DOM
  depth/attribute counts from pipeline diagnostics.
- Added bilingual project status and milestone documents that define the
  hardware-neutral mainline scope, completed capabilities, merged port-support
  code and the next core milestones.
- Added paint-only DOM dirty state for form-control value/checked/selection
  changes, enabling the Win32 shell to reuse render/layout and repaint bounded
  dirty rectangles for common control interaction.
- Added platform-neutral linked stylesheet collection through a callback-based
  `document_style` API. Core code still performs no file or network I/O; example
  tools and the Win32 shell provide local-file loading for validation.
- Added usable default styling for common HTML5 semantic/content elements:
  `a`, `mark`, `blockquote`, `summary`, `details`, `address`, `hgroup`,
  `progress` and `meter`.
- Added simple software painting for `progress` and `meter` value bars.
- Added `jellyframe_win32_browser --capture` to render a page through the Win32/GDI
  text path and write a BMP/PPM image for visual inspection.
- Added a lightweight platform-neutral form-control state layer for common
  embedded-app controls: text inputs, textareas, checkboxes, radios, ranges and
  selects.
- Added core input APIs for UTF-8 text input, simple key handling and stateful
  control activation.
- Added DOM mutation primitives for the JerryScript bridge: child insertion and
  removal, attribute changes, `textContent` updates and dirty flags for
  tree/attribute/text/style/layout invalidation.
- Added bilingual JerryScript integration planning documents covering runtime
  lifecycle, binding ownership, milestones, risks and the first interactive demo
  target.
- Added optional `jellyframe_script` JerryScript runtime shell, gated behind
  `JELLYFRAME_BUILD_SCRIPTING=OFF` by default so `jellyframe_render_core` remains independent
  from JerryScript headers and libraries.
- Added initial `jellyframe_pseudo_browser --script` support for scripting builds:
  it evaluates one external JavaScript file and reports the result or exception.
- Added `src/script/samples/classic/runtime_probe.*` as the first scripting
  acceptance page.
- Added M3 minimal DOM bindings for JerryScript: `window`, `document`,
  `getElementById`, `createElement`, `createTextNode`, `appendChild`,
  `removeChild`, `setAttribute`, `getAttribute` and `textContent`.
- Added `src/script/samples/classic/dom_mutation_probe.*` to validate script-driven
  DOM mutation through the pseudo browser.
- Added M4 JavaScript event bindings for `addEventListener`,
  `removeEventListener`, event objects, default prevention and propagation
  control.
- Added scripting support to the Win32 browser shell so desktop native input can
  dispatch into JavaScript listeners and rerender dirty DOM mutations.
- Added `src/script/samples/classic/event_probe.*` for interactive event bridge
  validation.
- Added M5 JavaScript form-control properties for app UI: `value`, `checked`,
  `selectedIndex` and `select.value`.
- Added app-style acceptance examples for weather, clock, timer and calculator
  under `samples/apps/loose`.
- Added bilingual embedded app subset documentation describing what can be
  built after M6 and which browser assumptions are intentionally absent.
- Added M6 host-pumped timers: `setTimeout`, `clearTimeout`, `setInterval` and
  `clearInterval`.
- Added `jellyframe_pseudo_browser --pump-timers ms` for timer-driven script smoke
  tests without an interactive window.
- Added bilingual memory management review documents covering current ownership,
  embedded risks and allocator/container priorities.
- Added a single aggregate `jellyframe_render_core_tests` executable for platform-neutral
  regression coverage, replacing the many standalone test executables in normal
  builds.
- Added `JERRYSCRIPT_ROOT` CMake support for local official JerryScript source
  trees such as `third_party/jerryscript`.
- Added a responsive grid-card layout subset for embedded apps:
  `display:grid`, `repeat(auto-fit, minmax(<length>, 1fr))`, `gap`,
  `grid-auto-rows: minmax(<length>, auto)` and `grid-column`/`grid-row:
  span N`.
- Added `aspect-ratio` sizing for visual/media boxes.
- Added cheap approximate `box-shadow` painting as rounded translucent fills.
- Added developer-facing capability matrix documentation covering supported,
  degraded, lazy and deferred HTML/CSS/DOM/script/rendering features.
- Added physical edge CSS longhands for `margin-*`, `padding-*` and
  `border-*-width`.
- Added M7 classic document script loading: scripting builds collect and execute
  inline `<script>` and local external `<script src>` through shell callbacks.
- Added `document_script` helpers for platform-neutral script collection.
- Added a first host abstraction draft and `src/render_core/host.h` with resource,
  clock, frame sink and budget structs.
- Added `src/script/samples/classic/inline_loading_probe.*` for automatic document
  script loading validation.
- Added `font-weight` parsing/inheritance and display-list propagation, with
  approximate bold rendering in the core fallback and native weight selection
  in the Win32/GDI text path.
- Added lightweight list marker support: `list-style`/`list-style-type`,
  native-lite `ul`/`ol` markers and a tiny `::before content: counter(...)`
  path for common custom ordered lists.
- Added simple fixed grid column templates such as
  `grid-template-columns: 120px 1fr` for definition lists and settings-style
  structured data.
- Added dirty-rectangle framebuffer repaint through
  `SoftwareCompositor::render_into` and `HostFrameSink` presentation helpers.
- Added `dirty_region`, the first automatic dirty-rectangle source for direct
  text, attribute and form-control mutations. Tree mutations remain
  conservatively full-viewport.
- Added the first M8 frame-update planner and bilingual run-loop contract
  documents for host input, timer, dirty-update, repaint and present ordering.
- Added `FrameLoopOptions` / `FrameLoopPendingWork` planning helpers so hosts
  can cap input-event dispatch and script-timer pumping per frame without
  handing queue ownership to the core.
- Added `FramePipelineCacheState` / `make_frame_update_state` so hosts can build
  frame-update plans from a shared cache snapshot shape without transferring
  render/layout/layer ownership to the core.
- Added second-stage frame repaint planning so hosts recheck framebuffer reuse
  after layout resolves the new content height.
- Added long-running dirty-update smoke coverage to ensure repeated paint-only
  control changes keep bounded dirty rectangles and clear dirty flags.
- Added long-running frame-loop smoke coverage for bounded input/timer backlog
  draining and clean cached idle recovery.
- Added `compute_dirty_region(...)` diagnostics with clean, dirty-rect and
  full-frame modes plus explicit fallback reasons for M9 invalidation audits.
- Added stable dirty-region mode/reason names and surfaced the latest Win32
  validation-shell dirty repaint mode in the window title.
- Added `DirtyRegionStatistics` so tests and validation shells can accumulate
  dirty-rect/full-frame counts, dirty area and fallback reason distribution.
- Added dirty-region repaint-cost helpers so hosts can compare estimated dirty
  area against the viewport and choose full-frame repaint when partial flushes
  would no longer be worthwhile.
- Added `display_invalidation` diagnostics to count how dirty rectangles cover
  layers and display commands, and surfaced command coverage in the Win32
  validation shell title.
- Added `HostTextAdapter`, a platform-neutral bridge for LVGL/vendor text
  measurement and painting callbacks.
- Added font budget summaries to `jellyframe_font_resource_check` and font-pack
  size estimates to `jellyframe_font_pack_gen`.
- Added `embedded_framebuffer`, a platform-neutral `HostFrameSink` adapter that
  converts dirty rectangles into caller-owned RGBA8888/BGRA8888, RGB565/BGR565,
  RGB332, Gray8 or 1-bit monochrome display buffers.
- Added ESP32-S3 P3 display bring-up support: an 8 MB flash partition layout,
  RGB565 packed dirty-rectangle flush callbacks, scratch-buffer row packing and
  a QEMU display smoke path that exercises full-frame and partial dirty
  presentation.
- Added ESP32-S3 P4/P5/P6 bring-up smoke support: a tiny bitmap font, a bounded
  board input queue, focus/text/control validation and dirty-rectangle RGB565
  presentation checks.
- Added embedded-app JavaScript helpers: `children`, `parentElement`,
  simple-selector `matches`/`closest`, existing-attribute `dataset` snapshots,
  a small writable `element.style` object and boolean `hidden`/`disabled`
  reflection.
- Added mouse-like `pointerdown`/`pointerup` and `touchstart`/`touchend` event
  dispatch for wearable press feedback.
- Added the early `jellyframe_capability_check` desktop HTML/CSS/JS scanner for
  supported subsets, degraded features and unsupported browser APIs. This tool
  was later retired and replaced by pipeline diagnostics; its remaining font
  work was renamed to `jellyframe_font_resource_check`.
- Added conservative modern length function support for `min()`, `max()`,
  `clamp()` and simple `calc(A +/- B)` when arguments resolve to supported
  lengths.
- Added simplified `flex-wrap` row wrapping for common card/box layouts.
- Added simplified flex row sizing for common app layouts using `flex`,
  `flex-grow`, `flex-shrink` and `flex-basis`.
- Added bounded positioned layout for common `relative`, `absolute` and `fixed`
  app overlays using simple `top`/`right`/`bottom`/`left` offsets.
- Added a bounded conditional `@media` subset for `screen`/`all` queries using
  `min-width`, `max-width`, `min-height` and `max-height` against the parser
  viewport.
- Added a small CSS custom property resolution subset for direct
  `var(--token)` and `var(--token, fallback)` values inherited along the DOM
  path.
- Added adjacent and general sibling selector matching for `+` and `~`.
- Added dynamic pseudo-class style matching for `:hover`, `:active`, `:focus`,
  `:focus-within`, `:checked` and `:disabled`, with input-state dirty
  invalidation.
- Added `:is()` and `:where()` selector-list matching with max-argument and
  zero specificity respectively.
- Added a conservative `@supports` subset for declaration feature queries,
  including `not`, homogeneous `and`/`or` chains and safe block flattening.
- Added regression coverage for linked stylesheet merging, semantic fallback
  styles, inline highlight painting, DOM mutation invalidation and form-control
  fallback behavior. Scripting builds also add JerryScript runtime lifecycle and
  exception-path coverage.

### Improved

- Expanded bitmap font regression coverage for scaling, wide punctuation,
  bold approximation and missing high-codepoint fallback glyphs.
- Changed bitmap font glyph lookup from linear scan to binary search;
  generated glyph tables must stay sorted by Unicode codepoint.
- `textarea` and `title` now use a bounded RCDATA-like tokenizer path with
  character-reference decoding; `script` and `style` remain simplified raw text.
- Non-void HTML elements with a self-closing slash now follow HTML semantics and
  stay open; true void elements still remain leaf nodes.
- Folded the HTML Living Standard degradation audit into the roadmap as an
  HTML parser/DOM compatibility short track, prioritizing low-cost app-author
  surprises while keeping quirks mode and heavy historical compatibility out of
  scope.
- Improved inline layout so runs of text, links, highlights and inline controls
  flow horizontally and wrap by available width instead of stacking every inline
  node vertically.
- Preserved parent `text-align` for inline text runs in the simplified layout
  engine.
- Shrunk inline background/border painting to child text bounds so `mark` and
  similar inline elements do not fill an entire line.
- Treated common replaced controls/media nodes as leaf render objects so
  `select` options and unsupported media fallback text do not spill into the
  page layout.
- Improved default form-control sizing and support for `border: none`, keeping
  buttons shrink-wrapped while making unstylized inputs/selects more usable.
- Painted native-lite control affordances in the display list, including range
  tracks/thumbs, checked checkbox/radio marks, select arrows and text
  value/placeholder content.
- Forwarded Win32 character and Backspace input into the core control model and
  rerendered the existing DOM so desktop validation reflects live control
  changes.
- Replaced hash-table event listener storage with compact per-type listener
  groups, reducing ordinary embedded-page listener overhead while preserving the
  public event API.
- Gave form controls an intrinsic content line height in layout so selects and
  empty inputs remain readable without author-specified heights.
- Limited script form accessors to actual form controls, reducing wrapper
  property setup on ordinary DOM nodes.
- Updated the clock and timer app cases to use M6 `setInterval` instead of
  manual-only refresh.
- Improved simplified flex row layout to honor `column-gap`.
- Improved dirty rerender paths: root dirty checks are O(1), dirty clearing
  skips clean branches, unchanged `textContent` avoids invalidation and the
  Win32 shell no longer rebuilds the pipeline after clean input callbacks.
- Improved dirty-flag and dirty-region traversal to use explicit work stacks
  and aggregate-dirty pruning, reducing stack pressure on deeply nested
  embedded documents.
- Improved dirty-region layout matching to scan previous/current layout trees
  once and aggregate dirty-node bounds, avoiding repeated full-tree searches for
  pages with multiple dirty nodes.
- Improved frame-update planning for structural DOM changes so `DomDirtyTree`
  no longer retains a previous layout tree that would only lead to a
  conservative full-frame repaint.
- Improved the Win32 browser dirty repaint path to use the shared second-stage
  repaint planner instead of duplicating layout/framebuffer size checks.
- Improved the Win32 browser dirty repaint path to fall back to full-frame
  repaint when estimated dirty rectangles exceed 70% of the framebuffer area.
- Tightened dirty-region repaint-cost helpers so a 100% threshold still rejects
  conservative estimates that exceed the viewport area.
- Avoided paint dirty invalidation for no-op form activations such as clicking
  an already checked radio button or cycling a single-option select.
- Improved core text fallback to measure and paint UTF-8 by codepoint instead
  of treating every non-ASCII byte as a separate glyph.
- Improved the bitmap font backend so missing glyphs draw a visible stable-width
  fallback box instead of silently reserving empty space.
- Improved text wrapping heuristics so single unbreakable symbols are not
  treated as multi-line text when their measured width slightly exceeds a small
  control.
- Improved grid layout so auto-width grid items are laid out against their
  assigned track width, preserving centered button text after stretch.
- Preserved explicit grid item heights and margins during grid placement.
- Updated pseudo/Win32 browser shells to use body/html background as the canvas
  clear color instead of always clearing to white.
- Updated the calculator example to use the supported grid/gap subset
  instead of relying on inline-block whitespace.
- Updated scripting and roadmap documentation to treat M7 script loading as
  available and shift the next major work toward host presentation and dirty
  rectangles.
- Updated architecture, host abstraction and compatibility planning documents
  to align next-step guidance with the hardware-neutral mainline scope.
- Fixed child-combinator selector parsing with whitespace around `>`, so rules
  such as `.list > li` no longer accidentally match deeper descendants.
- Fixed form-control state changes so text input, select, range and other
  control interactions mark DOM dirty and trigger Win32 shell rerendering.
- Improved keyboard behavior for interactive controls: datalist-backed text
  inputs can accept the first matching candidate with Tab/Enter, and selects
  can move through options across `optgroup` boundaries with Up/Down.
- Added Win32-shell hash anchor scrolling for `<a href="#id">` validation
  pages.
- Updated `jellyframe_pseudo_browser` to present through `HostFrameSink` while
  preserving BMP/PPM validation output.
- Updated the Win32 browser shell to reuse its framebuffer and repaint only
  computed dirty rectangles after non-structural DOM changes.
- Added embedded framebuffer backend documentation and updated host/roadmap
  docs to make platform text and wearable navigation the next priorities.
- Implemented `hidden` rendering semantics and disabled form-control behavior
  for pointer/text/control activation paths.

### Notes

- Superseded development reports/plans were archived outside the workspace:
  old modern/full-pipeline compatibility analyses, the completed JerryScript
  integration plan and the old embedded-app subset status note.
- `jellyframe_pseudo_browser` still uses the tiny built-in bitmap font when no
  platform `TextPainter` is injected, so non-ASCII text appears as fallback
  glyphs in BMP smoke-test output. The Win32 browser shell uses GDI text
  measurement and painting for readable UTF-8/Chinese validation.
- Local linked stylesheets are resolved by the example/Win32 helper relative to
  the CSS path passed on the command line. Missing linked files are ignored
  conservatively, matching the engine's graceful-degradation policy.
- `@container` and `object-fit` remain deferred. Container queries need bounded
  style/layout feedback handling; object-fit should wait for real image decode.

## 0.2.0-dev - 2026-06-15

### Added

- Added CPU framebuffer rendering with `FrameBuffer`, `SoftwareRasterizer` and
  `SoftwareCompositor`.
- Added source-over alpha compositing, opacity-layer offscreen compositing and
  BMP/PPM image output helpers.
- Added `jellyframe_pseudo_browser` for full-pipeline framebuffer validation.
- Added core `Event`, `MouseEvent`, `WheelEvent` and `EventTarget` support.
- Added DOM-style capture, target and bubble event dispatch with
  `preventDefault`, propagation stopping and one-shot listeners.
- Added layer-aware hit testing over layout/layer geometry, including z-index
  ordering, overflow clipping and text-node normalization to element targets.
- Added platform-neutral `InputController` for pointer move/down/up, click
  synthesis, wheel dispatch and hover/active/focus tracking.
- Added Windows-only `jellyframe_win32_browser`, an interactive validation shell
  that renders through the core pipeline, blits the framebuffer with GDI,
  injects native text painting and forwards mouse/wheel input into
  `InputController`.
- Added viewport scrolling to the Win32 browser shell. Wheel events are still
  dispatched through the core input controller before the shell performs the
  desktop default scroll action.
- Added `document_style` helpers that collect embedded `<style>` element text
  and merge it into author CSS for end-to-end tools and the Win32 shell.
- Added lightweight support for common static-page CSS: fractional lengths,
  `rem`/`em`, `max-width`, horizontal `margin: auto`, `line-height` and
  `text-indent`.
- Added regression tests for events, hit testing, input synthesis, embedded
  styles and wrapped-text layout.
- Added bilingual events/hit-testing scope documents and updated architecture,
  optimization and README documentation.

### Optimized

- Changed `EventTarget` listener storage to allocate lazily so ordinary DOM
  nodes do not carry an empty listener table.
- Split native text painting out of the core software renderer through an
  optional `TextPainter` callback. The core keeps a pure C++ bitmap fallback and
  no longer links Win32/GDI.
- Optimized opaque rectangle fill with direct row fills.
- Clipped offscreen compositing before iterating pixels.
- Hardened framebuffer resize pixel-count calculation against integer
  multiplication overflow.
- Increased wrapped-text line-height padding to avoid clipping with native
  desktop text metrics.

### Notes

- `jellyframe_render_core` remains platform-neutral. Windows libraries are linked only by
  Windows-specific example tools.
- The core text fallback is intentionally tiny and portable; the Win32 browser
  uses native GDI text for readable UTF-8/Chinese validation.

## 0.1.0-dev - 2026-06-13

### Added

- Created the initial C++17 CMake project and `jellyframe_render_core` library.
- Added tolerant HTML tokenizer/parser support with start/end tags, attributes,
  doctype, comments, text, raw-text and character references.
- Added resilient DOM construction with synthesized `html/body`, common implied
  end tags, void elements, unmatched-end-tag tolerance and parser resource
  limits.
- Added `jellyframe_dom_dump` for tokenizer output and ASCII DOM visualization.
- Added a tolerant CSS parser with comments, balanced block recovery, ordered
  declarations, selector-list splitting, `@layer` flattening and conservative
  recovery for unsupported enhancement blocks.
- Added lightweight CSSOM rule metadata, specificity, source order and cascade
  ordering.
- Added selector matching for tag, class, id, descendant, child, simple
  attribute selectors and `:root`.
- Added default style boxes for common controls and UI nodes such as forms,
  inputs, buttons, dialogs and media nodes.
- Added render tree, box-model layout, sparse layer tree and display-list
  generation.
- Added pipeline inspection tools: `jellyframe_style_dump`,
  `jellyframe_render_tree_dump`, `jellyframe_layer_tree_dump` and
  `jellyframe_pipeline_dump`.
- Added modern HTML/CSS compatibility samples and bilingual analysis documents.
- Added microbenchmarks, CTest registration and CMake options for examples,
  tests and benchmarks.
- Added bilingual documentation policy, roadmap, versioning, architecture and
  feature-scope documents.

### Optimized

- Streamed tokenizer output into DOM construction without storing a full token
  stream.
- Avoided tokenizer input copies when CR normalization is unnecessary.
- Indexed CSS rules by id/class/tag/universal buckets and precomputed selector
  parts during parsing.
- Used fixed cascade slots instead of per-node cascade hash maps.
- Kept layer creation sparse: ordinary boxes paint into their parent layer until
  clipping, stacking or compositing boundaries require a layer.
- Render Core CSS parsing now gives zero direct parser rule/declaration budgets
  the same unlimited meaning as its other optional parser limits, reports
  unterminated strings and declaration blocks, and keeps recovery deterministic.
- Style candidate collection now uses pointer-set deduplication across overlapping
  selector buckets, avoiding quadratic duplicate scans on large stylesheets.
- CSS recovery now diagnoses unterminated comments, and contextual style tests
  cover inline custom-property mutation invalidation.
- Layout now saturates outer box and flex-gap arithmetic for extreme valid CSS
  dimensions instead of allowing signed geometry wraparound.
- UTF-8 scanning now rejects malformed, overlong, surrogate and out-of-range
  sequences as bounded U+FFFD replacement scalars.
