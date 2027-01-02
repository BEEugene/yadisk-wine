# yadisk-wine

The Windows Yandex.Disk 3.x client under Wine: a scripted install and a bridge for browser sign-in.

Why: Yandex.Disk over WebDAV barely works on large libraries (directory listings are not cached; with a million files it never finishes), and the console `yandex-disk` client does not cope with that volume either. The Windows 3.x client handles a million+ files, but it cannot simply be installed under Wine: the installer and the browser sign-in stumble over three things, which this set of scripts works around.

Tested on RED OS 8 (KDE Plasma, X11), Wine 11.0, client 3.2.51–3.2.53, a library of >1M files. It should work on any distribution with Wine 9+ — please report whether it did for you.

Russian version of this project: [gitflic.ru/project/beeugene/yadisk-wine](https://gitflic.ru/project/beeugene/yadisk-wine).

## ⚠️ Before you install

The `wintrust.dll` stub disables digital signature verification **in the whole prefix**. That is why a dedicated prefix `~/.wine-yadisk` is used by default: do not put anything but Yandex.Disk there. If you want to install into the shared `~/.wine`, you do so deliberately:

```bash
export WINEPREFIX="$HOME/.wine"
```

## Quick start

```bash
git clone https://github.com/BEEugene/yadisk-wine.git
cd yadisk-wine
ln -s "$PWD/bin/yadisk-wine" ~/.local/bin/yadisk-wine   # to call it from anywhere

yadisk-wine check          # dependencies
yadisk-wine prepare        # prefix + native crypt32/msasn1 + wintrust stub
yadisk-wine installer ~/Downloads/YandexDisk30Setup.exe  # web loader downloaded from disk.yandex.ru
yadisk-wine install        # the installer window opens on screen
yadisk-wine folder         # sync folder: ~/YandexDisk on the Linux side (optional, any DIR)
yadisk-wine downloads      # downloads folder: the system Downloads folder (optional)
yadisk-wine bridge         # yandex-disk:// bridge — required before signing in
yadisk-wine autostart      # start at login (optional)
```

Dependencies: `wine`, `winetricks`, `cabextract`, `mingw64-gcc` (RHEL/RED OS/Fedora: `dnf install wine winetricks cabextract mingw64-gcc`; Debian/Ubuntu: `apt install wine winetricks cabextract gcc-mingw-w64`).

**Signing in.** In the app window click “Sign in” → browser → pick the account. The page returns to the app through a `yandex-disk://…` link — that is what the bridge catches. Authorization codes are single-use and live for seconds: if nothing happened after the click, start the sign-in over.

## How it works

Three obstacles, three workarounds.

**1. The web loader deletes what it downloaded.** The site offers a ~4 MB loader that downloads the full distribution (66 MB) into `C:\ProgramData\Yandex\Yandex.Disk.2\` — and then deletes it: under Wine its byte counter counts exactly twice as much (`expected size: 66388504, received size: 132777008` in `YandexDiskSetup.log`). The direct link to the offline package does not work either. `yadisk-wine installer` runs the loader and takes the file at the moment it has reached its full size. Once the `wintrust` stub is in place the loader passes the signature check and goes on to start the full installer by itself — the script stops the loader and that installer after saving the file.

**2. The installer crashes on signature verification.** Wine's builtin `crypt32` cannot decode the signature structures (`0x80096004`), and without a native `msasn1` the check fails with `NTE_BAD_ALGID`. The real `crypt32.dll` and `msasn1.dll` from Windows 7 SP1 are installed (`winetricks crypt32` + extraction from the same package).

**3. The authorization link never arrives.** The installer registers the `yandex-disk` protocol only in HKCU, while Wine looks for it in HKCR on `ShellExecute`, and HKCU entries are not merged into HKCR. The bridge consists of a handler (runs `YandexDisk2.exe -url <link>` directly), a desktop file and a copy of the protocol registration in HKLM.

Without the third part `wine start 'yandex-disk://…'` silently does nothing; without the first two the installation stops at `VerifyEmbeddedSignature() failed`.

## Commands

| Command | What it does |
|---|---|
| `check` | checks dependencies and shows the prefix |
| `prefix` | creates the prefix |
| `crypto` | native `crypt32.dll` and `msasn1.dll` |
| `stubs` | builds and installs the `wintrust.dll` stub |
| `prepare` | `prefix` + `crypto` + `stubs` |
| `installer [FILE]` | obtains the full installer by capturing it from the web loader |
| `install` | runs the installer |
| `folder [DIR]` | sync folder (default `~/YandexDisk`) |
| `downloads [DIR]` | downloads folder (default: the system Downloads folder) |
| `bridge [--no-mime]` | the `yandex-disk://` handler, desktop file, HKLM; `--no-mime` — do not make it the default handler |
| `autostart` | start the app at login |
| `status` | what has been done |
| `uninstall` | removes the bridge and the stub; the prefix, the app and its data are left alone |

Environment variables:

- `WINEPREFIX` — the prefix (default `~/.wine-yadisk`);
- `YADISK_INSTALLER` — path to a saved full installer;
- `YADISK_BIN_DIR`, `XDG_DATA_HOME`, `XDG_CONFIG_HOME` — where to put the handler and desktop files (default: the standard user directories).

## After installation

- **Sync folder.** By default it is inside the prefix. `yadisk-wine folder [DIR]` (default `~/YandexDisk`) writes the folder into the registry before the first sign-in; a running client is stopped and started again. `yadisk-wine downloads [DIR]` does the same for the downloads folder. Later the same can be done in the client settings: give a path like `Z:\Data\YandexDisk` (`Z:\` in Wine is the Linux root). For a large library keep it on a big partition.
- **winetricks cache** can be removed after installation: `rm -rf ~/.cache/winetricks` (~1.6 GB — win7sp1 is downloaded in full).
- **Updates.** The client updates itself (verified on the 3.2.51 → 3.2.53 upgrade); the handler picks up the new version directory automatically.
- **Autostart.** The app schedules a Windows Task Scheduler job, which does not exist under Wine — `yadisk-wine autostart` replaces it.

## Known issues

- **The client crashes when the disk holding the sync folder is full.** On the `112, Disk full` error in `sync_core.log` the client terminates abnormally and crashes on every next start until space is freed. This is a defect of the client itself (verified on 3.2.51 and 3.2.52), not of Wine. The client syncs the whole Disk, so for a large library watch free space or disable sync of big folders in the client settings.
- **Overlay icons and the context menu** of the file manager do not work — those are Windows Explorer features. Sync itself works.
- **Running from `/tmp`.** On systems with `noexec` on `/tmp` Wine cannot start the installer from there — keep it in your home directory.

## What is tested and what is not

Tested on one machine (RED OS 8, Wine 11.0, X11): the full cycle from an empty prefix to working sync, the sign-in bridge, autostart, `status`, `uninstall`. On a scratch prefix `check`, `prefix`, `crypto`, `stubs`, `status`, `bridge --no-mime`, `autostart` and `uninstall` were run.
On a second machine (RED OS 8, Wine 11.0, X11, loader for client 3.2.53) the steps were done by hand from this instruction and `installer` was run through the script.

Not tested: other distributions and Wayland; running `installer`/`install` through this script on a clean machine (the steps were carried over from working scripts, but nobody has walked through the GUI with `yadisk-wine` yet). Reports in issues are welcome.

## License

MIT. The `wintrust.dll` stub is original code; `crypt32.dll` and `msasn1.dll` are taken by the script from the Microsoft Windows 7 SP1 update package that winetricks downloads — their use is governed by the Microsoft license.

## For maintainers

The Russian version lives on GitFlic (branch `main`), the English one on GitHub (branch `en`, pushed there as `main`). Make changes in `main`, then `git merge main` into `en` and translate the changed messages and docs.
