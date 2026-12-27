#pragma once
#include "LeagueString.h"
#include "Team.h"
#include "Vector.h"

// TODO: Should we add spellbook/buffmanager/aimanager object member here?
class GameObject
{
private:
    char pad_0000[0x20];
    uint16_t m_index; //0x0020
    char pad_0022[0x2A];
    Team m_team; //0x004C
    char pad_0050[0x1C];
    LeagueString m_name; //0x006C
    char pad_0070[0x46];
    uint32_t m_networkid; //0x00CC
    char pad_00D0[0x108];
    Vector3 m_position; //0x01D8
    char pad_01E4[0x34];
    uint32_t m_alive; //0x0218
    char pad_021C[0x40];
    uintptr_t m_pAddressHelper; //0x025C
    char pad_0260[0x10];
    bool m_visible; //0x0270
    char pad_0274[0x1B];
    uint16_t m_sourceid; //0x0290
    char pad_0294[0x8];
    float m_mana; //0x0298
    char pad_029C[0xC];
    float m_maxmana; //0x02A8
    char pad_02AC[0x5C];
    float m_ammo; //0x0308
    char pad_030C[0xC];
    float m_maxammo; //0x0318
    char pad_031C[0xB4];
    bool m_invulnerable; //0x03D0
    char pad_03D4[0x92F];
    bool m_targetable; //0x0D00
    char pad_0D04[0x89];
    int32_t m_recallstate; //0x0D8C
    char pad_0D90[0x8];
    float m_health; //0x0D98
    char pad_0D9C[0xC];
    float m_maxhealth; //0x0DA8
    char pad_0DAC[0x2C];
    float m_shield; //0x0DD8
    char pad_0DDC[0x3A0];
    float m_armorpenmod; //0x117C
    float m_magicpenmod; //0x1180
    char pad_1180[0x10];
    float m_lethality; //0x1194
    char pad_1198[0x38];
    float m_bonusatk; //0x11D0
    char pad_11D4[0xC];
    float m_bonusap; //0x11E0
    float m_bonusapmultiplier; //0x11E4
    char pad_11E4[0x64];
    float m_totalas; //0x124C
    float m_baseatk; //0x1250
    char pad_1254[0x20];
    float m_critrate; //0x1274
    float m_armor; //0x1278
    float m_bonusarmor; //0x127C
    float m_mr; //0x1280
    float m_bonusmr; //0x1284
    char pad_1288[0x8];
    float m_movespeed; //0x1290
    char pad_1294[0x4];
    float m_attackrange; //0x1298
    char pad_129C[0x854];
    float m_currentgold; //0x1AF0
    char pad_1AF4[0xC];
    float m_totalgold; //0x1B00
    char pad_1B04[0x44];
    Vector3 m_direction; //0x1B48
    char pad_1B4C[0xB94];
    uintptr_t m_pSpellBook; //0x26E8
    char pad_26EC[0x454];
    bool m_channeling; //0x2B40
    char pad_2B44[0x3E2];
    uintptr_t m_pUnitComponentInfo; //0x2F24
    char pad_2F28[0x1EC];
    LeagueString m_championname; //0x3114
    char pad_3118[0x560];
    float m_experience; //0x368C
    char pad_3690[0xC];
    int32_t m_level; //0x3694
    char pad_3698[0x24];
    int32_t m_skillpoints; //0x36BC

public:
    enum eObjectTypeFlag
    {
        Object = (1 << 0),          //0x1
        NeutralCamp = (1 << 1),     //0x2
        DeadObject = (1 << 4),      //0x10
        InvalidObject = (1 << 5),   //0x20
        AIBaseCommon = (1 << 7),    //0x80
        AttackableUnit = (1 << 9),  //0x200
        AI = (1 << 10),             //0x400
        Minion = (1 << 11),         //0x800
        Hero = (1 << 12),           //0x1000
        Turret = (1 << 13),         //0x2000
        Unknown0 = (1 << 14),       //0x4000
        Missile = (1 << 15),        //0x8000
        Unknown1 = (1 << 16),       //0x10000
        Building = (1 << 17),       //0x20000
        Unknown2 = (1 << 18),       //0x40000

        Particle = AttackableUnit | DeadObject | NeutralCamp
    };

