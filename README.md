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

Omadoc is the native C++ PDF reader intended to replace Papers, and Omadisk is the native C++ disk utility intended to replace GNOME Disks. Omasecrets is the planned Secret Service and XDG Secret portal replacement; its encrypted vault, private file storage, lock lifecycle, and collection/item model are under development. The experimental `omasecretsd` currently implements caller-scoped `OpenSession` and `Close`; it is not ready to replace the system keyring. GTK applications and freedesktop portal protocols remain supported, with no KDE components.

Gliff's C++ port is in progress under `apps/gliff/`. Its protocol library has AVC444 and BT.709 conversions, frame headers, CBOR message envelopes, parsers for the current wire-message variants, version negotiation, and clipboard file path and size caps. The server validates the initial hello, routes typed session controls, captures and software-encodes H.264 frames, and streams them over `gliff-server --stdio`; remote key and pointer input reaches Wayland virtual devices. It mirrors the focused Hyprland output by default, accepts `--output <name>` to select one, and accepts `--headless` for a private output that follows client resize requests. `--low-bandwidth` selects single-stream 4:2:0 and a reduced bitrate; `--full-chroma` requires dual-stream 4:2:0. The event-driven capture worker provides transport backpressure and cancellable capture. An SSH process wrapper and Hyprland IPC cover instance discovery, monitor control, options, DPMS, and scale-aware modes. Clipboard transfer, cursor handling, hardware encoding, and non-stdio server modes remain to be ported.

The imported projects retain their upstream Git histories and license files. This local repository is not published or pushed.

## Build one app

Configure exactly one app at a time from the repository root:

```bash
cmake -S . -B build/folio -DOMARCHY_APP=folio
cmake --build build/folio
cmake --install build/folio --prefix /usr
```

Each app's `bin/build` script selects itself through the same root CMake project.
