# WS147 ABI12 Fractional Image Sampling

> Last updated: 2026-12-08; Applies to: 0.6.0-dev

Runtime PR #166 adopts signed Render Core 0.15.0 / ABI12 and canonical frame
v14 on host package consumers. The WS147 port needs a separately selected Core
source tree. Its default source remains the bundled ABI3 implementation, which
does not implement fractional image sampling.

## Isolated IDF Build

Use the signed Core 0.15.0 source archive whose SHA-256 is
`5004bb60061f31c7addd3b15aa95c4fb46f0137832a875a8ecdd8d8fba9c201c`. Extract
it outside the Runtime checkout. Use the clean, fully initialized ESP-IDF 5.3.1
checkout at official commit `c8fc5f643b7a7b0d3b182d3df610844e3dc9bd74`. Put
`sdkconfig.ws147_core_text.defaults`, then
`sdkconfig.ws147_installed_worker_acceptance.defaults`, followed by
`sdkconfig.ws147_shaped_install_5m.defaults`. The last profile preserves the
previously qualified 5 MiB storage partition and 1,744,896-byte bundle slot.
Set `$trustManifest` to the reviewed public JFSG trust manifest containing the
device's accepted key ID.

```powershell
$runtime = 'E:\Workspaces\Runtime-anonymous-grid-owner-20261206'
$idf = 'E:\CodexTemp\abi4-mainline-20261115\idf-v5.3.1'
$trustManifest = 'E:\Experiments\ws147-abi12-fractional-trust-20261207.json'
& "$idf\export.ps1"
$buildDir = 'E:\Experiments\ws147-abi12-fractional-painter-5m-clean-idf-20261208-rebuild'
$coreDir = 'E:\Experiments\render-core-0.15.0-idf-source-20261207\jellyframe-render-core-0.15.0'
idf.py -C "$runtime\ports\esp32s3-idf" -B $buildDir `
  -D "SDKCONFIG=$buildDir\sdkconfig" `
  -D "SDKCONFIG_DEFAULTS=sdkconfig.ws147_core_text.defaults;sdkconfig.ws147_installed_worker_acceptance.defaults;sdkconfig.ws147_shaped_install_5m.defaults" `
  -D "JELLYFRAME_RENDER_CORE_SOURCE_DIR=$coreDir" `
  -D "JELLYFRAME_JERRYSCRIPT_ROOT=E:\Workspaces\JellyFrame\third_party\jerryscript" `
  -D "JELLYFRAME_ESP32S3_PACKAGE_TRUST_MANIFEST=$trustManifest" `
  -D "JELLYFRAME_BUILD_SCRIPTING=ON" `
  -D "JELLYFRAME_BUILD_SCRIPT_TASK_RUNTIME=ON" `
  -D "JELLYFRAME_ENABLE_R3_SCRIPT_EVENTS=ON" `
  -D "JELLYFRAME_ESP32S3_IMAGE_VERSION=0.6.2-abi12-fractional-painter5m1" build
idf.py -C "$runtime\ports\esp32s3-idf" -B $buildDir merge-bin `
  -o "$buildDir\factory-16mb.bin" --fill-flash-size 16MB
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
  translated crop preserves the same phase and snapshot lifetime. A second
  integration case publishes a CSS `background-repeat: round` image through a
  v14 Worker frame and renders it through the installed provider and BMP adapter.
- The JFDP provider preserves the fractional-sampling family as profile
  metadata for Core ABI12 and later without assigning it a new JFDP/1 feature
  bit. Runtime PR #174 fixes identity matching to compare wire-representable
  families and retain ABI12 profile-only families from an exact matched
  manifest. Provider unit, signed-provider and release tests passed 13/13,
  18/18 and 9/9; PR and post-merge CI passed.
- Windows source-override build and focused installed-frame admission tests
  passed with Core 0.15.0 / ABI12. The installed Core Text tests passed with
  BMP enabled and disabled. Runtime app and script-worker test suites passed.
- The clean ESP-IDF checkout built Runtime commit
  `d44070592116bf5711ba93a4267fdfc84dcd6ec1` with the 5 MiB WS147 profile,
  Core 0.15.0 / ABI12, and fractional image sampling. App BIN SHA-256 is
  `0d07caafa0128fbfb906a525b12fa29159c2fff84d8f21aa01ec18e92b305436`; the
  full factory image SHA-256 is
  `38892f72a1703df3618577f1ed9ba051273f6228bc5f7c6586cc15efe9ea8fc5`. The
  signed bundle limit is 1704 KiB, matching the 1,744,896-byte slot. Provider
  packaging validates the partition table, exact factory/app identity, clean
  IDF provenance, and nonempty device trust receipt.

The prepared local artifacts are under
`E:\Experiments\ws147-abi12-fractional-painter-5m-clean-idf-20261208` and
`E:\Experiments\ws147-abi12-fractional-painter-5m-provider-release-identity-fix-20261209`.
The signed acceptance app is
`E:\Experiments\ws147-fractional-sampling-app-20261207.jfsg` (28,820 bytes,
SHA-256 `b9ca273ad3c419a39f9808e0d6f747fa7d7aeeef106f73af69f3bff1dd69d1ec`).
Its report identifies app `org.jellyframe.acceptance.fractional`, the 172×320
target, Core 0.15.0 / ABI12, and the fractional sampling feature. The provider
configuration in the release package targets COM19. To install after verifying
the device identity against this image manifest, run the bundled provider from
its `provider` directory:

```powershell
python jellyframe_device.py --output jsonl --request-id fractional-acceptance-1 `
  --selector ws147-fractional-acceptance install `
  --bundle E:\Experiments\ws147-fractional-sampling-app-20261207.jfsg
```

On 2026-12-09 the connected COM19 board first reported the older
`0.6.2-abi11-inline-stage1` image. After the approved 5 MiB factory reset, the
16 MiB image above was written at offset zero with esptool v4.12.0. Esptool's
write-and-verify completed with the factory SHA-256 recorded above. The fixed
provider from the identity-fix release package then matched the device identity
to image `0.6.2-abi12-fractional-painter5m1`, Core 0.15.0 / ABI12, source revision
`d4407059...dcd6ec1`, 172×320 display and 1,744,896-byte slot. JFDP/1 omits the
profile-only fractional family from its wire feature bitset; the provider
reports that family only after the image identity and ABI12 manifest match.

The provider package was rebuilt with the identity fix. Its app BIN and factory
image hashes still match the manifest above. The signed app JFSG SHA-256 is
`b9ca273ad3c419a39f9808e0d6f747fa7d7aeeef106f73af69f3bff1dd69d1ec`. Device
installation, using the identity-fix provider source before its package was
rebuilt, returned `accepted` for all 28,820 bytes at registry generation 1.
Launch returned `ok` for `org.jellyframe.acceptance.fractional` version 0.1.0.
The application log endpoint returned no records. Human visual and
touch acceptance remains pending, including FRAME 0/1 tile phase, clipping,
NEXT interaction and comparison with the Chromium reference image.
