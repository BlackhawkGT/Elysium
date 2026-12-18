# Elysium

**[Discord](https://discord.com/invite/FxQ6Py6N3q)**

A native Windows, Linux and macOS version of *Mega Man Legends 2* (*Rockman DASH 2: Ōinaru Isan*, Capcom, 2000). Rebuilt from the PS1 decompilation.

**This project does not include any game assets. You need to provide the files of your own legally obtained copy of the game (PS1) to be able to run this.**

> [!IMPORTANT]
> To be transparent, this repository has had AI use to find issues (debugging) for efficiency, and changes are typically manually programmed.
> Some comments (but not all) are generated for memory keepsakes through Visual Studio (2022), and is better than none at all.
> The decompiled code has been mostly done with AI, because it just isn't feasible alone. The scripts were done manually to automate it.
>
> Contributions with AI only will be rejected. It is a tool, not to do it entirely for you.

## Requirements

- A PS1 copy of *Mega Man Legends 2* (USA) for English (the default), or *Rockman DASH 2* (Japan) for Japanese. The European version is not supported.
- 64-bit Windows, Linux or macOS.
- A Graphics Card that supports Vulkan. 

## Building

For building instructions please read the [building instructions](docs/building.md).

## Controls

You can change the controls in the game under Options > Controls > Remapping.

### MegaMan

| Action | Keyboard and mouse | Controller |
|---|---|---|
| Move | W A S D | Left stick or D-pad |
| Turn and look | Mouse | Right stick |
| Turn | ← → | LB / RB (L1 / R1) |
| Look up and down | ↑ ↓ | Right stick |
| Jump | Space | A (Cross) |
| Shoot | Left click | X (Square) |
| Special weapon | Q | Y (Triangle) |
| Lock on | Right click | RT (R2) |
| Talk, examine, open doors, Jet Skates | E | B (Circle) |
| Aim mode | C | LT (L2) |
| Center the view | Middle click | R3 |
| Pause | Escape | Start |
| Menu (items, equipment, map) | Tab | Back (Select) |

### Menus and messages

| Action | Keyboard | Controller |
|---|---|---|
| Selection | Arrow keys or W A S D | D-pad or left stick |
| Confirm | Enter or Space | A (Cross) |
| Back | Escape or Backspace | Y (Triangle) |
| Switch the menu's pages | Q / E | LT / RT (L2 / R2) |
| Scroll a list a page at a time | Page Up / Page Down | LB / RB (L1 / R1) |
| Skip a cutscene | Escape | Start |

With Japanese text, the controller changes Confirm to B (Circle) and Back changes to A (Cross).

### Other keys

| Key |  |
|---|---|
| Alt+Enter | Switch between a window and full screen |

With Debug tools turned on, F2 opens the warp menu, F3 shows the frame rate and timings, F4 opens the spawn menu, F5 fast-forwards, F8 rebuilds the shaders and F11 saves a report of what was drawn for bug reporting (F10 enables a 5 second lookback for it). *Do not use this unless you know what you're doing.*

---

*Mega Man Legends 2* and *Rockman DASH 2* are © Capcom Co., Ltd. Mega Man and Rockman are trademarks of Capcom. This is a fan project and isn't affiliated with or endorsed by Capcom.
