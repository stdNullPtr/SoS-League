#pragma once
#include <cstddef>

namespace offsets
{
    using std::ptrdiff_t;

    constexpr bool UPDATE{ false };

    // from base
    constexpr auto sGameVersion{ "8B 44 24 04 BA ? ? ? ? 2B D0" };
    constexpr ptrdiff_t oGameVersion{ 0x35183B8 }; //10.24

    constexpr auto sGameTime{ "F3 0F 11 05 ? ? ? ? 8B 49" };
    constexpr ptrdiff_t oGameTime{ 0x34FF228 }; //10.24

    constexpr auto sHUDInstance{ "8B 0D ? ? ? ? 6A 00 8B 49 34 E8 ? ? ? ? B0" };
    constexpr ptrdiff_t oHUDInstance{ 0x1C6A568 }; //10.24

    constexpr auto sHUDOverlay{ "83 3D ? ? ? ? ? 0F 84 ? ? ? ? 53 56 57 8B 7C 24 10" };
    constexpr ptrdiff_t oHUDOverlay{ 0x28B70A0 }; //10.24

    constexpr auto sMiniMap{ "A3 ? ? ? ? E8 ? ? ? ? 8B C8 8B 10" };
    constexpr ptrdiff_t oMiniMap{ 0x3506B80 }; //10.24

    constexpr auto sChatClientPtr{ "8B 0D ? ? ? ? 6A 00 50 E8 ? ? ? ? 33" };
    constexpr ptrdiff_t oChatClientPtr{ 0x1C67F30 }; //10.24

    constexpr auto sRenderer{ "8B 15 ? ? ? ? 83 EC 08 F3" };
    constexpr ptrdiff_t oRenderer{ 0x352FD44 }; //10.24

    constexpr auto sViewMatrix{ "B9 ? ? ? ? E8 ? ? ? ? B9 ? ? ? ? E9 ? ? ? ?" };
    constexpr ptrdiff_t oViewMatrix{ 0x352CF48 }; //10.24

    constexpr auto sLocalPlayer{ "A1 ? ? ? ? 85 C0 74 07 05 ? ? ? ? EB 02 33 C0 56" };
    constexpr ptrdiff_t oLocalPlayer{ 0x3507098 }; //10.24

    constexpr auto sGameObjectManager{ "8B 0D ? ? ? ? 89 74 24 14" };
    constexpr ptrdiff_t oGameObjectManager{ 0x1C6A530 }; //10.24

    constexpr auto sAIHeroClient{ "8B 0D ? ? ? ? 50 8D 44 24 18" };
    constexpr ptrdiff_t oAIHeroClient{ 0x1C6848C }; //10.24

    constexpr auto sAIMinionClient{ "A1 ? ? ? ? 53 55 8B 6C 24 1C" };
    constexpr ptrdiff_t oAIMinionClient{ 0x28B6B48 }; //10.24

    constexpr auto sAITurretClient{ "8B 0D ? ? ? ? FF 74 24 14 FF 74 24 14 FF 74 24 14" };
    constexpr ptrdiff_t oAITurretClient{ 0x34FE1E0 }; //10.24

    constexpr auto sAIInhibitorClient{ "8B 15 ? ? ? ? 8B 7A 04 8B 42 08 8D 0C 87 3B F9 73 31 66 90" };
    constexpr ptrdiff_t oAIInhibitorClient{ 0x3507814 }; //10.24

    constexpr auto sAIMissileClient{ "C7 47 ? ? ? ? ? 8B 35 ? ? ? ? 8B 46 04" };
    constexpr ptrdiff_t oAIMissileClient{ 0x3505404 }; //10.24

    /*                             */
    /*       HUDInstance           */
    /*                             */
    constexpr ptrdiff_t oHUDInformation{ 0x14 };
    constexpr ptrdiff_t oHUDInputLogic{ 0x24 };
    constexpr ptrdiff_t oHUDSelectLogic{ 0x30 };
    // from HUDInformation
    constexpr ptrdiff_t oMouseWorldPos{ 0x1C };
    constexpr ptrdiff_t oLastClickPos{ 0x28 };
    constexpr ptrdiff_t oObjUnderMouse{ 0x40 };
    // from HUDInputLogic
    constexpr ptrdiff_t oMouseScreenPos{ 0x68 };
    constexpr ptrdiff_t oMouseAttachedToGame{ 0xC0 };
    // from HUDSelectLogic
    constexpr ptrdiff_t oSelectedObjectIndex{ 0x18 };

