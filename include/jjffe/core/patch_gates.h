#ifndef JJFFE_CORE_PATCH_GATES_H
#define JJFFE_CORE_PATCH_GATES_H

#include <cstddef>
#include <cstdint>

namespace jjffe {

/**
 * AndyJ's FFED3DAJ bug-fix patch gates.
 * 
 * These flags control conditional bug fixes ported from AndyJ's FFED3DAJ v1.17b4.
 * Each flag corresponds to a [PATCHES] section key in jjffe.cfg.
 * 
 * Total: 51 flags (43 config-gated in FFED3DAJ + 8 AndyJ applied unconditionally;
 * all default OFF here). Config cases 1-0x1f pair each key with the next cfg byte.
 * See docs/ANDYJ_PATCHES.md for the per-key reference.
 */
struct PatchGates {
    // =========================================================================
    // Core infrastructure flags
    // =========================================================================
    
    /// ProcessPriority - N/A in JJFFE: Windows process priority via setter 0x474f50; no game code (case 0xff). Flag kept for cfg compatibility, no behaviour.
    bool ProcessPriority = false;
    
    // =========================================================================
    // Bug fixes to original FFE game logic (config-gated)
    // =========================================================================
    
    /// FixTargetLostMessageTiming - immediate target lost message + clear.
    /// FUNC_000942 calls the EXISTING FUNC_001101 (AJ's FUN_0043c1fd is that function,
    /// instruction-for-instruction) with the destroyed object's byte +0x86 when the killer
    /// is the player (param_2 == DATA_008857), before the 0xfb/bounty check.
    bool FixTargetLostMessageTiming = false;
    
    /// FixMilitaryBaseCreation - mission-target base side from contract type parity, not roster slot (AJ v1.17 beta 2 changelog, ffed3daj 0x415166; only the base-side part: AJ's base-renaming part belongs to the Anisotropic mod).
    bool FixMilitaryBaseCreation = false;
    
    /// FixEscapePodThrusters - on eject (FUNC_001098, AJ 0x43b71b) call FUNC_000999 instead of FUNC_000250, reloading the thruster caches DATA_008935..8940 from the escape capsule/StowMaster; also re-runs FUNC_000992 (zeroes the StowMaster's 2 t hydrogen and used mass) and the FUNC_000999 timer/date/capacity reset, as AJ's bytes do. AJ v1.11 changelog (an earlier description attributed to RememberMilitaryBoardIdx).
    bool FixEscapePodThrusters = false;
    
    /// CargoScoopFix - tractor scoop of a canister/flight recorder (model 0x99/0x6a) that is on screen in the forward 3D view at LOD 0 skips the distance/cone checks (AJ v1.15 beta 5 changelog, ffed3daj 0x4241aa -> FUN_004e37e0; the "velocity bounds" compared are screen x/y). Cargo only, not fuel.
    bool CargoScoopFix = false;
    
    /// EnhancedMissileLaunch - missile ignores its target (+0xfe) for detonation while age <= 5 (FUNC_000721, AJ 0x42462e), and steers with FUNC_000587 instead of FUNC_000586 on ticks 1-4 (FUNC_000758, AJ 0x4260ec); AJ v1.15 beta 1 changelog.
    bool EnhancedMissileLaunch = false;
    
    /// DisableAICombatVelocityFudge - gate velocity fudge call.
    /// Gates only the FUNC_000725 -> FUNC_000726 call (AJ 0x424889, DAT_03fe40f6). AJ's
    /// Anisotropic-mod master 0x3fe4104 (anisotropicDisableCombatVelocityFudge) sub-branches
    /// are not ported; AJ copies 40f6 from cfg only when 4104 != 0, our loader maps the cfg
    /// key straight to this flag. The FUNC_000750/FUNC_000770 "; FIX: Combat vel fudge
    /// issues" sites (ffe.asm L49743, L50639) call FUNC_SetupCombatVelocity, not this
    /// helper, and AJ gates those with a different key: 0x425aaa `cmpb $0,0x3fe4101`
    /// (AnisotropicBattleMode) before 0x425ab3 `call 0x4258de`. Out of [PATCHES] scope
    /// either way. The other FUNC_000726 callers are in
    /// FUNC_001021 (ffe.asm L75603/75614). This flag still has exactly one reader.
    bool DisableAICombatVelocityFudge = false;
    
