# AndyJ patches

This release carries AndyJ's bug fixes for Frontier: First Encounters as **opt-in
switches**. Every switch is **off by default**, so an unchanged `jjffe.cfg` plays the
original game exactly as the rest of this port does.

> **WARNING: NOT PLAY-TESTED.** The AndyJ patches are unit-tested in the development
> tree only. None of them has been checked in a running game yet. All patches are OFF by
> default, so an unchanged `jjffe.cfg` plays the original game. If you turn a patch on and
> something goes wrong, turn it off again and please report what you saw.

## Credit

The fixes are the work of **Andy J ("AndyJ")**, author of **FFED3DAJ**, his long-running
build of FFED3D (itself based on JJFFE 2.8a7). This port re-implements the game-logic
fixes of **FFED3DAJ v1.17 beta 4 (2021-09-27)**. They were reconstructed from AndyJ's
published binary and his changelog (`FFED3DAJ_versions.txt`, shipped with FFED3DAJ). The
changelog versions quoted below refer to that file.

This port is not affiliated with or endorsed by AndyJ. Any mistakes in the
re-implementation are ours, not his.

Only fixes to the game's own logic are included. FFED3DAJ's Direct3D renderer, model
loading, the Anisotropic/HellMod gameplay mod and its other extras are not part of this
port.

## Turning patches on and off

The patches are controlled by the `[PATCHES]` section of `jjffe.cfg`:

```ini
[PATCHES]
CheatEnabled=1
CargoScoopFix=0
```

- In the example, `CheatEnabled` is on and `CargoScoopFix` is off.
- `Key=1` turns a patch on, `Key=0` turns it off. All 51 keys ship as `0`.
- A key that is missing counts as `0`.
- Keys that take a value (see below) are switched on by any valid value other than `0`.
- An invalid value is ignored with a warning on stderr, and that patch stays off.
- `jjffe.cfg` uses Windows (CRLF) line endings. Keep them when you edit the file.
- Comment lines start with `#` or `;`. A comment line must not contain `=` or `[`,
  because the original JJFFE config parser would read it as a key or a section.

At startup the game prints which file it used and what it enabled, for example:

```
Patch config path: jjffe.cfg
Loading AndyJ's bug-fix patches from [PATCHES] section...
  [PATCHES] EarthPlanetType = 131
  [PATCHES] CheatEnabled = enabled
Loaded 2 enabled patch(es) from [PATCHES] section
```

### Where the game looks for jjffe.cfg

The first readable file wins:

1. `jjffe.cfg` in the current working directory.
2. `jjffe.cfg` in the game root, which is the parent of the `data_blob/` directory that
   the game data was loaded from.
3. Beside the executable as given on the command line: `<dir>/jjffe.cfg`, then
   `<dir>/../jjffe.cfg`.
4. On Linux, the same two places beside the real executable (`/proc/self/exe`).
5. If none is found, the game warns that it could not open `jjffe.cfg`, and every patch
   stays off.

The simplest setup is to keep `jjffe.cfg` next to `ffelnxsdl` in your game directory and
start the game from there.

## Keys that take a value

16 of the 51 keys take a number instead of a plain on/off. The number goes on the
**same key**. There are no separate value keys. `0` means off (the original value is
used), and any other valid value switches the patch on with that value.

### EarthPlanetType

Chooses the planet model used for Earth. Valid values are **125 to 134**. The original
game uses **129**, and AndyJ ships **131** (AndyJ added the option because Earth looked
like a dying planet in 3250). Any other non-zero value is ignored with a warning. Only the
model changes; Earth stays the same kind of body.

### City landing positions (14 keys)

`LondonPosition1`, `LondonPosition2`, `ParisPosition1`, `ParisPosition2`,
`TokyoPosition1`, `TokyoPosition2`, `NewYorkPosition1`, `NewYorkPosition2`,
`NewMoscowPosition1`, `NewMoscowPosition2`, `NewSanFranciscoPosition1`,
`NewSanFranciscoPosition2`, `SydneyPosition1`, `SydneyPosition2`

These move the seven starports on Earth. Each city has two coordinates, in **hundredths
of a degree**. Only the low 16 bits of the value matter, as in the original code.

- `0` keeps the original position. To place a city at a real 0, use `36000`.
- `1` is ignored with a warning, because older config files used `1` to mean "on". Use
  `36001` for a real 1.
- Negative values are allowed and used as given.

The original positions, which are also the values AndyJ ships, are:

| City | Position1 | Position2 |
|---|---|---|
| London | 2868 | -13168 |
| Paris | 1985 | -14415 |
| Tokyo | 2390 | -31505 |
| New York | 645 | -41383 |
| New Moscow | 4044 | -18632 |
| New San Francisco | -4116 | -40668 |
| Sydney | -2506 | -27483 |

