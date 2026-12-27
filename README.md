# SoSLeague

External League of Legends platform written in C++17 for Windows. It reads game memory from a separate process and draws through a transparent DirectX 11 overlay.

> **Archived.** This is an old learning project, kept for reference only. The offsets target patch 10.24, so it does not work with current versions of the game.

## What's inside

- Game object, spell and HUD readers
- Attack range drawing
- Auto smite for dragon, baron and herald
- Experimental orbwalker
- Pattern scanner

## Layout

- `SoSLeague` - the main console application
- `DirectXOverlay` - static library with the overlay and drawing code

## Building

The solution targets Visual Studio 2019 (toolset v142), Win32, and needs the legacy DirectX SDK (June 2010) with `DXSDK_DIR` set.
