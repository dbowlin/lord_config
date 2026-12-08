# LORD Config

A standalone Windows GUI editor for [Legend of the Red Dragon](https://en.wikipedia.org/wiki/Legend_of_the_Red_Dragon) (LORD) **4.07 / 4.08** BBS door game data. Open your LORD data directory, edit settings and records in a modern interface, and write changes back to the original file formats with validation and backup support.

> Prebuilt binaries are published on the [Releases](https://github.com/dbowlin/lord_config/releases) page. Source in this repository does not include the executable.

## Features

- **Game options** — `lord.dat`, `lordext.dat`, and related flag files (`NOANSI.DAT`, `NOCHAT.DAT`, `WINGAME.DAT`, `GAMEOVER.DAT`)
- **Nodes** — `node0.dat` … `nodeN.dat` multi-node BBS configuration
- **Players** — full `player.dat` editing (stats, equipment, flags, skills, daily limits)
- **Monsters** — `LENEMY.DAT` with DOS ANSI preview
- **IGMs & security** — `3RDPARTY.DAT`, `IGMSEC.INI`, `LOCKOUT.DAT`
- **Text & time** — `time.dat` and editable phrase/list files (`BADWORDS.DAT`, `GOODSAY.DAT`, etc.)
- **Utilities** — folder backup, built-in color picker, optional DOS compatibility patch, light/dark UI themes

Record layouts match LORD’s documented structures (`LORDSTRC.PAS` / original `LORDCFG.EXE` behavior) so edits stay compatible with the game.

## Screenshots

**Game options**

![Game options tab](lord1.png)

**Monster editor** (ANSI preview)

![Monster editor](lord2.png)

**Player editor** — profile and combat

![Player profile](lord3.png)

**Player editor** — wealth, daily limits, and flags

![Player wealth and flags](lord4.png)

## Requirements

- Windows 10 or later
- A LORD **4.07+** installation with its data files in one folder (the directory containing `lord.dat`, `player.dat`, etc.)

## Building from source

Pure C (Win32 API). Compile `lord_editor.c` with `lord_data.h` and `lord_theme.h`, link `lord_editor.res` (from `lord_editor.rc` / `lord_editor.ico`), and include `comctl32`, `uxtheme`, `dwmapi`, `shell32`, and `comdlg32`.

Example with the Visual Studio developer command prompt:

```bat
rc /fo lord_editor.res lord_editor.rc
cl /O2 /W4 /DUNICODE /D_UNICODE lord_editor.c lord_editor.res user32.lib gdi32.lib comctl32.lib uxtheme.lib dwmapi.lib shell32.lib comdlg32.lib ole32.lib /Fe:lord_config.exe
```

## Usage

1. Launch **LORD Config** and choose **Open Folder…** pointing at your LORD data directory.
2. Select a section in the left navigation and edit values.
3. Use **Save Tab** for the current section or **Save All** before exiting.
4. Use **Backup Now** before large changes.

## Acknowledgments

Legend of the Red Dragon is a classic BBS door game. This tool is an independent utility for sysops maintaining LORD 4.07/4.08 installations; it is not affiliated with the original authors or publishers.