### UnexploredSystemInfo

Controls whether the 2D system information screens (system data, trade, government) are
available for systems you have not explored:

| Value | Effect |
|---|---|
| `0` | Original game: never shown for an unexplored system. |
| `1` | Shown for the system you are currently in (AndyJ's default). |
| `2` | Shown for any system, including access to the remote system's 3D view. |

Values above 2 behave like 2. When the information is not allowed, the screen also gets
AndyJ's crash guard (see `UnexploredSystemInfoCrashFix`).

## All 51 keys

"Default" is the value in the shipped `jjffe.cfg`. "AndyJ" is the value AndyJ ships in
his own config, given for reference. "Changelog" is the FFED3DAJ version whose changelog
describes the fix.

### FFED3DAJ config keys (43)

| Key | What it changes in the game | Default | Values | AndyJ | Changelog | Notes |
|---|---|---|---|---|---|---|
| `ProcessPriority` | Nothing (Windows process priority) | 0 | 0/1 | 2 | first release notes (2013-03-27) | Not applicable, see below |
| `FixTargetLostMessageTiming` | When you destroy your navigation or combat target, "Target Lost" appears straight away, before the Elite Federation of Pilots messages | 0 | 0/1 | 1 | v1.17 beta 4 | |
| `FixMilitaryBaseCreation` | The base you must bomb or photograph on a military mission always belongs to the enemy of the navy that gave you the mission (the original picks the side from the mission's roster slot, so you could attack your own navy's base) | 0 | 0/1 | 0 | v1.17 beta 2 | AndyJ's base-renaming part belongs to the Anisotropic mod and is not ported |
| `FixEscapePodThrusters` | An ejected escape capsule or StowMaster uses its own thruster values instead of the previous ship's | 0 | 0/1 | 1 | v1.11 | |
| `CargoScoopFix` | The tractor beam scoops a cargo canister or flight recorder that is visible in the front view at close range (about 0.04 km), without the usual distance and cone checks | 0 | 0/1 | 1 | v1.15 beta 5 | Cargo only, not fuel scooping |
| `EnhancedMissileLaunch` | A newly launched missile briefly turns towards its target instead of flying backwards at it, and does not detonate on its target while it is arming | 0 | 0/1 | 1 | v1.15 beta 1 | AndyJ's changelog says "the ship that launched them"; his code tests the missile's target, and the port follows the code |
| `DisableAICombatVelocityFudge` | AI ships never get the "combat velocity fudge" | 0 | 0/1 | 0 | v1.14 beta 1 | AndyJ only honours this key when his Anisotropic master switch is on; here the key acts directly |
| `DisableEnginesOffCombatVelocityFudge` | The player's ship in battle with engines off gets no counter-thrust from the combat velocity fudge (experimental in AndyJ's build) | 0 | 0/1 | 0 | v1.14 beta 1 | Same Anisotropic master-switch remark as above |
| `BetaLyraeFix` | AndyJ's fix for the crash when jumping to Beta Lyrae and other systems with a huge star mass: such systems are generated with a real star and planets (about 26 bodies in the tested case) | 0 | 0/1 | 1 | first release notes (2013-03-27) | The original game crashes there. This port does not reproduce the crash; with the key off it generates a broken one-body system instead |
| `NoTurretMovementWhilePaused` | The gun turret views stop rotating while game time is stopped | 0 | 0/1 | 1 | first release notes (2013-03-27) | |
| `RememberMilitaryBoardIdx` | The military missions list returns to where you were after closing or accepting a mission, instead of jumping back to the top | 0 | 0/1 | 1 | v1.11 | A new day still resets the list position |
| `FixAutoPilotLanding` | The autopilot no longer turns the ship onto the landing pad at the last moment (which could end in a crash) | 0 | 0/1 | 1 | v1.11 | |
| `BlockLaserFireFromCabin` | You cannot fire lasers by accident while a cabin screen such as the sector map or planetary view is up | 0 | 0/1 | 1 | v1.10 | |
| `FixDockingRequests` | Docking bays and landing pads held by objects that are not ships (star dust and similar) are freed, so docking is not refused for no reason | 0 | 0/1 | 1 | v1.11 | |
| `ExtendInterceptionDistance` | Ships intercepting you at high time acceleration appear about 8 km away instead of 1 to 1.5 km | 0 | 0/1 | 0 | v1.14 beta 1 | |
| `ForceGreenThargoidLasers` | All Thargoid laser beams are drawn green | 0 | 0/1 | 1 | v1.16 beta 2 | Looks only; laser type and strength are unchanged |
| `PauseAfterLoad` | After a saved game loads, game time is stopped, so play resumes paused | 0 | 0/1 | (absent) | (none) | Present in AndyJ's binary but not in his config or changelog |
| `NoFlightInputsWhilePaused` | While game time is stopped in the flight view, the speed keys and steering are ignored, so they no longer pile up and take effect when play resumes (turret views excepted) | 0 | 0/1 | 1 | v1.13 beta 4 | AndyJ's mouse half of this fix is not ported |
| `SystemInfoDisplayFix` | The sector view no longer draws over the system data, trade and government screens: their buttons open the screens even when no star is highlighted | 0 | 0/1 | 1 | v1.11 | |
| `HideTradeInfoWithoutStations` | The trade screen leaves out the import/export lists for a system with no starports or orbital stations | 0 | 0/1 | 0 | v1.15 beta 1 | |
| `UnexploredSystemInfo` | Information screens for unexplored systems | 0 | 0/1/2 | 1 | v1.15 beta 1 | Value key, see above |
| `FixPlanet119_RemoveAtmosphere` | Planet type 119 ("small barren sphere of rock", for example Ceres, Europa, Pluto) loses its atmosphere: no hull heating, drag or cargo effects | 0 | 0/1 | 1 | v1.15 beta 6 | The game data is not modified; the port overrides the value when it is read |
| `FixPlanet121_AddAtmosphere` | Planet type 121 ("rocky planet with thin atmosphere", for example Triton) gains an atmosphere | 0 | 0/1 | 1 | v1.15 beta 6 | As above |
| `FixPlanet124_AddAtmosphere` | Planet type 124 ("methane weather system and corrosive atmosphere", for example Titan) gains an atmosphere | 0 | 0/1 | 1 | v1.15 beta 6 | As above |
| `EarthPlanetType` | Earth's planet model | 0 | 0, 125-134 | 131 | first release notes (2013-03-27) | Value key, see above |
| `LondonPosition1` | London position, coordinate 1 | 0 | see above | 2868 | (none) | Value key |
| `LondonPosition2` | London position, coordinate 2 | 0 | see above | -13168 | (none) | Value key |
| `ParisPosition1` | Paris position, coordinate 1 | 0 | see above | 1985 | (none) | Value key |
| `ParisPosition2` | Paris position, coordinate 2 | 0 | see above | -14415 | (none) | Value key |
| `TokyoPosition1` | Tokyo position, coordinate 1 | 0 | see above | 2390 | (none) | Value key |
| `TokyoPosition2` | Tokyo position, coordinate 2 | 0 | see above | -31505 | (none) | Value key |
| `NewYorkPosition1` | New York position, coordinate 1 | 0 | see above | 645 | (none) | Value key |
| `NewYorkPosition2` | New York position, coordinate 2 | 0 | see above | -41383 | (none) | Value key |
| `NewMoscowPosition1` | New Moscow position, coordinate 1 | 0 | see above | 4044 | (none) | Value key |
| `NewMoscowPosition2` | New Moscow position, coordinate 2 | 0 | see above | -18632 | (none) | Value key |
| `NewSanFranciscoPosition1` | New San Francisco position, coordinate 1 | 0 | see above | -4116 | (none) | Value key |
| `NewSanFranciscoPosition2` | New San Francisco position, coordinate 2 | 0 | see above | -40668 | (none) | Value key |
| `SydneyPosition1` | Sydney position, coordinate 1 | 0 | see above | -2506 | (none) | Value key |
| `SydneyPosition2` | Sydney position, coordinate 2 | 0 | see above | -27483 | (none) | Value key |
| `ForcePlanetRotation` | Tidally locked bodies rotate: habitable planets and large gas giants always, rocky planets and asteroid-like bodies when they orbit a star directly (for example Mercury and Venus) | 0 | 0/1 | 0 | v1.08 | |
| `NoClickRepeatDuringVideo` | A mouse click made while a video plays no longer repeats its button action while the button is held | 0 | 0/1 | 1 | v1.06 | Only visible with the original video files, see below |
| `PauseDuringVideo` | Nothing: this port always stops game time while a video plays | 0 | 0/1 | 1 | JJFFE 2.8a7 fix (2013-03-27 notes) | Not applicable, see below |
| `CheatEnabled` | Holding **right Ctrl + right Alt** and pressing **C** adds $1,000,000 to your cash; holding C keeps adding at the key-repeat rate | 0 | 0/1 | 0 | (none) | Left Ctrl and left Alt do not work. The cash wraps around if it overflows; there is no limit |

