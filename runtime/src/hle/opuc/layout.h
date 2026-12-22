// Struct offsets, table strides and sound ids that differ between the releases.
//
// ROUJAF is an older build of the game than ROUPAF: many of its game classes miss a few members, so later members sit
// lower. Two more differences sit beside their only user in dev_menu.cpp: the ALTextGC fields (0xC lower) and the
// item_src row (ItemSrc). Every other offset in hle/opuc is the same in both releases (checked against the aligned code of both DOLs)
// and stays a literal at its use. Source: vault entities/japanese-release, "Struct layouts".
#pragma once

#include "guest_abi/guest_region.h"

#include <cstdint>

namespace OpucLayout {

inline uint32_t Pick(uint32_t pal, uint32_t jpRev1) {
    return &::GuestRegion::CurrentFacts() == &::GuestRegion::kJpRev1 ? jpRev1 : pal;
}

// One value per release, chosen when it is read. Constant-initialized on purpose: a plain `const uint32_t` set by
// Pick() at start-up can still be 0 when another file-scope constant copies it.
struct PerRelease {
    uint32_t pal, jpRev1;
    operator uint32_t() const { return Pick(pal, jpRev1); }
};

// ALNode / ALWidget (the vtable slots are the same)
inline constexpr PerRelease kNodeDrawState{0x78, 0x74};
inline constexpr PerRelease kWidgetSkinId{0xCC, 0xC8};
inline constexpr PerRelease kWidgetPadOverride{0x108, 0x104};
inline constexpr PerRelease kWidgetUserId{0x140, 0x13C};       // decision kind / row index
inline constexpr PerRelease kWidgetButtonSize{0x150, 0x14C};
inline constexpr PerRelease kCameraView{0x104, 0x100};         // ALCamera world-to-view matrix, 0x10 per row

// Menus
inline constexpr PerRelease kPauseTopButtons{0x48, 0x44};      // handles of WBC0-6
inline constexpr PerRelease kPauseTopKind{0x64, 0x60};
inline constexpr PerRelease kItemListRowTable{0x64, 0x68};
inline constexpr PerRelease kItemGridCols{9, 7};               // cells per row of the bag grid (5 rows)

// StatusGauge
inline constexpr PerRelease kGaugeShown{0x58, 0x64};

// CharaManager, AdvMain
inline constexpr PerRelease kCharaManagerCampMenu{0x30C, 0x418};

// CharaObj and its parts
inline constexpr PerRelease kCharaBreakRush{0x1630, 0x1514};
inline constexpr PerRelease kCharaItemUse{0x16C4, 0x15A4};
inline constexpr PerRelease kItemUseHeldId{0x9C, 0x88};
inline constexpr PerRelease kToolOwner{0x13E8, 0x13E4};        // CharaDigup / CharaCapture -> CharaObj
inline constexpr PerRelease kBreakRushBlinkSteps{0x78, 0x74};
inline constexpr PerRelease kBreakRushHud{0x8C, 0x88};
inline constexpr PerRelease kDamageState{0x78, 0x74};          // PlayObjDamage
inline constexpr PerRelease kDamageHitWork{0x84, 0x80};

// PlayObjHitWork (+0..+2 and +0x14.. are the same)
inline constexpr PerRelease kHitFlags{0x04, 0x0C};
inline constexpr PerRelease kHitDamage{0x08, 0x04};            // s16
inline constexpr PerRelease kHitDamage2{0x0A, 0x06};           // s16
inline constexpr PerRelease kHitWordC{0x0C, 0x08};
inline constexpr PerRelease kHitKind{0x0E, 0x10};              // u8 reaction kind
inline constexpr PerRelease kHitByte11{0x11, 0x12};
inline constexpr PerRelease kHitByte12{0x12, 0x13};

// FishingFloat
inline constexpr PerRelease kFloatRunning{0x48, 0x44};
inline constexpr PerRelease kFloatRunDir{0x54, 0x50};

// Enemies
inline constexpr PerRelease kManagerWaitingGroups{0x30, 0x24};
inline constexpr PerRelease kManagerEncounteredGroups{0x38, 0x2C};
inline constexpr PerRelease kGroupMembers{0x98, 0x94};
inline constexpr PerRelease kEnemyGroupLink{0x98, 0x84};
inline constexpr PerRelease kEnemyId{0xAC, 0x98};
inline constexpr PerRelease kEnemyAiType{0xB4, 0xA0};
inline constexpr PerRelease kEnemyFlags{0xBC, 0xA8};
inline constexpr PerRelease kEnemyAttackKind{0xC4, 0xAC};
inline constexpr PerRelease kEnemyEvents{0xD8, 0xB8};
inline constexpr PerRelease kEnemyPerception{0xE0, 0xC0};
inline constexpr PerRelease kEnemyLastPerception{0x108, 0xE8};
inline constexpr PerRelease kEnemyDistance{0x154, 0x134};
inline constexpr PerRelease kEnemyHome{0x1C8, 0x1A8};
inline constexpr PerRelease kEnemyTimer{0x214, 0x1F0};
inline constexpr PerRelease kEnemyLockout{0x218, 0x1F4};
inline constexpr PerRelease kEnemyFreeze{0x23C, 0x218};
inline constexpr PerRelease kFactoryBaseTable{0x1C, 0x18};
inline constexpr PerRelease kFactoryAiRows{0x124, 0xF8};
inline constexpr PerRelease kEnemyBaseRowSize{0x5C, 0x48};
inline constexpr PerRelease kEnemyAiRowSize{0x98, 0x8C};
inline constexpr PerRelease kTransitionStates{0x26, 0x23};     // 8-byte list heads per kind

// Planner: ROUJAF's UtilAiStage has no leading UtilAi*, its atk rows 12 more bytes from +0xC on
inline constexpr PerRelease kStageIndex{0x0C, 0x08};
inline constexpr PerRelease kStageBlock{0x10, 0x0C};
inline constexpr PerRelease kStageConds{0x560, 0x55C};
inline constexpr PerRelease kStageCondCount{0x564, 0x560};
inline constexpr PerRelease kAtkRangeMin{0x18, 0x24};
inline constexpr PerRelease kAtkRangeMax{0x1C, 0x28};
inline constexpr PerRelease kAtkFacing{0x20, 0x2C};

// Sound effects of the menus (0x20000E5C-5F are the same)
inline constexpr PerRelease kSeBuzz{0x20001560, 0x20001657};
inline constexpr PerRelease kSeItemAdd{0x20001566, 0x2000165D};
inline constexpr PerRelease kSeCursorMove{0x2000156B, 0x20001662};

// Whether a pause process runs (menus, talk windows, scenes); `adv` = *(8068A120) AdvMain. ROUPAF keeps the running
// record in the list at +0x20 with its active flag at +0x34. ROUJAF unlinks a record when it starts it (list +0x1C)
// and sets AdvMain +0x39 while it runs (80007a7c, 80007cbc).
template <typename Read8, typename Read32, typename Ok>
bool PauseProcessRunning(uint32_t adv, Read8 read8, Read32 read32, Ok ok) {
    if (&::GuestRegion::CurrentFacts() == &::GuestRegion::kJpRev1) return read8(adv + 0x39u) != 0;
    uint32_t rec = read32(adv + 0x20u);
    for (int n = 0; ok(rec) && n < 64; ++n, rec = read32(rec))
        if (read32(rec + 0x34u) != 0) return true;
    return false;
}

}  // namespace OpucLayout
