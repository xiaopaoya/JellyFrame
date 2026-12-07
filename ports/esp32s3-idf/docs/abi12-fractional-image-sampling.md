# WS147 ABI12 Fractional Image Sampling

> Last updated: 2026-12-07; Applies to: 0.6.0-dev

Runtime PR #166 adopts signed Render Core 0.15.0 / ABI12 and canonical frame
v14 on host package consumers. The WS147 port needs a separately selected Core
source tree. Its default source remains the bundled ABI3 implementation, which
does not implement fractional image sampling.

## Isolated IDF Build

Use the signed Core 0.15.0 source archive whose SHA-256 is
`5004bb60061f31c7addd3b15aa95c4fb46f0137832a875a8ecdd8d8fba9c201c`. Extract
it outside the Runtime checkout. Export ESP-IDF 5.3.1, then configure a fresh
build directory. Put `sdkconfig.ws147_core_text.defaults` before
`sdkconfig.ws147_installed_worker_acceptance.defaults` so Core Text/BMP are
enabled and the native Band Shell is disabled for the installed-worker
lifecycle endpoint.

```powershell
& 'E:\Dependencies\EmbeddedSDK\esp-idf-v5.3.1\export.ps1'
$buildDir = 'E:\Experiments\ws147-abi12-fractional-acceptance'
$coreDir = 'E:\Experiments\render-core-0.15.0\jellyframe-render-core-0.15.0'
python "$env:IDF_PATH\tools\idf.py" -B $buildDir `
  -D "SDKCONFIG=$buildDir\sdkconfig" `
  -D "SDKCONFIG_DEFAULTS=sdkconfig.ws147_core_text.defaults;sdkconfig.ws147_installed_worker_acceptance.defaults" `
  -D "JELLYFRAME_RENDER_CORE_SOURCE_DIR=$coreDir" `
  -D "JELLYFRAME_JERRYSCRIPT_ROOT=E:\Workspaces\JellyFrame\third_party\jerryscript" `
  -D "JELLYFRAME_BUILD_SCRIPTING=ON" `
  -D "JELLYFRAME_BUILD_SCRIPT_TASK_RUNTIME=ON" `
  -D "JELLYFRAME_ENABLE_R3_SCRIPT_EVENTS=ON" `
  -D "JELLYFRAME_ESP32S3_IMAGE_VERSION=0.6.2-abi12-fractional1" build
```

Check `esp-idf/jellyframe_render_core/generated/jellyframe_render_core_profile.json`
and `jellyframe_render_core_port_provenance.txt` in that build directory. They
must identify version 0.15.0, ABI 12, the signed source hash and the
`paint.fractional-image-sampling` family. The generated sdkconfig must select
`RUN_DEVICE_IMAGE_LIFECYCLE_ACCEPTANCE`, Core Text, BMP, and script-task
runtime, with Band Shell disabled. The ELF alone is not hardware acceptance.

## Evidence and Remaining Device Check

- Installed-frame admission tests select v14 only for canonical Core Text with
  the fractional sampling API and BMP adapter. They retain v10 when that
  capability combination is absent.
- The ABI12 installed-image source now forwards fractional callbacks to the BMP
  sampler. Its installed-resource-owner regression paints a two-color BMP at a
  half-pixel phase, verifies the expected source pixels, and confirms that a
  translated crop preserves the same phase and snapshot lifetime.
- The JFDP provider preserves the fractional-sampling family as profile
  metadata for Core ABI12 and later without assigning it a new JFDP/1 feature
  bit. Its release tests cover profile validation and manifest propagation.
- Windows source-override build and focused installed-frame admission tests
  passed with Core 0.15.0 / ABI12. The installed Core Text tests passed with
  BMP enabled and disabled. Runtime app and script-worker test suites passed.
- ESP-IDF 5.3.1 built the installed-worker lifecycle image against the exact
  Core 0.15.0 source archive. The image uses a dedicated 16 MiB layout and
  fits the 8 MiB factory partition. No board flash or package rendering result
  is claimed by this build.

Device acceptance still needs a signed app bundle with a deliberately
fractional repeated BMP background. Install it through the WS147 lifecycle
endpoint, verify the manifest reports Core 0.15.0 / ABI12 and the worker frame
selects v14, then check the rendered tile phase, crop behavior, and navigation
on the board. Record the exact firmware and app identities with the result.
