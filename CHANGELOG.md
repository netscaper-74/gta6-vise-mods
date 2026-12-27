# Changelog

## 1.2.1-clancy.5

The original developer of these mods is [LoronsoDev](https://github.com/LoronsoDev/gta6-vise-mods):
thank you for making and sharing them! This is only a version of their 1.2.1 for the Clancy launcher
and for ViceHook (Victory Bogdy). RadioVolume's idea and game offsets come from SpurgtFuglen's
[Radio Volume Control](https://github.com/SpurgtFuglen/Radio-Volume-Control) (MIT): thank you too!

### Fixed, both mods
- **In Victory Bogdy the radio volume did not change and the indicators did not come on.** 1.2.1-clancy.4
  started there, but looked for the game in the wrong place: a runner gives the game's own small DLLs
  names like the game's (`larp-image-...`), and in Victory Bogdy only one of those is there. The mods now
  take such a file for the game only if it is large enough to be it, and otherwise ask ViceHook.
- Reading a wrong address can no longer stop a mod, whichever compiler it was built with.

Versions: RadioVolume 1.0.1-clancy.5, AutoIndicators 1.0.2-clancy.3. Settings you already saved are kept.
On Clancy nothing changes.

Status: the fault was seen in the game with Victory Bogdy V3.2 DELUXE, and the new tests repeat it. The
fixed mods were started with ViceHook 0.16.0 outside the game, but not yet driven with. On Clancy 2.1.0
the versions before were used in the game, with a DualSense connected by cable.

RealisticDamage and ImmersiveLights are not packed here: get them from
[LoronsoDev's releases](https://github.com/LoronsoDev/gta6-vise-mods/releases).

## 1.2.1-clancy.4

The original developer of these mods is [LoronsoDev](https://github.com/LoronsoDev/gta6-vise-mods):
thank you for making and sharing them! This is only a version of their 1.2.1 for the Clancy launcher
and, from now on, for ViceHook (Victory Bogdy). RadioVolume's idea and game offsets come from
SpurgtFuglen's [Radio Volume Control](https://github.com/SpurgtFuglen/Radio-Volume-Control) (MIT):
thank you too!

### Both mods
- They now start with ViceHook too, the mod loader of Victory Bogdy. ViceHook gives the game's version
  another name ("Xbox Series 1.0.2.1"), so both mods refused to start there, and with an engine that
  runs the game as its own program they could not find it. Nothing changes with VISE.
- With ViceHook, put the two `.asi` files in the `mods` folder, next to `ViceHook.dll`. Settings are in
  the .ini files there: VISE Menu's pages and the game-look slider need VISE.

### RadioVolume 1.0.1-clancy.4
- An on / off switch: `Enabled` in `RadioVolume.ini`, or VISE Menu: Extensions & Custom Menus > Radio
  Volume. On by default, and settings you already saved are kept.

### AutoIndicators 1.0.2-clancy.2
- ViceHook support only.

Status: with ViceHook 0.16.0 (Victory Bogdy V3.2 DELUXE) both mods were only started outside the game,
not yet driven with. The left stick was only checked with automatic tests. The two mods were used in the
game on Clancy 2.1.0, with a DualSense connected by cable.

RealisticDamage and ImmersiveLights are not packed here: get them from
[LoronsoDev's releases](https://github.com/LoronsoDev/gta6-vise-mods/releases).

## 1.2.1-clancy.3

The original developer of these mods is [LoronsoDev](https://github.com/LoronsoDev/gta6-vise-mods):
thank you for making and sharing them! This is only a version of their 1.2.1 for the Clancy launcher.
RadioVolume's idea and game offsets come from SpurgtFuglen's
[Radio Volume Control](https://github.com/SpurgtFuglen/Radio-Volume-Control) (MIT): thank you too!

### RadioVolume 1.0.1-clancy.3
- The volume can now also be put on the left stick, for people whose other mods already use Triangle /
  Circle in the radio wheel (a Spotify mod that skips songs with Circle, for example). In
  `plugins\RadioVolume\RadioVolume.ini` write `PadUp=LStickUp` and `PadDown=LStickDown`, or pick them
  in VISE Menu: Extensions & Custom Menus > Radio Volume. Then hold D-Pad Left and push the stick up
  or down. Pushing it sideways, as when steering, does nothing.
- Triangle / Circle stay the default, and settings you already saved are kept.

AutoIndicators is unchanged (1.0.2-clancy.1).

Status: the left stick was only checked with automatic tests, not yet in the game. The version before
(1.2.1-clancy.2) was used in the game on Clancy 2.1.0, with a DualSense connected by cable.

RealisticDamage and ImmersiveLights are not packed here: get them from
[LoronsoDev's releases](https://github.com/LoronsoDev/gta6-vise-mods/releases).

## 1.2.1-clancy.2

The original developer of these mods is [LoronsoDev](https://github.com/LoronsoDev/gta6-vise-mods):
thank you for making and sharing them! This is only a version of their 1.2.1 for the Clancy launcher.
RadioVolume's idea and game offsets come from SpurgtFuglen's
[Radio Volume Control](https://github.com/SpurgtFuglen/Radio-Volume-Control) (MIT): thank you too!

### RadioVolume 1.0.1-clancy.2
- The volume can now be changed with a DualSense (or DualSense Edge) on Clancy: hold D-Pad Left, then
  press Triangle / Circle. RadioVolume read controllers only through `SDL3.dll`, which Clancy does not
  ship, so no controller worked there. It now reads the DualSense directly when `SDL3.dll` is not
  there, only while the radio wheel is open, and never changes anything on the controller.
- Other controllers are still not read on Clancy: use the keyboard (hold Q, then Up / Down).

AutoIndicators is unchanged (1.0.2-clancy.1).

Status: used in the game on Clancy 2.1.0, with a DualSense connected by cable. Reading it by
Bluetooth was only checked with automatic tests.

RealisticDamage and ImmersiveLights are not packed here: get them from
[LoronsoDev's releases](https://github.com/LoronsoDev/gta6-vise-mods/releases).

## 1.2.1-clancy.1

The original developer of these mods is [LoronsoDev](https://github.com/LoronsoDev/gta6-vise-mods):
thank you for making and sharing them! This is only a version of their 1.2.1 for the Clancy launcher.
RadioVolume's idea and game offsets come from SpurgtFuglen's
[Radio Volume Control](https://github.com/SpurgtFuglen/Radio-Volume-Control) (MIT): thank you too!
Not yet tried in the game: only the build and the unit tests were run.

### AutoIndicators 1.0.2-clancy.1, RadioVolume 1.0.1-clancy.1
- Both now find the game on Clancy too, which names the game's code `clancy-image-<hash>.dll`
  where the other launchers name it `larp-image-<hash>.dll`. Nothing else is changed, and they
  should still work the same way on the other launchers.

RealisticDamage and ImmersiveLights are not packed here: get them from
[LoronsoDev's releases](https://github.com/LoronsoDev/gta6-vise-mods/releases).

## 1.2.1

### AutoIndicators 1.0.2, RealisticDamage 1.0.2, ImmersiveLights 1.0.1
- Fix: no longer refuses to start when a VISE setup names one of the game functions it uses differently
  ("… is not 0x… on this build; not starting" in vise.log). The mods call those functions by
  their id, so the name check is now only a note in the log; the game version check stays.

RadioVolume is unchanged.

## 1.2.0

### ImmersiveLights 1.0.0 — new
- Brake lights held while your car stands still with the engine running, as a driver holds the
  brake at a red light.
- `Ctrl+Shift+L` toggles it; settings in `plugins\ImmersiveLights\ImmersiveLights.ini` and in
  VISE Menu.

### RealisticDamage 1.0.1
- Gentler default deformation: your car 2× (was 2.25×), other cars 3× (was 3.5×). Settings you
  already saved are kept.

The other mods are unchanged.

## 1.1.0

### RealisticDamage 1.0.0 — new
- Softer bodywork: your car crumples about 2.25× and every other car around you about 3.5× as
  much as in the base game (separate settings, 0.5–20×). Each model keeps its own stiffness.
- Bumpers, doors and bonnets can come off; wheels can bend and break off.
- Damaged engines keep failing: under the game's damage warning (70 %) an engine wears down while
  it runs (slower idling, faster at speed; 7 minutes by default), hangs on for a 15 s last gasp,
  then dies the game's way — stopped, no fire, no restart until the car is repaired.
- Mission cars are left alone unless you turn that on.
- `Ctrl+Shift+D` toggles it; settings in `plugins\RealisticDamage\RealisticDamage.ini` and in
  VISE Menu.

AutoIndicators and RadioVolume are unchanged (1.0.1).

## 1.0.1

### AutoIndicators 1.0.1 / RadioVolume 1.0.1
- Fix: with VISE's hot reload the settings were written into the hidden
  `plugins\.vise-hot` folder, so editing `plugins\<mod>\<mod>.ini` had no effect. Settings now
  always live in `plugins\AutoIndicators\AutoIndicators.ini` and
  `plugins\RadioVolume\RadioVolume.ini`; settings saved by 1.0.0 are moved there on first start.

## 1.0.0 — first release

### AutoIndicators 1.0.0
- Turn signals that follow the GPS route.
- Uses the game's own route data: only junctions the game marks on the route can signal,
  so plain curves never do.
- Separate thresholds for street junctions (25°), motorway / ramp forks — "keep left / right"
  (8°) and motorway exits and merges (3°).
- Signals 3.45 s ahead of the maneuver, between 29 and 138 m; off again once you are straight
  on the route. Holds the signal while stopped at traffic lights.
- `Ctrl+Shift+I` toggles it.
- Settings in `plugins\AutoIndicators\AutoIndicators.ini` and in VISE Menu.

### RadioVolume 1.0.0
- Hold the radio-wheel button (D-Pad Left / Q) and press Y / B (↑ / ↓) to change the radio
  volume, one level (10 %) per press.
- Volume slider under the game's radio panel, in the game's style, fading with the wheel; the
  label follows the game's language.
- Volume up / down buttons and keys in `plugins\RadioVolume\RadioVolume.ini` and in VISE Menu.
