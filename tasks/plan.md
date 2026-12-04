# Omarchy Apps Migration Plan

## Objective

Complete the Omarchy apps in this monorepo that replace GNOME apps and services with Omarchy-owned implementations. Keep the product free of GNOME and KDE apps, libraries, and services. All 17 C++ targets are in scope for the dependency, integration, and packaging audit. Shared freedesktop protocols (D-Bus, Secret Service, XDG Desktop Portal, UDisks) and external clipboard formats remain allowed when they provide interoperability; they are not by themselves GNOME or KDE dependencies.

## Verified baseline

- The root CMake project exposes 17 independent targets: Fantasi, Flowtunes, Folio, Gliff, Hype, Monologue, Omadoc, Omadisk, Omasecrets, Omacalc, Omacut, Omasnap, Omaview, Omawrite, Plain, Signed, and Omarchy SSH Passphrase.
- The apps use Qt 6/QML as their UI foundation. The dependency inventory found no KDE components.
- Folio is the main remaining GNOME stack dependency: it uses GIO/GVfs for remote mounts, app association, and some trash operations; UDisks2 over QtDBus handles volume discovery/eject. Legacy GTK bookmarks and desktop recent-items XBEL are import-only sources; Folio's pins and recents now live in app-owned files. One plugin example in `apps/folio/docs/plugins.md` still invokes `gio` for remote transfers.
- Non-runtime GNOME references remain: some apps override the session Qt platform theme to avoid loading the GTK plugin, and Folio's translation guide uses GNOME Files as its naming reference. Omasnap now uses Omarchy's `monospace` system-font alias. The `x-special/gnome-copied-files` clipboard format is intentionally retained for interoperability.
- Omasecrets already imports/adopts Rosec vaults, reuses the primary vault path, and creates an encrypted backup. Interoperability with live vaults and Secret Service/portal clients is not yet verified, so it is not ready to replace the system keyring. Migration must reuse existing vaults, preserve provider separation, and never initialize an empty vault when configured Rosec data exists.
- Gliff has a C++ client/server and chunked text and file clipboard transfer. File offers preserve directories and empty folders, reject symlinks/non-local URLs, stage downloads privately, and enforce count/path/size limits with cancellation and backpressure. VA-API H.264 encoding with OpenH264 fallback is implemented; a local desktop-to-remote-desktop clipboard session and server modes beyond stdio remain unverified/incomplete.
- The README does not yet provide a migration process or per-app status beyond Omasecrets and Gliff.

## Migration rules

1. Do not add KDE apps, KDE Frameworks, Plasma, KIO, or equivalent dependencies.
2. Do not add GNOME dependencies (GTK/libadwaita/GIO/GVfs or GNOME services). Remove existing dependencies only after replacing their behavior; do not remove user-facing features to make a dependency disappear.
3. Keep shared freedesktop protocols and formats where they provide external compatibility. Classify them separately from GNOME dependencies.
4. Omasecrets adopts existing local Rosec vaults. It must not create an empty vault when configured vaults exist, must not delete source vaults, and must preserve a recoverable encrypted backup.
5. Each sprint should leave the branch buildable and deliver a complete vertical slice with acceptance criteria and verification.

## Roadmap and dependencies

### Sprint 0 — Baseline and plan (complete)

- Inventory all 17 targets, desktop dependencies, documented gaps, and compatibility limits.
- Distinguish GNOME dependencies from shared freedesktop APIs and formats.
- Publish this plan and task board in `tasks/`.
- Define the Omarchy visual style in `STYLE.md` from the active palette and configured system-font rules; align Gliff's live Material palette and monospace alias and Hype's editor monospace font with those settings.

### Sprint 1 — Folio: app-owned bookmarks and recent items

- Replace GTK bookmarks and GTK XBEL as active storage with Folio-owned files under `$XDG_CONFIG_HOME/folio` and `$XDG_DATA_HOME/folio`.
- Import existing local bookmarks and recent items once, without rewriting or deleting source files; document remote URI handling.
- Record items opened in Folio and preserve pin/unpin, ordering, refresh, and error handling.
- Acceptance: focused coverage for idempotent import, malformed data, pins, and recents; build Folio; GTK source files remain untouched.
- Recents uses an app-owned XBEL file after a one-time import from the desktop's `recently-used.xbel`; opening a file in Folio updates the app-owned history atomically.