    /// DisableEnginesOffCombatVelocityFudge - zero counter-thrust block.
    /// FUNC_001043 leaves x/y counter-thrust at 0; key-override clamps still apply.
    bool DisableEnginesOffCombatVelocityFudge = false;
    
    /// BetaLyraeFix - AJ case 1 (cfg 0x7a2763; pre-release (2013-03-27) changelog "crash when jumping to Beta Lyrae"): the applier stores 0 instead of 0xffffffff at
    /// DATA_007121+0x58 (ffed3daj 0x780455, blob 0x16efbb), the last entry of FUNC_000881's star-type mass table
    /// (ffe.asm L65083-65093). No gate reader exists in AJ; it is an applier-time data patch.
    /// PORTED as a read override in FUNC_000881_Body's mass scan
    /// (src/game/sysgen_proc.cpp): with the flag on, the scan breaks at k == 22 instead of
    /// running to k == 23. DATA_007121 has 24 rows while the six tables indexed by the same
    /// k have 23, so mass == 0xffffffff reads one dword past each of them; the ASM then
    /// executes ffe.asm L65309 `call near [ebp-0x8]` on DATA_007126[0] == 0x1234, which is
    /// the reported crash. That call is NOT reproduced (kBracketFn is a fixed 23-entry array
    /// of enumerators, so the bound is kept as a documented deviation). Blob never written.
    /// Check: at mass 0xffffffff the flag takes the star from k=23 spill
    /// (light 0, type 0, temp 0, model 1, 1 body) to k=22 (light 0x23aadc, type 0x1e,
    /// temp 0x33d9, model 0x93, 26 bodies); an ordinary 0x1036640 mass is unchanged.
    bool BetaLyraeFix = false;
    
    /// NoTurretMovementWhilePaused - FUNC_001038 turret views 2/3: skip the DATA_008927/DATA_008928 turret-angle
    /// accumulator+clamp while DATA_007706 == 0 (time stopped). AJ case 2, cfg 0x7a398a, gate 0x7a5cb4, ffed3daj
    /// 0x438d71; pre-release (2013-03-27) changelog (an earlier analysis called it BetaLyraeFix).
    bool NoTurretMovementWhilePaused = false;
    
    /// RememberMilitaryBoardIdx - FUNC_000493 (AJ 0x41b442, gate 0x7a5cfe, case 6): reopen the military board list at the index last stored by FUNC_000355 (AJ dword 0x899f6d -> s_aj899f6d), clamped as AJ's bytes: > count -> count, < 0 -> 1, else as-is. AJ v1.11 changelog.
    bool RememberMilitaryBoardIdx = false;
    
    /// FixAutoPilotLanding - FUNC_001007 (AJ 0x4372f6, gate 0x7a5d00, case 8): skip the FUNC_000589 docking attitude
    /// alignment (ffe.asm L74775-74785) when DATA_008867 (range, signed) < 200000. AJ v1.11 changelog.
    bool FixAutoPilotLanding = false;
    
    /// BlockLaserFireFromCabin - FUNC_000931 (AJ 0x4337a4, gate 0x7a5cfc, case 4): the player's laser shot is skipped
    /// (jump to the JUMP_003909 epilogue) while DATA_008631 == 0 (flight view down: cabin screen or dead). AJ v1.10 changelog.
    bool BlockLaserFireFromCabin = false;
    
    /// FixDockingRequests - FUNC_000650 (AJ 0x422555 -> AJ-new 0x4e35e0, gate 0x7a5cff, case 7): before the bay scan, zero
    /// bay bytes +0xd0..+0xd0+(uint8)+0xce (not 0/0xff) whose occupant's model word is outside 0x0e..0x47 or whose name is empty. AJ v1.11 changelog.
    bool FixDockingRequests = false;
    
