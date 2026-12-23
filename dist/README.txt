Increased Stash Bag Size
=======================

Generously increases the capacity of stash bags in GTA VI story mode.

Loot keeps going into the same stash bag for far longer before the capacity bar fills, so you can carry much more marked bills, jewelry and narcotics in one bag. Loot values and drops are unchanged.

Features
--------
- Dramatically larger stash bag capacity
- Works for Jason and Lucia
- Standalone ViceHook plugin, no menu
- Always on, no configuration files or hotkeys
- No other dependencies

Requirements
------------
- GTA VI Xbox build 1.0.2.1 (PE timestamp 1794606036)
- ViceHook (VODKA / VIctory / larp family)

Installation
------------
1. Install ViceHook if you do not already have it.
2. Copy IncreasedStashBagSize.asi into your mods folder, next to ViceHook.dll.
3. Start the game. The mod is active automatically.

Uninstall
---------
Delete IncreasedStashBagSize.asi from the mods folder.

Notes
-----
The mod changes how the game classifies loot when it calculates stash-bag capacity. Item values and selling are not modified.

## Compatibility note (v1.1)

This version hooks the loot tag-lookup handler directly with ViceHook hookInstall instead of patching the shared VM native-dispatch site/code cave. It can run alongside VIUltimate and other ViceHook plugins. The plugin writes `IncreasedStashBagSize.log` in the mods folder with the hook status. Requires ViceHook 0.28.1 or newer (for hookInstall).