    /*                             */
    /*       HUDOverlay            */
    /*                             */
    constexpr ptrdiff_t oHUDOverlayInformation{ 0x5C };
    // from OverlayInformation
    constexpr ptrdiff_t oHUDOverlayFPS{ 0x20 };
    constexpr ptrdiff_t oHUDOverlayTime{ 0x48 };
    constexpr ptrdiff_t oHUDOverlayPing{ 0x60 };

    /*                             */
    /*         MiniMap             */
    /*                             */
    constexpr ptrdiff_t oMiniMapInfo{ 0x8C };

    /*                             */
    /*       ChatClient            */
    /*                             */
    constexpr ptrdiff_t oChatBoxPtr{ 0x4 };
    // from ChatBoxPtr
    constexpr ptrdiff_t oCurrentChatWideString{ 0x5E4 };
    constexpr ptrdiff_t oCurrentChatLength{ 0x5F4 };
    constexpr ptrdiff_t oCurrentChatBoxIteration{ 0x61C };
    constexpr ptrdiff_t oChatBoxOpen{ 0x62C };
    constexpr ptrdiff_t oChatBoxTopLeft{ 0x630 };
    constexpr ptrdiff_t oChatBoxBottomRight{ 0x638 };
    constexpr ptrdiff_t oChatBoxActive{ 0x645 };

    /*                             */
    //     GameObjectManager       //
    /*                             */
    constexpr ptrdiff_t oGOMArraySize{ 0x8 };
    constexpr ptrdiff_t oGOMArray{ 0x14 };
    constexpr ptrdiff_t oGOMLastObj{ 0x18 };

    /*                             */
    //       GameObject            //
    /*                             */
    constexpr ptrdiff_t oObjIndex{ 0x20 };
    constexpr ptrdiff_t oObjTeam{ 0x4C };
    constexpr ptrdiff_t oObjName{ 0x6C };
    constexpr ptrdiff_t oObjNetworkID{ 0xCC };
    constexpr ptrdiff_t oObjPos{ 0x1D8 };
    constexpr ptrdiff_t oObjAlive{ 0x218 };
    constexpr ptrdiff_t oObjVisibility{ 0x270 };
    constexpr ptrdiff_t oObjSourceID{ 0x290 };
    constexpr ptrdiff_t oObjMana{ 0x298 };
    constexpr ptrdiff_t oObjAmmo{ 0x308 };
    constexpr ptrdiff_t oObjInvulnerable{ 0x3D0 };
    constexpr ptrdiff_t oObjTargetable{ 0xD00 };
    constexpr ptrdiff_t oObjRecallState{ 0xD8C };
    constexpr ptrdiff_t oObjHealth{ 0xD98 };
    constexpr ptrdiff_t oObjShield{ 0xDD8 };
    constexpr ptrdiff_t oObjArmorPenMod{ 0x1174 };
    constexpr ptrdiff_t oObjMagicPenMod{ 0x1180 };
    constexpr ptrdiff_t oObjLethality{ 0x1194 };
    constexpr ptrdiff_t oObjBonusAtk{ 0x11D0 };
    constexpr ptrdiff_t oObjBonusAP{ 0x11E0 };
    constexpr ptrdiff_t oObjAPBonusMultiplier{ 0x11E4 };
    constexpr ptrdiff_t oObjTotalAS{ 0x124C };
    constexpr ptrdiff_t oObjBaseAtk{ 0x1250 };
    constexpr ptrdiff_t oObjCritRate{ 0x1274 };
    constexpr ptrdiff_t oObjArmor{ 0x1278 };
    constexpr ptrdiff_t oObjBonusArmor{ 0x127C };
    constexpr ptrdiff_t oObjMR{ 0x1280 };
    constexpr ptrdiff_t oObjBonusMR{ 0x1284 };
    constexpr ptrdiff_t oObjMoveSpeed{ 0x1290 };
    constexpr ptrdiff_t oObjAtkRange{ 0x1298 };
    constexpr ptrdiff_t oObjCurrentGold{ 0x1AF0 };
    constexpr ptrdiff_t oObjTotalGold{ 0x1B00 };
    constexpr ptrdiff_t oObjDirection{ 0x1B48 };
    constexpr ptrdiff_t oObjBuffMgr{ 0x213C };
    constexpr ptrdiff_t oObjChanneling{ 0x2B40 };
    constexpr ptrdiff_t oObjChampionName{ 0x3114 };
    constexpr ptrdiff_t oObjExperience{ 0x368C };
    constexpr ptrdiff_t oObjLevel{ 0x3694 };
    constexpr ptrdiff_t oObjSkillPoints{ 0x36BC };
    //contexpr ptrdiff_t oObjActiveTargetingIndex{ 0x3138 };
    //contexpr ptrdiff_t oObjBonusDamageToMinions{ 0x11B0 };
    //contexpr ptrdiff_t oObjReducedDamageFromMinions{ 0x11B4 };
    //#define oObjPerk1 0x3888 // 8D 8E ? ? ? ? E8 ? ? ? ? 8B CE E8 ? ? ? ? A1 // esi+[offset]h // 81 EC ? ? ? ? A1 ? ? ? ? 33 C4 89 84 24 ? ? ? ? 53 8B 9C 24 ? ? ? ? 56 8B F1 88 5C 24 0C // fn + 19F
    //#define oObjPerk2 0x2C8 // 8D 8B ? ? ? ? E8 ? ? ? ? 5F 5E 8D // ebx+[offset]h // E8 ? ? ? ? 8D B3 ? ? ? ? C7 83 ? ? ? ? ? ? ? ? C7 83 ? ? ? ? ? ? ? ? 8B CE // sub_XXX + 44

