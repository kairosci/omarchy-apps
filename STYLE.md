# Omarchy App Visual Style

Omarchy apps should look and feel like Omarchy itself. They follow the active
Omarchy theme and system font rather than imitating GNOME Adwaita, KDE Breeze,
or a generic desktop style.

## Theme and palette

- Read semantic colors from the active theme at
  `~/.local/state/omarchy/current/theme/colors.toml`.
- Use `background`, `foreground`, `dark_background`, `muted`, `accent`, and the
  named status colors according to their meaning. Do not copy one theme's hex
  values into app controls.
- Treat `accent` as a state and action color. Keep ordinary surfaces quiet and
  ensure text and icons retain readable contrast in every supported theme.
- Apps with custom-painted chrome should watch the active theme files and
  refresh when Omarchy changes themes. Apps using Omarchy's Qt platform theme
  should use the provided palette rather than reimplementing it.
- Omarchy exports `QT_QPA_PLATFORMTHEME=gtk3` for the desktop session. Apps
  that own their Omarchy palette and controls should set Qt's `generic`
  platform theme before constructing `QGuiApplication` or `QApplication`, so
  their UI does not initialize GTK just to obtain a platform palette.
- Qt Quick apps that provide their own Material palette should read the active
  Omarchy `colors.toml`, watch for theme switches, and bind Material's
  background, foreground, accent, and light/dark mode to that palette. Gliff's
  `GliffTheme` is the reference implementation for a compact Qt Quick client.
- Keep app-specific colors only where the product meaning must remain stable,
  such as the color of a document annotation. Do not let these override the
  Omarchy chrome palette.

## Typography

- Follow Omarchy's configured system font. The default installation selects
  JetBrainsMono Nerd Font; users can select another font from Omarchy's
  Appearance menu.
- In Qt, use the system font or the `monospace` fontconfig alias as appropriate
  so a user's Omarchy font selection is respected. Do not hard-code Adwaita,
  Inter, or another desktop's font as the application-wide UI font.
- Set a general-purpose Qt app font to `monospace` when the UI should follow
  Omarchy's configured font. Keep a fixed monospace face only for content
  whose format or user-selected editor setting makes that choice meaningful.
- Use a clear size and weight hierarchy. Reserve bold text for short labels and
  active states rather than whole panels.

## Surfaces and controls

- Keep windows and panels focused on the task. Use the active theme's surfaces
  and accent for focus, selection, and primary actions.
- Let Hyprland and Omarchy's Qt theme provide window decoration and global
  control styling. Do not draw a competing title bar or copy another desktop's
  window chrome.
- Prefer direct controls, restrained borders, and short labels. Use spacing and
  alignment to establish hierarchy instead of nested cards and decorative
  gradients.
- Respect keyboard navigation and the app's established Omarchy shortcuts.
  Focus must remain visible using the active accent.

## Icons and motion

- Treat launcher and dock icons separately from in-app action glyphs. Launcher
  icons use the stable `Icon=` name from the desktop entry, so Omarchy's icon
  set can replace them without changing the app. Keep the name consistent with
  the app ID and the icon installed by its package.
- For Omarchy-owned apps, the active Omarchy icon set is authoritative. Follow
  the Papercraft artwork and its theme-derived icon color roles; Arcade is the
  pixel-art alternative. Keep a package icon as a clear fallback, not as a
  competing desktop brand or a hard-coded copy of one Omarchy theme. New
  Omarchy app icons should be contributed to Omarchy's icon sets so users get
  them consistently in the launcher, dock, and titlebar.
- In-app action icons use one compact, legible visual language within each
  app: consistent optical size and stroke, simple silhouettes, and the active
  theme's foreground, muted, accent, or status color according to meaning.
  Follow the closest Omarchy app's existing glyph component before adding a
  new icon system. Keep brand marks and user content recognizable; theme the
  surrounding controls rather than recoloring their meaning.
- Do not depend on GNOME or KDE icon themes for core actions. Avoid mixing
  unrelated emoji, filled and outline glyphs, or icon families within one
  toolbar or menu.
- Keep animation brief and functional. Respect Omarchy's animation settings
  where the app integrates with them.

## Platform boundary

- Use Qt/QML and Omarchy integration points for app UI. Do not add GTK,
  libadwaita, KDE Frameworks, Plasma, or KIO for visual styling.
- XDG Desktop Portal, D-Bus, Secret Service, UDisks, and clipboard MIME formats
  may be used for interoperability. Their use does not authorize importing
  another desktop's visual language.

## References

- [Omarchy theming](https://github.com/omacom/omarchy/blob/quattro/docs/theming.md)
- [Omarchy app icon sets](https://github.com/omacom/omarchy/blob/quattro/docs/theming.md#app-icons)
- [Omarchy fonts](https://github.com/omacom/omarchy/blob/quattro/manual/38-fonts.md)
- Existing implementation patterns: `apps/omasnap/src/chrome-theme.cpp`,
  `apps/folio/src/theme.cpp`, and `apps/hype/src/theme.cpp`.

## What “the Omarchy style” means

This contract follows Omarchy itself: the active Omarchy theme, the font selected
through Omarchy, and the window behavior configured by Omarchy remain the source
of truth. Apps must not ship a second brand palette or impose another desktop's
visual language. The layout and controls can fit each app's task, while their
colors, typography, focus treatment, and window integration continue to follow
the user's Omarchy setup.

When a reference app already implements a behavior, use that app as the concrete
pattern before inventing a new one. Prefer the closest Omarchy app by task and
widget toolkit, then preserve its existing keyboard and interaction conventions.
