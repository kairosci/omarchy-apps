# Omarchy SSH Passphrase

`omarchy-ssh-askpass` is a small Qt Quick prompt for SSH key passphrases. OpenSSH can invoke it through `SSH_ASKPASS`; it writes the accepted passphrase to standard output for its caller, clears its mutable buffers, and exits nonzero when the prompt is dismissed.

The prompt follows Omarchy's current theme and language. This app does not start an agent or add keys by itself.

Build it from the monorepo root:

```bash
cmake -S . -B build/ssh-askpass -DOMARCHY_APP=ssh-askpass
cmake --build build/ssh-askpass
```