    /// ExtendInterceptionDistance - ×8 intercept vectors.
    /// FUNC_000749: obj+0x102/+0x104/+0x106 <<= 3 with 16-bit wrap, before obj+0xff = 4.
    bool ExtendInterceptionDistance = false;
    
    /// ForceGreenThargoidLasers - force laser color for Thargoids.
    /// FUNC_001776: colour 0xd5 for models 0x11/0x3f/0x45/0x31..0x34 when type (+0x87) != 3.
    bool ForceGreenThargoidLasers = false;
    
    /// PauseAfterLoad - FUNC_000919 (AJ 0x432878, gate 0x7945ce, case 0x2c): after a saved game loads, call
    /// FUNC_000220_SysMenuStopTime (time stopped; idempotent, not a toggle) between FUNC_000144(3, 1, 0), whose
    /// module switch resumes time, and the _LongJmp to the game loop. Not in AJ's shipped ffed3daj.cfg nor its
    /// changelog; AJ's cfg byte 0x8c948f is .bss, so it is off when absent.
    bool PauseAfterLoad = false;
    
    /// NoFlightInputsWhilePaused - FUNC_001037 (AJ 0x4389fa calls predicate 0x515130; gate 0x7a5cb5, case 3): return
    /// before the set-speed keys and FUNC_001038 steering while time is stopped (DATA_007706 is 0), the focus module
    /// is the flight view (low byte of DATA_008619 is 3) and the view mode DATA_008872 is not a turret view (2 or 3).
    /// AJ v1.13 beta 4 changelog; AJ ships it on (gate and cfg byte preset to 1). The FUNC_001429 mouse-mickey
    /// half (AJ 0x511ba0, renderer flag 0x4c2b4d0 unresolved) is deferred, not ported.
    bool NoFlightInputsWhilePaused = false;
    
    /// SystemInfoDisplayFix - FUNC_000840 (AJ 0x42ac2e/0x42ac7a/0x42acc6/0x42ae3f, gate 0x7a5d02, case 0xb): the System
    /// Data (0xf7, both action tables), Trade (0xf9) and Government (0xfa) buttons open FUNC_000842 even when no star is
    /// highlighted under the sector-map cursor (DATA_008953 is 0), instead of falling through to the sector-map redraw
    /// JUMP_003454. AJ v1.11 changelog; AJ ships it on. AJ's ungated 0x899fde store (D3D redraw
    /// bookkeeping) is not ported.
    bool SystemInfoDisplayFix = false;
    
    /// HideTradeInfoWithoutStations - FUNC_000843 Trade screen (AJ 0x42bb82, gate 0x3fe40f5, case 0xc): after the 0x84b4
    /// header, a system with no starports or orbital stations (DATA_008855 is 0) skips the 33-commodity import/export
    /// list and ends with FUNC_001637_FlipScreen, as the list does. AJ v1.15 beta 1 changelog; AJ ships it off.
    bool HideTradeInfoWithoutStations = false;
    
    /// UnexploredSystemInfo - tri-state 0/1/2 (gate 0x7a5cb7 = raw cfg byte, case 0xd). The bool is the switch (nonzero =
    /// on, counted like every flag); UnexploredSystemInfoMode keeps the raw cfg value (strtol base 0), which the sites
    /// truncate to int8_t as AJ's `cmpb $1,gate` does: > 1 always allows, 1 allows only for the current system
    /// (DATA_008885 == DATA_008958), <= 0 takes the original path.
    /// Sites: FUNC_000840 0x6e/0x72 (AJ 0x42ad57), FUNC_000842 (0x42b8c6) and FUNC_000843 0x6e/0x72 (0x42bddf) bypass their
    /// DATA_008962 == 0 "unexplored" exits while the mode allows; the AJ-new FUNC_000843 action >= 0x80 exit (0x42bf38)
    /// applies while the switch is on and the mode does not allow. AJ v1.15 beta 1 changelog; AJ ships 1. AJ's
    /// same check with the switch off (v1.13b4 crash fix) is UnexploredSystemInfoCrashFix.
    bool UnexploredSystemInfo = false;
    int32_t UnexploredSystemInfoMode = 0;  // raw cfg value; not a flag, not counted (PatchGates still has 51 flags)
    
