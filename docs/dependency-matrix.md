# App and Dependency Matrix

This inventory records the 17 independent C++ targets exposed by the root
CMake project. Build requirements come from each app's `CMakeLists.txt`; the
packaging column is a read-only check of the adjacent `omarchy-pkgs` checkout
on 2026-12-04. A package recipe's presence does not prove that it builds or
ships this monorepo's C++ source.

| Target | Purpose | Direct non-Qt build dependencies | Platform and service integrations | Package recipe status |
| --- | --- | --- | --- | --- |
| Fantasi | Generate images with local models | None declared outside Qt | D-Bus; local model runtime and network APIs | Recipe exists outside this repo |
| Flowtunes | Generate music with local models | None declared outside Qt | D-Bus; local model runtime and network APIs | Recipe exists outside this repo |
| Folio | File manager and file chooser | GIO, gio-unix, Fontconfig; optional Wayland client | GIO/GVfs remote mounts and trash/default-app integration; UDisks2 over QtDBus for volume discovery/eject; FileManager1 and file chooser portals | Recipe exists outside this repo |
| Gliff | Remote desktop over SSH | xkbcommon, wayland-client, OpenH264, FFmpeg libavcodec/libavutil | Wayland capture/input, Hyprland IPC, SSH; VA-API H.264 with OpenH264 fallback | C++ recipe proposed in [omarchy-pkgs#4770](https://github.com/omacom/omarchy-pkgs/pull/4770); upstream package still targets Rust/GTK4/libadwaita |
| Hype | Markdown presentations and visual slide editor | libwebp, libwebpdemux, zlib; Qt PDF is optional | D-Bus and XDG portals | Recipe exists outside this repo |
| Monologue | Webcam recorder | libpulse, libturbojpeg | PulseAudio/PipeWire Pulse interface; Qt Multimedia camera support | Recipe exists outside this repo |
| Omadoc | PDF viewer and form filler | Poppler Qt 6, Fontconfig | D-Bus and XDG portals | Recipe proposed in [omarchy-pkgs#4746](https://github.com/omacom/omarchy-pkgs/pull/4746) |
| Omadisk | Disk and filesystem utility | Fontconfig | UDisks2 over D-Bus | Recipe proposed in [omarchy-pkgs#4746](https://github.com/omacom/omarchy-pkgs/pull/4746) |
| Omasecrets | Secret Service and XDG Secret portal implementation | OpenSSL Crypto, libsodium | D-Bus Secret Service and XDG Secret portal | Recipe proposed in [omarchy-pkgs#4746](https://github.com/omacom/omarchy-pkgs/pull/4746); portal client verification remains open |
| Omacalc | Calculator | None declared outside Qt | D-Bus | Recipe exists outside this repo |
| Omacut | Video trimmer/editor | Qt Multimedia | D-Bus; FFmpeg command-line integration | Recipe exists outside this repo |
| Omasnap | Wayland screenshot and annotation app | LayerShellQt, wayland-client, libdeflate | Wayland capture/input; Hyprland layer-shell behavior | Recipe exists outside this repo |
| Omaview | Picture, video, and audio viewer | wayland-client, wayland-protocols; Qt GuiPrivate headers | Wayland inhibition and media playback | Recipe exists outside this repo |
| Omawrite | Markdown writing app | None declared outside Qt | D-Bus and XDG file chooser portal | Recipe exists outside this repo |
| Plain | Text editor for config and plain-text files | None declared outside Qt | D-Bus, XDG file chooser portal | Recipe exists outside this repo |
| Signed | PDF signing and form filling | Poppler Qt 6, libqpdf | D-Bus and XDG portals | Recipe exists outside this repo |
| SSH Passphrase (`ssh-askpass`) | Prompt for SSH passphrases | libsodium | Qt Quick dialog launched by SSH_ASKPASS | Recipe proposed in [omarchy-pkgs#4746](https://github.com/omacom/omarchy-pkgs/pull/4746) |

## Audit notes

- All 17 targets are implemented in C++ and built independently through
  `OMARCHY_APP` at the repository root.
- GIO/GVfs is a direct dependency of Folio and remains until its remote mount,
  trash, and default-app flows have replacements with equivalent behavior.
- D-Bus, Secret Service, XDG Desktop Portal, UDisks2, and clipboard MIME types
  are interoperability interfaces. Their use is tracked separately from
  GNOME application and library dependencies.
- Each GUI application entry point selects Qt's `generic` platform theme
  before constructing its application object. Offscreen startup checks for
  Omacalc, Gliff, Folio, and Omawrite, with the session theme forced to `gtk3`,
  confirmed that those apps did not load Qt's GTK platform-theme plugin.
- The adjacent package tree's current main branch has recipes for 13 target
  names. PR #4746 proposes recipes for Omadoc, Omadisk, Omasecrets, and SSH
  Passphrase, while PR #4770 switches Gliff's recipe to this C++ implementation.
  These recipes are not published until their package pull requests land.
- No Arch package recipe is maintained in this source repository today.
