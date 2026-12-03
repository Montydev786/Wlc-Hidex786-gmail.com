# Taskbar & Desktop by Monty  (for Winlator / Wine)

Star / support: https://github.com/monty786-dev/Winlator-Wine-Look-changer

Plain Win32 C, built with mingw-w64 (no .NET / WPF / UWP / DWM).

After Costomization
<img width="2400" height="1080" alt="Screenshot_2026-11-27-17-47-46-927_com winlator" src="https://github.com/user-attachments/assets/67b6577a-d5f7-4bd8-9abf-be400b02a64b" />
This is also winlator in app's desktop mode after some settings changes.

| Program | What it is |
|---|---|
| `MontySetup64.exe` / `MontySetup32.exe` | Installer (both apps embedded). Run once, press **Install / Update**. |
| `MontyShell.exe` | Taskbar (with optional Cortana-style search box), reveal bar on any screen edge, hover previews, Start panel, desktop mode, **Settings** (Windows 10 style). |
| `WindowLookChanger.exe` | Title-bar skinner (started/controlled by MontyShell; transparency, themes, 25 icon presets). |

Open settings: run `MontyShell.exe` again (single instance).  Command line: `/bg` start hidden, `/settings`, `/restart`.

## Removed features
The custom cursor, all keyboard features and the full-screen-app section were removed (the cursor code also needed `OEMRESOURCE`, which is why `montyshell.exe` failed to compile before).

## Build log
Every CI run uploads a `BuildLog` artifact (`build-log.txt`, `error-log.txt`, `warning-log.txt`), prints the errors in the job log,
adds them to the run summary and creates one annotation per compiler error.

## Build
`make all`  (needs gcc-mingw-w64-x86-64, gcc-mingw-w64-i686, binutils-mingw-w64-*).