    /// FixPlanet119_RemoveAtmosphere - case 0xe: model 0x77 ("small barren sphere of rock": Ceres, Europa, Pluto, ...)
    /// loses its atmosphere. Byte 1 of its +0x34 collision program DATA_003114 (first command's flags; bit 0 = inside
    /// the atmosphere -> FUNC_001014 heat/drag, FUNC_001034 cargo) reads 0x83 -> 0x82 (AJ applier 0x4e2871).
    /// Read override AndyJCollisionCmdFlags in FUNC_000582 (terrain_query.cpp).
    bool FixPlanet119_RemoveAtmosphere = false;
    
    /// FixPlanet121_AddAtmosphere - case 0xf: model 0x79 ("rocky planet with thin atmosphere": Triton) gains an
    /// atmosphere. Byte 1 of its +0x34 collision program DATA_003122 (first command's flags; bit 0 = inside the
    /// atmosphere) reads 0x82 -> 0x83 (AJ applier 0x4e28cb).
    /// Read override AndyJCollisionCmdFlags in FUNC_000582 (terrain_query.cpp).
    bool FixPlanet121_AddAtmosphere = false;
    
    /// FixPlanet124_AddAtmosphere - case 0x10: model 0x7c ("methane weather system and corrosive atmosphere": Titan)
    /// gains an atmosphere. Byte 1 of its +0x34 collision program DATA_003134 (first command's flags; bit 0 = inside
    /// the atmosphere) reads 0x82 -> 0x83 (AJ applier 0x4e2925).
    /// Read override AndyJCollisionCmdFlags in FUNC_000582 (terrain_query.cpp).
    bool FixPlanet124_AddAtmosphere = false;
    
    /// EarthPlanetType - Earth's planet model, case 0x11: FUNC_000875 `push dword 0x81` (L61534, AJ 0x42dcf8) becomes the
    /// cfg value. The bool is the switch (counted; still 51 flags); EarthPlanetTypeValue is the raw int32 cfg value pushed
    /// instead of the FFE immediate, valid only while the bool is set: not a flag, not counted; a direct setter must set
    /// both. Accepted 125..134 (anything else non-zero is ignored with a warning), FFE 129, AJ ships 131. It is a
    /// model index (record 4 +0x0c); the body type stays 0x0a.
    bool EarthPlanetType = false;
    int32_t EarthPlanetTypeValue = 0;
    
    /// LondonPosition1-2, ParisPosition1-2, TokyoPosition1-2, NewYorkPosition1-2,
    /// NewMoscowPosition1-2, NewSanFranciscoPosition1-2, SydneyPosition1-2
    /// City landing positions, 7 cities x 2 coordinates (cases 0x12-0x1f): FUNC_000875 immediates L61554-61621 (AJ
    /// 0x42dd37..0x42de2d) passed to FUNC_000874. Position1 is its argument 4 (+0x22), Position2 its argument 3 (+0x12).
    /// Each bool is a switch (counted); each Value is the raw int32 cfg value pushed instead of the FFE immediate, valid
    /// only while its bool is set: not a flag, not counted; a direct setter must set both. Hundredths of a degree, only
    /// the low 16 bits matter; 36000 is a real 0; 1 is ignored with a warning (36001 is a real 1); negatives are
    /// honoured.
    bool LondonPosition1 = false;
    int32_t LondonPosition1Value = 0;
    bool LondonPosition2 = false;
    int32_t LondonPosition2Value = 0;
    bool ParisPosition1 = false;
    int32_t ParisPosition1Value = 0;
    bool ParisPosition2 = false;
    int32_t ParisPosition2Value = 0;
    bool TokyoPosition1 = false;
    int32_t TokyoPosition1Value = 0;
    bool TokyoPosition2 = false;
    int32_t TokyoPosition2Value = 0;
    bool NewYorkPosition1 = false;
    int32_t NewYorkPosition1Value = 0;
    bool NewYorkPosition2 = false;
    int32_t NewYorkPosition2Value = 0;
    bool NewMoscowPosition1 = false;
    int32_t NewMoscowPosition1Value = 0;
    bool NewMoscowPosition2 = false;
    int32_t NewMoscowPosition2Value = 0;
    bool NewSanFranciscoPosition1 = false;
    int32_t NewSanFranciscoPosition1Value = 0;
    bool NewSanFranciscoPosition2 = false;
    int32_t NewSanFranciscoPosition2Value = 0;
    bool SydneyPosition1 = false;
    int32_t SydneyPosition1Value = 0;
    bool SydneyPosition2 = false;
    int32_t SydneyPosition2Value = 0;
    
