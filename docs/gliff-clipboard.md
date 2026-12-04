# Gliff file clipboard

Gliff synchronizes local file and directory clipboard selections across the
SSH session. It uses `text/uri-list` for the desktop clipboard and Gliff's
chunked file messages for the contents. Text clipboard synchronization keeps
using the existing MIME transfer path.

The sender accepts local readable files and directories. Directory trees
include hidden entries and empty directories; symbolic links and non-local
URLs are rejected. Duplicate top-level names receive a numeric suffix. The
receiver stages the complete selection before publishing file URLs to the
desktop clipboard, so a failed transfer never exposes a partially downloaded
selection.

Each offer is limited to 10,000 entries, 512 KiB of relative paths, and 4 GiB
of file contents. A single MIME item remains limited to 32 MiB. File contents
move in 256 KiB chunks with a four-chunk acknowledgement window. The receiver
checks each file against its advertised size; cancellation, truncation, source
changes, and write errors abort the transfer and remove its staging directory.

Received data is staged in a uniquely named `gliff-clipboard-*` directory in
the system temporary directory. The directory is private to the current user
and each completed file is owner-readable and owner-writable. A completed copy
is retained after the Gliff process exits because desktop clipboards hold file
URLs rather than file contents; system temporary-file cleanup eventually
removes these copies. Incomplete staging directories are removed on failure or
when a newer clipboard selection replaces them.

`GLIFF_BUILD_TESTS=ON` enables the registered `gliff-clipboard` test target. It
covers manifest safety, duplicate names, directory entries, multi-chunk and
concurrent file transfers, early EOF, and cancellation. The tests do not
replace a local desktop-to-remote-desktop clipboard smoke test.
