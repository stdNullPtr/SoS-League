#pragma once
#include "Offsets.h"
#include "Engine.h"

class SpellClass
{
public:
    enum eSpellSlot
    {
        Q = 0,
        W = 1,
        E = 2,
        R = 3,
        D = 4,
        F = 5,
        Item1 = 6,
        Item2 = 7,
        Item3 = 8,
        Item4 = 9,
        Item5 = 10,
        Item6 = 11,
        Trinket = 12,
        Recall = 13
    };

    std::string GetSpellName() const
    {
        return g::MEM.ReadStringPtr(GetSpellData() + offsets::oSpellName);
    }

    bool IsReady() const
    {
        return GetLevel() >= 1 && Engine::GetGameTime() >= GetReadyTime();
    }

    uint32_t GetLevel() const
    {
        return g::MEM.ReadChecked<uint32_t>(m_currentSpell + offsets::oSpellLevel);
    }

    float GetReadyTime() const
    {
        return g::MEM.ReadChecked<float>(m_currentSpell + offsets::oSpellReadyTime);
    }

    uint32_t GetSpellCharges() const
    {
        return g::MEM.ReadChecked<uint32_t>(m_currentSpell + offsets::oSpellCharges);
    }

    float GetCooldown() const
    {
        return g::MEM.ReadChecked<float>(m_currentSpell + offsets::oSpellCooldown);
    }

    float GetTrueDamage() const
    {
        return g::MEM.ReadChecked<float>(m_currentSpell + offsets::oSpellTrueDamage);
    }

    uint32_t GetSpellInfo() const
    {
        return g::MEM.ReadChecked<uint32_t>(m_currentSpell + offsets::oSpellInfo);
    }

    uint32_t GetSpellData() const
    {
        return g::MEM.ReadChecked<uint32_t>(GetSpellInfo() + offsets::oSpellData);
    }
private:
    uint32_t m_currentSpell;
};