    /// ForcePlanetRotation - FUNC_000866's day spin (L60834; AJ 0x42d52a, predicate 0x4e3340, gate 0x3fe40fb, case 0x20)
    /// also turns bodies with spin byte +0xc8 == 0: model word 0x7d..0x89 always, 0x75..0x7c when the parent is a star
    /// (0x8a..0x94). Register-only: +0xc8 is never written. Also gated in WorldOrbitAdvanceBody (world scaffold).
    bool ForcePlanetRotation = false;
    
    /// NoClickRepeatDuringVideo - FUNC_001432's held-LMB repeat (L86283 `DATA_007705 >= 0x1a`) uses a threshold latched at
    /// each fresh press: 0xffe while the AVI file DATA_002320 is open (AJ 0x765528), else 0x1a (AJ 0x43eb1f/0x43eb79,
    /// gate 0x7a5cf9, case 0xa). AJ var 0x899f96 = s_aj899f96 in core.cpp (int16, starts at 0). No visible effect until
    /// FUNC_000120 can open a video (AVI path follow-up).
    bool NoClickRepeatDuringVideo = false;
    
    /// PauseDuringVideo - N/A in JJFFE: FUNC_000120 DATA_007706 = 0 / 0x3e2 around the video (gate 0x7a5cf8, case 9).
    /// Already unconditional in ffe.asm L13939/L14102 and our port (FUNC_000120: 0 at entry, 0x3e2 on both exits). Flag kept for cfg compatibility, no behaviour.
    bool PauseDuringVideo = false;
    
    /// CheatEnabled - C + right Ctrl + right Alt adds 10,000,000 tenths ($1,000,000.0) to DATA_008888 once per C key
    /// event (press, +300 ms, then every 30 ms; wraps, no clamp). AJ 0x512f52 in its InputKeybReadStates 0x512650
    /// (from FUNC_001429 at AJ 0x43e73c; gate 0x3fe40ff, case 0x21); not Ctrl+RAlt+C (AJ cfg text) nor LCTRL+LALT
    /// Helper AndyJCheatKeyPoll (core.cpp), called from sdl_input.cpp.
    bool CheatEnabled = false;
    
    // =========================================================================
    // Fixes AndyJ applied unconditionally (gated here for NASM parity)
    // =========================================================================
    
    /// PoliceType0xF4 - police ship type 0xF4 counted as police (AJ unconditional)
    bool PoliceType0xF4 = false;
    
    /// RockworthMessageFix - Rockworth data fix: msg 0xa910 -> 0xa90f at
    /// DATA_000543+0x15. An earlier analysis called this "the 3rd of 9 message-response records";
    /// the 9 skeleton matches actually span nine different mission scripts
    /// (DATA_000152/291/543/720/787/1142/1220/1343/1517) and only this one belongs to
    /// the Rockworth Legal Academy response.
    /// Applied to the mission-image copy when InstallMissionImage first builds it
    /// (see ApplyRockworthMessageFix), so the flag must be set before the first
    /// mission-VM call (main.cpp loads gates right after the blob). Toggling it
    /// after the image is installed has no effect. The blob is never modified.
    bool RockworthMessageFix = false;
    