### Sprint 2 — Folio: replace GIO/GVfs with feature parity

- Compare non-GNOME backends for SFTP, SMB/WebDAV, local volumes, eject, and trash before choosing an implementation; do not introduce KDE.
- Separate mount, volume/eject, trash-on-volume, and remote access from the UI and file model behind a narrow Folio interface.
- Migrate one flow at a time while preserving authentication prompts, file access, previews, copy/move, eject, and trash where supported.
- Remove GIO/GVfs and `gio-2.0` from CMake and packaging only after every supported flow has equivalent verification.
- Initial backend comparison and URI-based migration boundary: [`apps/folio/docs/backend-migration.md`](../apps/folio/docs/backend-migration.md).

### Sprint 3 — Omasecrets: Rosec adoption and compatibility

- Exercise the importer with Rosec v2/v3/v4 fixtures and multiple providers, including partial failure, wrong passwords, backup, and restore.
- Verify an existing vault is adopted at its existing path, secondary providers remain separate, and empty-vault initialization cannot run when Rosec data exists.
- Verify Secret Service and XDG Secret portal clients in an isolated session, including lock/unlock and restart recovery.
- Document installation and migration; do not enable system-keyring replacement before security and interoperability criteria pass.

### Sprint 4 — Gliff: file clipboard and transport

- Complete file clipboard transfer end-to-end, including bounds, cancellation, and backpressure on both client and server.
- Add VA-API H.264 encoding with an OpenH264 fallback. Build validation and a local VA-API smoke encode pass; a Gliff capture session still needs end-to-end verification.
- Implementation and supported clipboard limits: [`docs/gliff-clipboard.md`](../docs/gliff-clipboard.md).
- Specify and implement non-stdio server modes only where the product needs them; keep SSH/stdio supported.
- Acceptance: protocol round trips, interrupted transfers, size limits, builds, and a local client/server session.

### Sprint 5 — All-app audit and release readiness

- Record replacement target, build/runtime dependencies, compositor/portal integrations, and package-recipe status for all 17 targets in [`docs/dependency-matrix.md`](../docs/dependency-matrix.md); verify each external package's source and dependencies.
- Audit nonessential GNOME branding/assets and GNOME-oriented product references. GUI apps now select Qt's generic platform theme; four representative runtime checks confirmed that Qt did not load the GTK platform-theme plugin. Complete the remaining all-app metadata and asset audit.
- Remove GNOME dependencies other than intentional interoperability formats and explicit legacy-data import; verify no KDE app or dependency was introduced.
- Align README, package descriptions, desktop entries, and Omarchy requirements with actual behavior.
- Build and verify installation for every target; publish a feature-parity matrix and explicit remaining limitations.

## Overall completion criteria

All 17 targets and packages are coherent; declared replacements cover their supported upstream flows; Folio no longer depends on the GNOME stack; Omasecrets safely adopts existing Rosec vaults; Gliff covers the flows it claims to support; no KDE apps or components are present; and the README and dependency matrix match the source.

## Risks and mitigations

| Risk | Impact | Mitigation |
|---|---|---|
| Removing GIO before replacing mount/trash/volume behavior | File-manager feature loss or data-operation regressions | Migrate and verify flows independently; remove GIO only at the end of Sprint 2 |
| Treating GTK formats or freedesktop protocols as desktop dependencies | Broken interoperability or unnecessary data migration | Classify each use as library/runtime, service, protocol, or format |
| Live Rosec vaults differ from fixtures | Users may lose credential access | Explicit import, encrypted backup, untouched sources, and no automatic keyring activation |
| Gliff scope is too large for one sprint | Partial protocol implementation | Separate file clipboard, hardware encoder, and server transport checkpoints |

## Fixed decisions

- Work is scoped to this `kairosci/omarchy-apps` repository.
- Do not replace GNOME apps with KDE apps.
- Reuse and migrate existing local Rosec vaults; never create a new vault when configured vaults are present.
- Publishing packages or automatically activating a system service is outside this plan.
