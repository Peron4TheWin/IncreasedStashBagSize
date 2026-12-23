# Increased Stash Bag Size

Generously increases the capacity of stash bags in **GTA VI** story mode.

Loot keeps going into the same stash bag for far longer before the capacity bar fills, so you can carry much more marked bills, jewelry and narcotics in one bag. Loot values and drop rates are unchanged.

## Features

- Dramatically larger stash bag capacity
- Works for Jason and Lucia
- Standalone ViceHook plugin, no menu
- Always on, no configuration files or hotkeys
- No other dependencies

## Requirements

- GTA VI Xbox build 1.0.2.1 (PE timestamp `1794606036`)
- [ViceHook](https://github.com/0x000NULL/vicehook) 0.28.1 or newer (VODKA / VIctory / larp family)

## Installation

1. Install ViceHook 0.28.1 or newer if you do not already have it.
2. Copy `IncreasedStashBagSize.asi` into your `mods` folder, next to `ViceHook.dll`.
3. Start the game. The mod is active automatically.

The ready-to-install archive is `dist/IncreasedStashBagSize.zip` (also attached to the [v1.1.0 release](https://github.com/Peron4TheWin/IncreasedStashBagSize/releases/tag/v1.1.0)).

To check that the plugin loaded, open `IncreasedStashBagSize.log` from the `mods` folder. The active plugin writes a line starting with `installed:`. A `waiting:`, `bytes mismatch` or `hookInstall failed` line explains why it did not load.

## Compatibility

Version 1.1 uses ViceHook's `hookInstall` on the loot tag-lookup handler (`base + 0x03E8CA20`) instead of patching the shared VM native-dispatch site and code cave. It can run alongside VIUltimate and other plugins that patch that dispatch site.

## How it works

The game's stash-bag capacity is computed from item volume categories. The plugin hooks the bulk item-tag lookup handler used for loot queries and makes it report category 0, the smallest volume bucket, so the capacity bar barely moves while item values remain calculated normally.

The hook is removed cleanly when the plugin is unloaded.

## Uninstall

Delete `IncreasedStashBagSize.asi` from the `mods` folder.

## Support

Discord: **`_peron`**

If you need help, send me on Discord:

- The mod version and what happened (what you expected vs. what the game did).
- Your GTA VI build and loader: VODKA / VIctory / larp + ViceHook version.
- The files `IncreasedStashBagSize.log` and `ViceHook.log` from your `mods` folder.
- A list of your other `.asi` plugins (especially VIUltimate or anything else that hooks the game).
- A screenshot or short clip and the steps to reproduce the issue.

## Build

Requirements: Visual Studio Build Tools with the Desktop development with C++ workload.

```bat
build.bat
```

The output is `bin\IncreasedStashBagSize.asi`.

## Screenshots

![Cover](cover.png)

Live test with 94 marked bills and 8 jewelry items in one stash bag:

![Live test](screenshots/live_proof.jpg)

## License

MIT. See [LICENSE](LICENSE).
