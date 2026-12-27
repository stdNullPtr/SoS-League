#pragma once
#include "Offsets.h"
#include "SpellClass.h"

class SpellBook
{
public:
    static SpellClass GetSpellClassByID(const uint32_t localPLayerAddress, const uint32_t id)
    {
        return g::MEM.ReadChecked<SpellClass>(
            localPLayerAddress + offsets::oObjSpellBook + offsets::oSpellClass + (0x4 * id));
    }
};