### Fixes AndyJ applies unconditionally (8)

FFED3DAJ applies these fixes without any switch. This port offers them as switches,
also off by default, so the default game stays identical to the original.

| Key | What it changes in the game | Default | Values | Changelog | Notes |
|---|---|---|---|---|---|
| `PoliceType0xF4` | Ships of object type 0xF4 count as police in the four places the game checks for police (replies to the player's questions, nearby-police checks, missile evasion) | 0 | 0/1 | v1.17 beta 2 | AndyJ added this for the Anisotropic/HellMod police type; the original game's police use type 0x0E, so little or no visible change is expected |
| `RockworthMessageFix` | Accepting the Rockworth Legal Academy offer gives the correct reply: payment is made on return, not on arrival | 0 | 0/1 | v1.17 beta 2 | Applied to the in-memory mission scripts when they are first loaded; change it before starting the game |
| `HitchhikerMessageFix` | Completing a hitch-hiker mission shows a proper hitch-hiker thanks message instead of the dolphin-transport one | 0 | 0/1 | v1.17 beta 2 | English text only. Same "set before starting" note as above |
| `BerthingChargeMessageFix` | With insufficient funds at the start of a day, the "Pay berthing charge by midnight" warning is shown instead of the landing-charge one | 0 | 0/1 | v1.08 | |
| `PhotographBBSFix` | The reply to "How do I film the ...?" on a military photograph mission is shown as a plain message instead of a garbled quote | 0 | 0/1 | v1.17 beta 2 | |
| `PhotoMissionGradingFix` | Photo distances on classified military missions are recorded correctly, "OK" photos are possible beyond 10 km, and the right medals are awarded | 0 | 0/1 | v1.17 beta 1 | |
| `ChaffBribeArrayFix` | Nothing in this port | 0 | 0/1 | v1.17 beta 2 | Not applicable, see below |
| `UnexploredSystemInfoCrashFix` | Clicking in the upper part of an unexplored system's information screen no longer crashes the game | 0 | 0/1 | v1.13 beta 4 | Also active as part of `UnexploredSystemInfo` when that key does not allow the screen |

## Keys that do nothing here (3)

These keys are accepted, so a config file copied from FFED3DAJ still loads, but they have
no effect:

- **`ProcessPriority`**: sets the Windows process priority in FFED3DAJ. It contains no
  game code.
- **`PauseDuringVideo`**: stops game time while a video plays. The original JJFFE game,
  and therefore this port, already always does this.
- **`ChaffBribeArrayFix`**: fixes an array that is too short in AndyJ's Anisotropic build
  (confiscated cargo, which let chaff leak into bribes). That array exists only in the
  Anisotropic mod. The original game and this port have no equivalent.

## Things to know

- **Videos:** `NoClickRepeatDuringVideo` (and `PauseDuringVideo`) only matter when a
  video can actually play. The video files are not part of this release. Videos are
  looked up as `data/<name>.avi` in the current directory, then under `$FFE_DIR/data/`.
  You need the original video files from a full installation for these to have any
  visible effect.
- **Mission-script fixes** (`RockworthMessageFix`, `HitchhikerMessageFix`) are applied
  once, when the mission scripts are first loaded. The config is read at startup, so just
  edit `jjffe.cfg` before starting the game.
- **Combat velocity fudge keys** behave slightly differently from FFED3DAJ: there they are
  only active when AndyJ's Anisotropic master switch is on, here they act directly.

## General fixes (always on)

These are not AndyJ patches. They are corrections to the C++ port itself that make it
match the original DOS game more closely. They are always active and cannot be switched
off:

- **FUNC_000298** (military mission setup): a data table is indexed per element, as in
  the original.
- **FUNC_000714** (collisions and scooping): the collision target is sign-extended, as in
  the original.
- **FUNC_000355** (bulletin board list scrolling): an empty-list check that does not exist
  in the original is removed.
- **FUNC_001121** (64-bit arithmetic helper): only the low 32 bits are kept before the shift,
  as in the original.
- **FUNC_000843** (trade screen): the trade list is read from a local copy instead of a
  pointer that was cut short on 64-bit builds.
- **FUNC_001101** (combat target): the combat-target byte is sign-extended, as in the
  original.
- **FUNC_000120** (in-game videos): video file names get their `data/` directory back,
  so the original video files can be found (with a `$FFE_DIR` fallback).

## Testing status

- The implemented patches are covered by unit tests in the development tree. Those tests
  are not part of this release.
- **None of the patches has been verified in a running game.**
- Every patch defaults to off. With the shipped `jjffe.cfg` the game behaves as the
  original.

Suggested manual checks, if you want to help:

- `EarthPlanetType=131`: Earth should look different (AndyJ's choice of model).
- `ForcePlanetRotation=1`: Mercury and Venus should rotate.
- `CheatEnabled=1`: right Ctrl + right Alt + C should add $1,000,000.
- `FixPlanet119_RemoveAtmosphere=1`: no hull heating when flying low over Ceres or
  Europa. `FixPlanet124_AddAtmosphere=1`: hull heating over Titan.
- `BetaLyraeFix=1`: jumping to Beta Lyrae (or another huge-mass system) should give a
  normal system with a star and planets instead of a crash or a single broken body.
- The video-related keys need the original video files (see above) before they can be
  checked.
