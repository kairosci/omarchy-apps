# Task Board — Omarchy Apps Migration

## Sprint 0 — Baseline

- [x] Inventory targets, dependencies, and documented gaps in `tasks/plan.md`.
- [x] Distinguish GNOME/KDE dependencies from shared desktop protocols and formats.
- [x] Publish the plan and roadmap in the README.
- [x] Define the Omarchy visual style in `STYLE.md`; align Omasnap, Hype, Gliff, Omacalc, Omawrite, and Omasecrets with active Omarchy palette and font settings. Gliff follows the active `colors.toml` and watches for palette changes.
- [x] Select Qt's generic platform theme in each GUI app before Qt initialization; four offscreen startup checks confirmed no GTK platform-theme plugin load.

## Sprint 1 — Folio: app-owned bookmarks and recent items

### Task 1 — Move Folio pins to app-owned JSON

**Description:** Make Folio's JSON bookmark file the source of truth for pins and remote bookmark URIs, importing the legacy GTK bookmark file without changing it.

**Acceptance criteria:**
- [ ] New pins are written under `$XDG_CONFIG_HOME/folio/bookmarks.json`.
- [ ] The legacy bookmark file is imported once; the source remains unchanged and is not reread after a successful import.
- [ ] Valid remote URIs and labels survive import and subsequent local pin edits for plugin use.

**Verification:** Focused coverage for import, malformed data, duplicates, and pins; build `cmake --build build/folio`.

**Dependencies:** Sprint 0 complete.

**Likely files:** `apps/folio/src/places.*`, Folio tests, `apps/folio/README.md`, `apps/folio/docs/plugins.md`.

**Size:** Medium.

### Task 2 — Define Folio's recent-items store

**Description:** Use Folio's app-owned recent-items XBEL under `$XDG_DATA_HOME/folio`, importing the existing desktop history without changing the source.

**Acceptance criteria:**
- [ ] Existing local recent entries are imported once and the XBEL source remains untouched.
- [ ] Folio-owned recent data has a documented schema and handles invalid entries safely.
- [ ] A user can clear Folio's recent list without changing other apps' history.

**Verification:** Focused coverage for migration, invalid entries, pruning, and clearing; build Folio.

**Dependencies:** Task 1.

**Likely files:** `apps/folio/src/foldermodel.*`, `apps/folio/src/backend.*`, Folio tests.

**Size:** Medium.

### Task 3 — Folio records its own recent items

**Description:** Record files opened in Folio and make Recents independent of future GTK-produced XBEL updates.

**Acceptance criteria:**
- [x] Recents shows files opened in Folio in time order and skips unavailable files.
- [x] Opening, navigation, and the file chooser do not depend on GTK writing `recently-used.xbel`.
- [ ] Ordering, limits, hidden files, and cancellation during slow scans remain correct.

**Verification:** Folio compiles; tests remain to be run. Recents imports existing desktop history once, then reads Folio's own file.

**Dependencies:** Task 2.

**Likely files:** `apps/folio/src/foldermodel.*`, `apps/folio/src/backend.*`, Folio tests.

**Size:** Medium.

### Checkpoint — Folio storage

- [ ] Focused checks and Folio build pass.
- [ ] Data migration is reversible and documented.
- [ ] Recents and sidebar no longer need GTK files for Folio-created data.

## Sprint 2 — Folio: backend without GIO/GVfs

- [x] Compare non-GNOME backends for SFTP, SMB/WebDAV, UDisks volumes, eject, and trash; see `apps/folio/docs/backend-migration.md`.
- [x] Define the URI-based storage boundary and migration sequence in `apps/folio/docs/backend-migration.md`.
- [x] Replace Folio sidebar volume discovery and release actions with UDisks2 over QtDBus; keep the UDisks drive identity stable through asynchronous eject/unmount.
- [ ] Verify on removable media with multiple mounted filesystems and an unlocked encrypted volume; confirm eject/unmount failures are surfaced safely.
- [ ] Migrate and verify each flow while preserving supported behavior.
- [ ] Remove GIO/GVfs from Folio only when no required source or flow depends on it.

## Sprint 3 — Omasecrets

- [x] Add registered D-Bus integration tests using synthetic Rosec v2/v3/v4 fixtures; verify multi-provider import, same-path adoption, encrypted backup bytes, and no partial writes on corrupt secondary input.
- [ ] Verify wrong-password handling and the backup restore procedure; real user vaults remain untouched until dedicated test fixtures exist.
- [x] Verify `$XDG_CONFIG_HOME/rosec/config.toml` discovery and that configured Rosec vaults prevent empty-vault initialization.
- [ ] Exercise Secret Service and XDG portal clients in an isolated session.
- [ ] Document criteria and limitations before proposing system-keyring replacement.

## Sprint 4 — Gliff

- [x] Implement local file and directory clipboard offers and receive staging on both Gliff client and server; enforce manifest limits, exact advertised file sizes, cancellation, and acknowledgement backpressure.
- [ ] Run a local desktop-to-remote-desktop clipboard smoke test, including directory trees and interrupted transfers.
- [x] Add VA-API H.264 hardware encoding with OpenH264 software fallback.
- [ ] Evaluate/implement non-stdio server transports against explicit product needs.
- [ ] Verify round trips, failures, builds, and a local client/server session.

## Sprint 5 — Monorepo closeout (17 apps)

- [x] Build a target × dependencies × integrations × package-status matrix in `docs/dependency-matrix.md`; package recipe presence is separated from source-package verification.
- [x] Build all 17 application executable targets from their existing build directories (2026-12-04).
- [ ] Audit recipe sources and dependencies before calling packages synchronized.
- [ ] Remove unnecessary GNOME branding/assets (Adwaita Sans, GNOME Files translation guidance) and verify Qt theme loading.
- [ ] Classify intentional interoperability formats (clipboard) and explicit legacy imports (GNOME Keyring) separately from runtime dependencies.
- [ ] Audit GNOME/KDE dependencies and metadata across all 17 targets.
- [ ] Verify package/install for every target and update documentation.
- [ ] Publish the feature-parity matrix and explicitly accepted limitations.