    /// HitchhikerMessageFix - AJ v1.17 beta 2 changelog. Hitch-hiker completion block DATA_000327+0x26 shows
    /// msg 0xa9d4 (new DATA_001699 entry 0x1d4: "Thanks for bringing us here. The $[MiR(Finn cash)
    /// has been transferred to your account. Good Luck!") instead of the dolphin 0xa967; the dolphin
    /// site DATA_000158+0x3d is unchanged. Image patch applied once in InstallMissionImage (see
    /// ApplyHitchhikerMessageFix), so set the flag before the first mission-VM call; the FUNC_000062
    /// overlay reads the live flag, so reloading gates after install does not re-patch the image
    /// (same caveat as Rockworth). AJ applies it unconditionally (ffed3daj file 0x1d0006).
    /// This fix is not in FUNC_000324 -
    /// that site is BerthingChargeMessageFix below.
    bool HitchhikerMessageFix = false;
    
    /// BerthingChargeMessageFix - AJ v1.08 changelog: FUNC_000324 insufficient-funds branch emits 0x9956
    /// ("Pay $X berthing charge by midnight...") instead of the landing-charge 0x9955. AJ applies it
    /// unconditionally (ffed3daj 0x416aa3). Message IDs already exist in the table.
    bool BerthingChargeMessageFix = false;
    
    /// PhotographBBSFix - AJ v1.17 beta 2 changelog: FUNC_000500 (reply to "How do I film the ...?", msg 0x9866)
    /// shows 0x9958 as a plain message (ctx[0]=0x9958; FUNC_000352) instead of the FUNC_000353
    /// speaker-quote wrapper (ctx[11]=0x9958, outer 0x992d). String text unchanged. AJ applies it
    /// unconditionally (ffed3daj 0x41b7ef). Wired in FUNC_000500.
    bool PhotographBBSFix = false;

    /// PhotoMissionGradingFix - AJ v1.17 beta 1 changelog: unsigned exp-distance compares in FUNC_001125
    /// (photo recording, obj+0x88 vs contract +0x1b) and FUNC_000300 (contract grade +0x1b < 11).
    /// FUNC_000300 also keeps the outcome grade (does not overwrite it with the DATA_005119 navy
    /// byte), awards the excellent-photo medal (+1 when msg 0x9c2e), and routes by navy to
    /// FUNC_000304 (Federal) / FUNC_000305 (Imperial). Failure must keep medal -1 (FUNC_000307
    /// guard; AJ b1 crash). AJ unconditional (ffed3daj 0x43cff5, 0x41520e). Wired in FUNC_001125 and FUNC_000300.
    /// Replaces the old medal-award "clamp" flag (there is no clamp).
    bool PhotoMissionGradingFix = false;
    
    /// ChaffBribeArrayFix - N/A in JJFFE: DATA_ConfiscatedCargo is
    /// part of the Anisotropic mod's confiscation/bribe system and does not exist
    /// in ffe.asm; no 33-cargo array in the port is sized 64 bytes. Kept for cfg
    /// compatibility; has no behaviour.
    bool ChaffBribeArrayFix = false;
    
    /// UnexploredSystemInfoCrashFix - AJ v1.13b4 crash fix (v1.13 beta 4 changelog; ffed3daj 0x42bf38, start of
    /// JUMP_003503, run by AJ with gate 0x7a5cb7 at 0): FUNC_000843 action >= 0x80 on an unexplored system
    /// (DATA_008962 == 0) while the UnexploredSystemInfo mode does not allow re-posts the action through
    /// GuiSetLastAction and returns. Without it FUNC_000851 walks the never-filled DATA_008778 tree and faults
    /// (NASM and port alike).
    bool UnexploredSystemInfoCrashFix = false;
    
    // =========================================================================
    // Loader implementation
    // =========================================================================
    
