#pragma once
#include "GameObject.h"
#include "Globals.h"
#include <cstdint>

class ObjectManager
{
private:
    static constexpr uint32_t m_arrayTerminator{0x0};
    static std::unique_ptr<uintptr_t[]> GetObjectArr(uintptr_t address);
public:
    static uintptr_t GetLocalPlayerAddress();
    static std::unique_ptr<GameObject> GetLocalPlayer();

    static uintptr_t GetFirstObjectAddress();
    static std::unique_ptr<GameObject> GetFirstObject();
    static uintptr_t GetNextObjectAddress(uintptr_t curAddress);
    static std::unique_ptr<GameObject> GetNextObject(uintptr_t objAddress);

    static uint16_t GetHighestIndex();
    static std::unique_ptr<GameObject> GetObjectByIndex(uint16_t index);

    static std::unique_ptr<uintptr_t[]> GetHeroPointerArr();
    static std::unique_ptr<uintptr_t[]> GetMinionPointerArr();
    static std::unique_ptr<uintptr_t[]> GetTurretPointerArr();
    static std::unique_ptr<uintptr_t[]> GetInhibitorPointerArr();

    static uint32_t GetArrayTerminator();
};
