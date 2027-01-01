# Flipbook

**Load a loop, pick a recipe, and hear it chopped and rearranged in time. Chop Lab's 2,100 chop recipes as an MPC plugin of their own, by ECHOSCAPE.**

![Recipes page](images/recipes.png)

## Download

| File | For |
|---|---|
| [Flipbook-1.0.0-MPC.zip](releases/Flipbook-1.0.0-MPC.zip) | Every standalone MPC that takes external plugins (32-bit and 64-bit in one folder), and the MPC desktop software |

> Version 1.0.0 passes its tests on a computer but has not been tried on MPC hardware yet. Use a spare project first.

## Install

Needs MPC OS 3.10.1 or later.

1. In Preferences > Enhancements (Beta), switch on **Enable Enhancements** and **External Plugin Support**.
2. Unzip the file and copy the folder `ECHOSCAPE - VST - Flipbook` into `VST2 Plugins` at the top of your SD card, USB drive or internal drive.
3. Add a plugin track and pick Flipbook. It is an instrument, and it can sit beside Chop Lab.

## Pages

| Page | What it does |
|---|---|
| **Recipes** | 21 packs of 100 recipes, with your loop and its 16 steps on top. Surprise Me, Any Pack and Back |
| **Steps** | Place a chop on any of the 16 steps, repeat it, pitch it or play it backwards |
| **Chop** | How the loop is cut, where each chop starts, pitch, tempo and pads |
| **Find** | Load WAV or MP3 from any folder on any drive, and save the chops as WAVs |

![Steps page](images/steps.png)
![Chop page](images/chop.png)
![Find page](images/find.png)

A new track starts with a recipe on and plays when the MPC plays. Pads play the chops from C1 (MIDI 36).

## Build it

With [zig](https://ziglang.org) installed: `sh flipbook/build.sh`. The plugin folder lands in `flipbook/build/`.

| Folder | What is in it |
|---|---|
| `flipbook/` | The plugin: its name, pages and pictures |
| `engine/` | The chopping engine and recipes, shared with [Chop Lab](https://github.com/Echoscape/MPC-Chop-Lab) |
| `mpc/` | The MPC side, shared with Chop Lab, and the MPC plugin framework |
| `test/` | `flipbook_test.cpp` loads the built plugin and uses it the way an MPC does |

## Licence

MIT. The MPC plugin framework has its own notice in `mpc/framework/LICENSE-MPC-SDK.txt`, and the fonts' licences are in `flipbook/skin/art/fonts/`.