    /*                             */
    /*        Spellbook            */
    /*                             */
    constexpr ptrdiff_t oObjSpellBook{ 0x26E8 }; // "ERROR: Client Tried to cast a spell from an invalid slot: %d.\n"
    constexpr ptrdiff_t oSpellClass{ 0x478 }; // from spellbook but don't dereference spellbook
    // from spellclass
    constexpr ptrdiff_t oSpellLevel{ 0x20 };
    constexpr ptrdiff_t oSpellReadyTime{ 0x28 };
    constexpr ptrdiff_t oSpellCharges{ 0x58 };
    constexpr ptrdiff_t oSpellCooldown{ 0x78 };
    constexpr ptrdiff_t oSpellTrueDamage{ 0x90 };
    constexpr ptrdiff_t oSpellInfo{ 0x134 };
    // from spellinfo
    constexpr ptrdiff_t oSpellData{ 0x44 };
    //from spelldata
    constexpr ptrdiff_t oSpellName{ 0x7C };

    /*                             */
    /*    UnitComponentInfo        */
    /*                             */
    constexpr ptrdiff_t oObjUnitComponentInfo{ 0x2F24 }; //int SkinName 0x4; //ASCII
    constexpr ptrdiff_t oUCIPropertiesInstance{ 0x1C }; //from UnitComponentInfo
    constexpr ptrdiff_t oUnitBaseASRatio{ 0x1D4 }; //from UCIPropertiesInstance
    constexpr ptrdiff_t oUnitBoundingRadius{ 0x454 }; //from UCIPropertiesInstance

    /*                             */
    /*        AIManager            */
    /*                             */
    constexpr ptrdiff_t oAIMTargetPos{ 0x10 };
    constexpr ptrdiff_t oAIMNavBegin{ 0x1A4 };
    constexpr ptrdiff_t oAIMNavEnd{ 0x1B0 };
    constexpr ptrdiff_t oAIMDashSpeed{ 0x1D0 };
    constexpr ptrdiff_t oAIMIsDashing{ 0x1EC };
    constexpr ptrdiff_t oAIMMoveSpeed{ 0x194 };
    constexpr ptrdiff_t oAIMIsMoving{ 0x198 };
    constexpr ptrdiff_t oAIMPassedWaypoints{ 0x19C };
    constexpr ptrdiff_t oAIMServerPos{ 0x2BC };
    constexpr ptrdiff_t oAIMVelocity{ 0x2C8 };
    //
    //std::vector<Vector> WayPoints = *(std::vector<Vector>*)((DWORD)Target->TargetData + O_AIMGR_NAVBEGIN);
    //int PassedPoints = Target->TargetData->PassedWayPoints();
    //size_t WayPointCount = WayPoints.size();
    //to get the actual target velocity
    //Vector TargetVelocityDirection = Target->TargetData->GetTargetVelocity();
    //float TargetSpeed = TargetVelocityDirection.length() * 20.f;
    //for minions its * 10.f

    /*                             */
    /*         Missile             */
    /*                             */
    constexpr ptrdiff_t oMissileSpellInfo{ 0x230 };
    constexpr ptrdiff_t oMissileTargetIndex{ 0x2E8 };
    constexpr ptrdiff_t oMissileStartPos{ 0x2A8 };
    constexpr ptrdiff_t oMissileEndPos{ 0x2B4 };
};