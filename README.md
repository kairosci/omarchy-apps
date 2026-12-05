# Omarchy Apps

A single source repository for Omarchy's desktop apps. Every app stays a separate program and package target.

## Imported C++ apps

- Fantasi
- Flowtunes
- Folio
- Hype
- Monologue
- Omadoc
- Omadisk
- Omasecrets (in progress)
- Omacalc
- Omacut
- Omasnap
- Omaview
- Omawrite
- Plain
- Signed
- Omarchy SSH Passphrase (`ssh-askpass`)

Omadoc is the native C++ PDF reader intended to replace Papers, and Omadisk is the native C++ disk utility intended to replace GNOME Disks. Omasecrets is an in-progress Secret Service replacement with encrypted vault storage, a separate Omarchy-themed unlock UI, caller-owned sessions, and collection/item CRUD including secret transfer. It supports both plain and standard DH-encrypted Secret Service sessions; an isolated `secret-tool` smoke test covers storing, looking up, locking, and unlocking synthetic data. Its XDG Secret portal backend stores a stable per-app secret and checks that calls come from the active portal broker, but client interoperability remains unverified. Rosec v2/v3/v4 adoption verifies configured local providers, backs up the primary encrypted vault, and reuses its file path. Live vault import has not been exercised, so Omasecrets is not ready to replace the system keyring. GTK applications and freedesktop portal protocols remain supported, with no KDE components.

Gliff's C++ port is under `apps/gliff/`. Its protocol library has AVC444 and BT.709 conversions, frame headers, CBOR message envelopes, parsers for the current wire-message variants, version negotiation, and clipboard file path and size caps. A shared clipboard transfer engine handles text and file offers, requests, chunked payloads, acknowledgements, aborts, and transfer limits on both client and server sessions. File and directory selections, including empty directories, are transferred through private temporary staging and exposed as local file URLs; symbolic links and non-local URLs are rejected. The server validates the initial hello, routes typed session controls, captures and H.264 encodes frames with VA-API and falls back to OpenH264 software encoding, and streams them over `gliff-server --stdio`; remote key and pointer input reaches Wayland virtual devices. It mirrors the focused Hyprland output by default, accepts `--output <name>` to select one, and accepts `--headless` for a private output that follows client resize requests. `--low-bandwidth` selects single-stream 4:2:0 and a reduced bitrate; `--full-chroma` requires dual-stream 4:2:0. The event-driven capture worker provides transport backpressure and cancellable capture, and the Wayland capture session composites the remote cursor into each frame. The Qt Quick client connects over SSH, decodes H.264 video, forwards keyboard and pointer input, follows remote output size in headless mode, tracks local XKB layout changes through a Wayland watcher, and remembers up to 20 recent SSH destinations locally without storing credentials. Its Qt Quick Controls follow the active system palette and Omarchy's Material styling. It accepts `--server-bin`, `--low-bandwidth`, and `--full-chroma` to configure the remote server. An SSH process wrapper and Hyprland IPC cover instance discovery, monitor control, options, DPMS, and scale-aware modes. Hardware encoding is implemented; non-stdio server modes and a live local-to-remote clipboard smoke test remain open. See [`docs/gliff-clipboard.md`](docs/gliff-clipboard.md) for transfer limits and staging behavior.

The imported projects retain their upstream Git histories and license files. Each app remains a separate CMake and package target within this shared source repository.

## Migration roadmap

The repository-wide plan for replacing GNOME application dependencies while keeping the Omarchy apps independent of both GNOME and KDE is tracked in [`tasks/plan.md`](tasks/plan.md). The current dependency inventory and the next executable sprint are in [`tasks/todo.md`](tasks/todo.md).

The 17-target dependency, integration, and package-recipe inventory is in [`docs/dependency-matrix.md`](docs/dependency-matrix.md). Package recipes are currently maintained outside this source repository; their presence does not imply they package the C++ targets here.

New and migrated app UI follows Omarchy's active `colors.toml` palette and configured system font. GUI entry points select Qt's generic platform theme so Omarchy's session GTK theme is not initialized; each app supplies its own Omarchy styling. Gliff reads palette changes live and uses the configured `monospace` alias. See [`STYLE.md`](STYLE.md) for the shared visual rules and upstream references.

## Build one app

Configure exactly one app at a time from the repository root:

```bash
cmake -S . -B build/folio -DOMARCHY_APP=folio
cmake --build build/folio
cmake --install build/folio --prefix /usr
```

Each app's `bin/build` script selects itself through the same root CMake project.
