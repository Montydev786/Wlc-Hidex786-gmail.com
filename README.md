# DeskMon - a desktop interface for Winlator & Wine
Made & developed by Monty.  GitHub: https://github.com/monty786-dev/Winlator-Wine-Look-changer-Win4Wine-Android-
Also by Monty: Files by Monty (file manager for Wine & Winlator) - https://github.com/monty786-dev/Winlator-Files-Application

Plain Win32 C, built with mingw-w64 (no .NET / WPF / UWP / DWM).

* `MontySetup64.exe` / `MontySetup32.exe` - installer (DeskMon embedded). Installs to `Program Files\Monty Shell`.
* `MontyShell.exe` = DeskMon: taskbar, reveal bar, previews, Start panel, desktop mode, window look changer / Theme Lab, settings.
* Run `MontyShell.exe` again to open the settings (single instance). Command line: `/bg`, `/settings`, `/restart`.

## Repository files
* `assets/icon.ico` - application icon (embedded at build time).
* `assets/author.png` - your photo for the About window (optional; embedded if the file exists).

Build: `make all`. The GitHub workflow uploads the exes plus `build.log`, `errors.txt`, `warnings.txt`.
