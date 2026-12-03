#include "jjffe/core/patch_gates.h"
#include "../ffecfg.h"
#include "data_blob.h"
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace jjffe {

PatchGates g_patchGates;

// RockworthMessageFix: msg16 of record 3 of 9 (Rockworth acceptance), DATA_000543+0x15.
static_assert(data::OFFSET_DATA_000543 - data::OFFSET_DATA_000090 + 0x15 == 0x3748,
              "Rockworth patch site moved; re-check the Rockworth fix against the blob");
static_assert(0x15 + 2 <= data::SIZE_DATA_000543, "patch site outside DATA_000543");
const uint32_t kRockworthMsgImageOffset =
    data::OFFSET_DATA_000543 - data::OFFSET_DATA_000090 + 0x15;

RockworthFixResult ApplyRockworthMessageFix(uint8_t* missionImage, size_t imageSize)
{
    if (!g_patchGates.RockworthMessageFix) return RockworthFixResult::Disabled;
    if (!missionImage || imageSize < static_cast<size_t>(kRockworthMsgImageOffset) + 2)
        return RockworthFixResult::OutOfRange;
    uint8_t* p = missionImage + kRockworthMsgImageOffset;
    if (p[0] == 0x0f && p[1] == 0xa9) return RockworthFixResult::AlreadyApplied;
    if (p[0] != 0x10 || p[1] != 0xa9) {
        fprintf(stderr,
                "Warning: RockworthMessageFix: expected 10 a9 at DATA_000543+0x15, "
                "found %02x %02x; not applied\n", p[0], p[1]);
        return RockworthFixResult::Mismatch;
    }
    p[0] = 0x0f;  // 0xa910 -> 0xa90f (high byte unchanged)
    return RockworthFixResult::Applied;
}

// AndyJ v1.17 beta 2 changelog: HitchhikerMessageFix, msg16 of the hitch-hiker completion block, DATA_000327+0x26.
static_assert(data::OFFSET_DATA_000327 - data::OFFSET_DATA_000090 + 0x26 == 0x1c06,
              "hitch-hiker patch site moved; re-check the AndyJ v1.17 beta 2 hitch-hiker fix against the blob");
static_assert(0x26 + 2 <= data::SIZE_DATA_000327, "patch site outside DATA_000327");
const uint32_t kHitchhikerMsgImageOffset =
    data::OFFSET_DATA_000327 - data::OFFSET_DATA_000090 + 0x26;

RockworthFixResult ApplyHitchhikerMessageFix(uint8_t* missionImage, size_t imageSize)
{
    if (!g_patchGates.HitchhikerMessageFix) return RockworthFixResult::Disabled;
    if (!missionImage || imageSize < static_cast<size_t>(kHitchhikerMsgImageOffset) + 2)
        return RockworthFixResult::OutOfRange;
    uint8_t* p = missionImage + kHitchhikerMsgImageOffset;
    if (p[0] == 0xd4 && p[1] == 0xa9) return RockworthFixResult::AlreadyApplied;
    if (p[0] != 0x67 || p[1] != 0xa9) {
        fprintf(stderr,
                "Warning: HitchhikerMessageFix: expected 67 a9 at DATA_000327+0x26, "
                "found %02x %02x; not applied\n", p[0], p[1]);
        return RockworthFixResult::Mismatch;
    }
    p[0] = 0xd4;  // 0xa967 -> 0xa9d4 (high byte unchanged)
    return RockworthFixResult::Applied;
}

bool PatchGates::Load(const char* cfgPath) {
    // Reset every flag to OFF first: each failure path below then leaves all
    // patches disabled, and a reload drops flags that are no longer set.
    g_patchGates = PatchGates{};
    
    if (!cfgPath) {
        fprintf(stderr, "Warning: PatchGates::Load called with null path\n");
        return false;
    }
    
    CfgStruct cfg;
    memset(&cfg, 0, sizeof(CfgStruct));
    
    // Cast away const for C API compatibility (ffecfg.c expects char*)
    char* cfgPathMutable = const_cast<char*>(cfgPath);
    
    if (!CfgOpen(&cfg, cfgPathMutable)) {
        fprintf(stderr, "Warning: Could not open config file %s for patch loading\n", cfgPath);
        return false;
    }
    
    if (!CfgFindSection(&cfg, const_cast<char*>("PATCHES"))) {
        fprintf(stderr, "Info: No [PATCHES] section in %s (all patches disabled)\n", cfgPath);
        CfgClose(&cfg);
        return false;
    }
    
    // Helper lambda to read boolean flags from config
    auto readFlag = [&](const char* key, bool& gate) {
        int val = 0;
        // Cast away const for C API compatibility
        char* keyMutable = const_cast<char*>(key);
        if (CfgGetKeyValDef(&cfg, keyMutable, &val, 0)) {
            gate = (val != 0);
            if (gate) {
                printf("  [PATCHES] %s = enabled\n", key);
            }
        }
    };
    
    // Value keys (AJ cases 0x11-0x1f): 0 or absent is off (FFE immediate kept). Exactly 1 is the cfg's old "enable"
    // and is ignored with a warning, as is anything outside [lo, hi]; an ignored key leaves the bool false and the
    // value 0. AJ's reader drops negatives and range-checks Earth's old value; we honour negatives and check the new one.
    auto readValue = [&](const char* key, bool& gate, int32_t& value, int32_t lo, int32_t hi) {
        int val = 0;
        if (!CfgGetKeyValDef(&cfg, const_cast<char*>(key), &val, 0) || val == 0) return;
        if (val == 1 || val < lo || val > hi) {
            fprintf(stderr, "Warning: [PATCHES] %s: %d is not a valid value; ignored\n", key, val);
            return;
        }
        gate = true;
        value = val;
        printf("  [PATCHES] %s = %d\n", key, val);
    };
    
    printf("Loading AndyJ's bug-fix patches from [PATCHES] section...\n");
    
    // Core infrastructure
    readFlag("ProcessPriority", g_patchGates.ProcessPriority);
    
    // Bug fixes
    readFlag("FixTargetLostMessageTiming", g_patchGates.FixTargetLostMessageTiming);
    readFlag("FixMilitaryBaseCreation", g_patchGates.FixMilitaryBaseCreation);
    readFlag("FixEscapePodThrusters", g_patchGates.FixEscapePodThrusters);
    readFlag("CargoScoopFix", g_patchGates.CargoScoopFix);
    readFlag("EnhancedMissileLaunch", g_patchGates.EnhancedMissileLaunch);
    readFlag("DisableAICombatVelocityFudge", g_patchGates.DisableAICombatVelocityFudge);
    readFlag("DisableEnginesOffCombatVelocityFudge", g_patchGates.DisableEnginesOffCombatVelocityFudge);
    readFlag("BetaLyraeFix", g_patchGates.BetaLyraeFix);
    readFlag("NoTurretMovementWhilePaused", g_patchGates.NoTurretMovementWhilePaused);
    readFlag("RememberMilitaryBoardIdx", g_patchGates.RememberMilitaryBoardIdx);
    readFlag("FixAutoPilotLanding", g_patchGates.FixAutoPilotLanding);
    readFlag("BlockLaserFireFromCabin", g_patchGates.BlockLaserFireFromCabin);
    readFlag("FixDockingRequests", g_patchGates.FixDockingRequests);
    readFlag("ExtendInterceptionDistance", g_patchGates.ExtendInterceptionDistance);
    readFlag("ForceGreenThargoidLasers", g_patchGates.ForceGreenThargoidLasers);
    readFlag("PauseAfterLoad", g_patchGates.PauseAfterLoad);
    readFlag("NoFlightInputsWhilePaused", g_patchGates.NoFlightInputsWhilePaused);
    readFlag("SystemInfoDisplayFix", g_patchGates.SystemInfoDisplayFix);
    readFlag("HideTradeInfoWithoutStations", g_patchGates.HideTradeInfoWithoutStations);
    readFlag("UnexploredSystemInfo", g_patchGates.UnexploredSystemInfo);
    // UnexploredSystemInfo is tri-state (AJ gate 0x7a5cb7 is a raw byte copy of the cfg value): keep the raw
    // value next to the bool switch for the FUNC_000840/842/843 sites. A missing key leaves 0 (reset above).
    {
        int val = 0;
        if (CfgGetKeyValDef(&cfg, const_cast<char*>("UnexploredSystemInfo"), &val, 0))
            g_patchGates.UnexploredSystemInfoMode = val;
    }
    readFlag("FixPlanet119_RemoveAtmosphere", g_patchGates.FixPlanet119_RemoveAtmosphere);
    readFlag("FixPlanet121_AddAtmosphere", g_patchGates.FixPlanet121_AddAtmosphere);
    readFlag("FixPlanet124_AddAtmosphere", g_patchGates.FixPlanet124_AddAtmosphere);
    readValue("EarthPlanetType", g_patchGates.EarthPlanetType, g_patchGates.EarthPlanetTypeValue, 125, 134);
    
    // City positions (7 cities x 2 coordinates, 14 keys). The full int32 range means only the exactly-1 check
    // applies here (negatives are honoured on purpose). CfgGetKeyValDef parses with strtol into an int, so an
    // over-wide literal arrives already truncated and is accepted; only the low 16 bits matter to FUNC_000874.
    readValue("LondonPosition1", g_patchGates.LondonPosition1, g_patchGates.LondonPosition1Value, INT32_MIN, INT32_MAX);
    readValue("LondonPosition2", g_patchGates.LondonPosition2, g_patchGates.LondonPosition2Value, INT32_MIN, INT32_MAX);
    readValue("ParisPosition1", g_patchGates.ParisPosition1, g_patchGates.ParisPosition1Value, INT32_MIN, INT32_MAX);
    readValue("ParisPosition2", g_patchGates.ParisPosition2, g_patchGates.ParisPosition2Value, INT32_MIN, INT32_MAX);
    readValue("TokyoPosition1", g_patchGates.TokyoPosition1, g_patchGates.TokyoPosition1Value, INT32_MIN, INT32_MAX);
    readValue("TokyoPosition2", g_patchGates.TokyoPosition2, g_patchGates.TokyoPosition2Value, INT32_MIN, INT32_MAX);
    readValue("NewYorkPosition1", g_patchGates.NewYorkPosition1, g_patchGates.NewYorkPosition1Value, INT32_MIN, INT32_MAX);
    readValue("NewYorkPosition2", g_patchGates.NewYorkPosition2, g_patchGates.NewYorkPosition2Value, INT32_MIN, INT32_MAX);
    readValue("NewMoscowPosition1", g_patchGates.NewMoscowPosition1, g_patchGates.NewMoscowPosition1Value, INT32_MIN, INT32_MAX);
    readValue("NewMoscowPosition2", g_patchGates.NewMoscowPosition2, g_patchGates.NewMoscowPosition2Value, INT32_MIN, INT32_MAX);
    readValue("NewSanFranciscoPosition1", g_patchGates.NewSanFranciscoPosition1, g_patchGates.NewSanFranciscoPosition1Value, INT32_MIN, INT32_MAX);
    readValue("NewSanFranciscoPosition2", g_patchGates.NewSanFranciscoPosition2, g_patchGates.NewSanFranciscoPosition2Value, INT32_MIN, INT32_MAX);
    readValue("SydneyPosition1", g_patchGates.SydneyPosition1, g_patchGates.SydneyPosition1Value, INT32_MIN, INT32_MAX);
    readValue("SydneyPosition2", g_patchGates.SydneyPosition2, g_patchGates.SydneyPosition2Value, INT32_MIN, INT32_MAX);
    
    readFlag("ForcePlanetRotation", g_patchGates.ForcePlanetRotation);
    readFlag("NoClickRepeatDuringVideo", g_patchGates.NoClickRepeatDuringVideo);
    readFlag("PauseDuringVideo", g_patchGates.PauseDuringVideo);
    readFlag("CheatEnabled", g_patchGates.CheatEnabled);
    
    // Fixes AndyJ applied unconditionally (gated for NASM parity)
    readFlag("PoliceType0xF4", g_patchGates.PoliceType0xF4);
    readFlag("RockworthMessageFix", g_patchGates.RockworthMessageFix);
    readFlag("HitchhikerMessageFix", g_patchGates.HitchhikerMessageFix);
    readFlag("BerthingChargeMessageFix", g_patchGates.BerthingChargeMessageFix);
    readFlag("PhotographBBSFix", g_patchGates.PhotographBBSFix);
    readFlag("PhotoMissionGradingFix", g_patchGates.PhotoMissionGradingFix);
    readFlag("ChaffBribeArrayFix", g_patchGates.ChaffBribeArrayFix);
    readFlag("UnexploredSystemInfoCrashFix", g_patchGates.UnexploredSystemInfoCrashFix);
    
    CfgClose(&cfg);
    
    // Count enabled patches
    int enabledCount = 0;
    #define COUNT_IF(flag) if (g_patchGates.flag) enabledCount++
    COUNT_IF(ProcessPriority);
    COUNT_IF(FixTargetLostMessageTiming);
    COUNT_IF(FixMilitaryBaseCreation);
    COUNT_IF(FixEscapePodThrusters);
    COUNT_IF(CargoScoopFix);
    COUNT_IF(EnhancedMissileLaunch);
    COUNT_IF(DisableAICombatVelocityFudge);
    COUNT_IF(DisableEnginesOffCombatVelocityFudge);
    COUNT_IF(BetaLyraeFix);
    COUNT_IF(NoTurretMovementWhilePaused);
    COUNT_IF(RememberMilitaryBoardIdx);
    COUNT_IF(FixAutoPilotLanding);
    COUNT_IF(BlockLaserFireFromCabin);
    COUNT_IF(FixDockingRequests);
    COUNT_IF(ExtendInterceptionDistance);
    COUNT_IF(ForceGreenThargoidLasers);
    COUNT_IF(PauseAfterLoad);
    COUNT_IF(NoFlightInputsWhilePaused);
    COUNT_IF(SystemInfoDisplayFix);
    COUNT_IF(HideTradeInfoWithoutStations);
    COUNT_IF(UnexploredSystemInfo);
    COUNT_IF(FixPlanet119_RemoveAtmosphere);
    COUNT_IF(FixPlanet121_AddAtmosphere);
    COUNT_IF(FixPlanet124_AddAtmosphere);
    COUNT_IF(EarthPlanetType);
    COUNT_IF(LondonPosition1);
    COUNT_IF(LondonPosition2);
    COUNT_IF(ParisPosition1);
    COUNT_IF(ParisPosition2);
    COUNT_IF(TokyoPosition1);
    COUNT_IF(TokyoPosition2);
    COUNT_IF(NewYorkPosition1);
    COUNT_IF(NewYorkPosition2);
    COUNT_IF(NewMoscowPosition1);
    COUNT_IF(NewMoscowPosition2);
    COUNT_IF(NewSanFranciscoPosition1);
    COUNT_IF(NewSanFranciscoPosition2);
    COUNT_IF(SydneyPosition1);
    COUNT_IF(SydneyPosition2);
    COUNT_IF(ForcePlanetRotation);
    COUNT_IF(NoClickRepeatDuringVideo);
    COUNT_IF(PauseDuringVideo);
    COUNT_IF(CheatEnabled);
    COUNT_IF(PoliceType0xF4);
    COUNT_IF(RockworthMessageFix);
    COUNT_IF(HitchhikerMessageFix);
    COUNT_IF(BerthingChargeMessageFix);
    COUNT_IF(PhotographBBSFix);
    COUNT_IF(PhotoMissionGradingFix);
    COUNT_IF(ChaffBribeArrayFix);
    COUNT_IF(UnexploredSystemInfoCrashFix);
    #undef COUNT_IF
    
    printf("Loaded %d enabled patch(es) from [PATCHES] section\n", enabledCount);
    
    return true;
}

} // namespace jjffe
