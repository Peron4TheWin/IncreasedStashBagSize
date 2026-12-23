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
- [ViceHook](https://github.com/0x000NULL/vicehook) (VODKA / VIctory / larp family)

## Installation

1. Install ViceHook if you do not already have it.
2. Copy `IncreasedStashBagSize.asi` into your `mods` folder, next to `ViceHook.dll`.
3. Start the game. The mod is active automatically.

The ready-to-install archive is `dist/IncreasedStashBagSize.zip` (also attached to the GitHub release).

## Uninstall

Delete `IncreasedStashBagSize.asi` from the `mods` folder.

## How it works

The game's stash-bag capacity bar is computed from item volume categories. The plugin hooks the VM's native dispatch and makes the bulk item-tag lookup used for stash bags report category 0, which has the smallest volume bucket, so the capacity bar barely moves while item values remain calculated normally.

The hook is restored cleanly when the plugin is unloaded.

## Build

Requirements: Visual Studio Build Tools with the Desktop development with C++ workload.

```bat
build.bat
```

The output is `bin\IncreasedStashBagSize.asi`.

## Screenshots

![Cover](cover.png)

Live test with 94 marked bills and 8 jewelry items in one stash bag: `screenshots/live_proof.jpg`.

## License

MIT. See [LICENSE](LICENSE).

## Compatibility note (v1.1)

Uses ViceHook `hookInstall` directly on the stash-bag loot tag-lookup handler, so it can coexist with VIUltimate and other plugins that patch the VM dispatch site. Writes `IncreasedStashBagSize.log` next to the plugin with install status. Requires ViceHook 0.28.1 or newer.