    /**
     * Load patch gates from jjffe.cfg [PATCHES] section.
     * 
     * Load first resets every flag to false (g_patchGates = PatchGates{}), so a
     * failed or partial load never leaves stale flags from a previous call.
     * 
     * @param cfgPath Path to configuration file (e.g., "jjffe.cfg")
     * @return true if section found and loaded (even if empty), false on error
     */
    static bool Load(const char* cfgPath);
};

/// Global patch gates instance (extern declaration)
extern PatchGates g_patchGates;

/// Result of ApplyRockworthMessageFix and ApplyHitchhikerMessageFix (shared by both
/// mission-image message fixes).
enum class RockworthFixResult { Disabled, Applied, AlreadyApplied, Mismatch, OutOfRange };

/// Rockworth patch site: offset into the mission image (whose base is blob
/// OFFSET_DATA_000090) of the 16-bit msg id in DATA_000543+0x15 (== 0x3748).
extern const uint32_t kRockworthMsgImageOffset;

/// Rockworth fix: if RockworthMessageFix is set and the site holds 10 a9 (0xa910),
/// rewrite it to 0f a9 (0xa90f). Returns Disabled before touching memory when
/// the flag is off. Writes nothing (stderr warning) if the bytes are unexpected.
RockworthFixResult ApplyRockworthMessageFix(uint8_t* missionImage, size_t imageSize);

/// AJ v1.17 beta 2 changelog patch site: offset into the mission image (base blob OFFSET_DATA_000090)
/// of the 16-bit msg id in the hitch-hiker completion block DATA_000327+0x26 (== 0x1c06).
extern const uint32_t kHitchhikerMsgImageOffset;

/// AJ v1.17 beta 2 changelog: if HitchhikerMessageFix is set and the site holds 67 a9 (0xa967),
/// rewrite it to d4 a9 (0xa9d4). Returns Disabled before touching memory when the flag
/// is off. Writes nothing (stderr warning) if the bytes are unexpected.
RockworthFixResult ApplyHitchhikerMessageFix(uint8_t* missionImage, size_t imageSize);

/// AndyJ CheatEnabled (case 0x21, gate 0x3fe40ff; AJ 0x512f52 in AJ's InputKeybReadStates 0x512650, called from
/// FUNC_001429_GuiReadAllInput at AJ 0x43e73c). With the gate on and C, right Ctrl and right Alt all down (raw
/// physical state), adds 0x989680 (10,000,000 tenths = $1,000,000.0) to the cash DATA_008888 when cRepeatAt < now
/// (unsigned). cRepeatAt = C's key-repeat time keyTimes[0x2e] BEFORE this poll's key-state update, now = a fresh
/// ms timer read. uint32 add: wraps, no clamp. Defined in core.cpp (owns DATA_008888); called from
/// src/platform/sdl_input.cpp InputKeybReadStates. SDL-free, so jjffe_core needs no SDL.
void AndyJCheatKeyPoll(bool cDown, bool rCtrlDown, bool rAltDown, uint32_t cRepeatAt, uint32_t now);

/// PoliceType0xF4: police ship type at obj+0x118. 0x0e is original FFE police; 0xf4
/// (Anisotropic/Hellmod police, == (int8_t)-12) counts only with PoliceType0xF4.
/// Callers holding an int8_t must pass static_cast<uint8_t>(v).
inline bool IsPoliceType(uint8_t t)
{
    return t == 0x0e || (g_patchGates.PoliceType0xF4 && t == 0xf4);
}

/// ForceGreenThargoidLasers. Laser colour 0xd5 for Thargoid models 0x11, 0x3f,
/// 0x45, 0x31..0x34 unless the object type byte (+0x87) is 3 (AJ FUN_0044dfa0 @0x44e067).
inline bool IsThargoidGreenLaser(uint32_t model, uint8_t type)
{
    return g_patchGates.ForceGreenThargoidLasers && type != 3 &&
           (model == 0x11 || model == 0x3f || model == 0x45 || (model >= 0x31 && model <= 0x34));
}

} // namespace jjffe

#endif // JJFFE_CORE_PATCH_GATES_H