    uint16_t GetIndex() const { return m_index; }
    Team GetTeam() const { return m_team; }
    LeagueString GetName() const { return m_name; }
    uint32_t GetNetworkID() const { return m_networkid; }
    Vector3 GetPos() const { return m_position; }
    bool IsVisible() const { return m_visible; }
    uint16_t GetSourceID() const { return m_sourceid; }
    float GetMana() const { return m_mana; }
    float GetMaxMana() const { return m_maxmana; }
    float GetAmmo() const { return m_ammo; }
    float GetMaxAmmo() const { return m_maxammo; }
    bool IsInvulnerable() const { return m_invulnerable; }
    float GetHealth() const { return m_health; }
    float GetMaxHealth() const { return m_maxhealth; }
    float GetShield() const { return m_shield; }
    float GetEffectiveHealth() const { return GetHealth() * (100.0f + GetArmor()) / 100.0f; }
    float GetArmorPenMod() const { return m_armorpenmod; }
    float GetMagicPenMod() const { return m_magicpenmod; }
    float GetLethality() const { return m_lethality; }
    float GetBonusAD() const { return m_bonusatk; }
    float GetBonusAP() const { return m_bonusap; }
    float GetTotalAP() const { return m_bonusap * (1.0f + m_bonusapmultiplier); }
    float GetBaseAD() const { return m_baseatk; }
    float GetTotalAD() const { return GetBaseAD() + GetBonusAD(); }
    float GetAADamage(const GameObject object) const { return GetTotalAD() * (100.0f / (100.0f + (object.GetArmor() - m_lethality * static_cast<float>(0.6 + 0.4 * m_level / 18)))); }
    float GetCritRate() const { return m_critrate; }
    float GetArmor() const { return m_armor; }
    float GetBonusArmor() const { return m_bonusarmor; }
    float GetMR() const { return m_mr; }
    float GetBonusMR() const { return m_bonusmr; }
    float GetMoveSpeed() const { return m_movespeed; }
    float GetAttackRange() const { return m_attackrange; }
    float GetTrueAttackRange() const { return GetBoundingRadius() + GetAttackRange(); }
    float GetCurrentGold() const { return m_currentgold; }
    float GetTotalGold() const { return m_totalgold; }
    float GetBoundingRadius() const;
    Vector3 GetDirection() const { return m_direction; }
    LeagueString GetChampionName() const { return m_championname; }
    float GetExperience() const { return m_experience; }
    int32_t GetLevel() const { return m_level; }
    int32_t GetSkillpoints() const { return m_skillpoints; }

    uintptr_t GetBaseAddress() const;
    uintptr_t GetAIManagerAddress() const;
    static bool IsObjectType(uintptr_t objAddress, int typeFlag);
    bool IsObjectType(int typeFlag) const;
    static bool IsObject(uintptr_t objAddress);
    bool IsObject() const;
    static bool IsInvalidObject(uintptr_t objAddress);
    bool IsInvalidObject() const;
    static bool IsHero(uintptr_t objAddress);
    bool IsHero() const;
    static bool IsMinion(uintptr_t objAddress);
    bool IsMinion() const;
    static bool IsTurret(uintptr_t objAddress);
    bool IsTurret() const;
    bool IsInhibitor() const;
    bool IsNexus() const;
    bool IsStructure(uintptr_t objAddress) const;
    bool IsStructure() const;
    static bool IsMissile(uintptr_t objAddress);
    bool IsMissile() const;
    bool IsTroyEnt() const;
    bool IsPlant() const;
    bool IsWard() const;
    bool IsDragon() const;
    bool IsHerald() const;
    bool IsBaron() const;
    bool IsJungle() const { return m_team.m_teamNum == 300; }
    bool IsAlive() const { return !(m_alive & 1); }
    bool IsTargetable() const { return m_targetable; }
    bool IsValidTarget(const GameObject& object) const;
    bool IsEnemyTo(const GameObject& object) const { return m_team.m_teamNum != object.m_team.m_teamNum; }
    bool IsInRange(const GameObject& object) const { return GetDistanceTo(object) < GetTrueAttackRange(); }
    bool AACanKill(const GameObject& object) const { return (object.GetHealth() + object.GetShield()) <= GetAADamage(object); }
    bool IsRecalling() const { return m_recallstate == 6; }
    bool IsTeleporting() const { return m_recallstate == 8; }
    float GetDistanceTo(const GameObject& object) const { return m_position.DistanceTo(object.m_position); }
    float GetBaseASRatio() const;
    float GetAttackSpeed() const { return m_totalas * GetBaseASRatio(); }
    float GetWindupTime() const;
    int GetAttackDelay() const;
    Vector3 GetBaseDrawPos() const;
    Vector2 GetHPBarPos() const;
};
