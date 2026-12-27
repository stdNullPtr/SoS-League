#include "ObjectManager.h"

std::unique_ptr<uintptr_t[]> ObjectManager::GetObjectArr(uintptr_t address)
{
    const uint32_t base{g::MEM.ReadChecked<uint32_t>(address)};
    const uint32_t arraySize{g::MEM.ReadChecked<uint32_t>(base + offsets::oGOMArraySize)};
    const uint32_t arrayBase{g::MEM.ReadChecked<uint32_t>(base + 0x4)};

    // 1 past the end so we can terminate
    const uint32_t finalArrSize{arraySize * sizeof uint32_t + sizeof uint32_t};

    std::unique_ptr<uintptr_t[]> pointerArray{std::make_unique<uintptr_t[]>(finalArrSize)};
    g::MEM.ReadBytes(pointerArray.get(), arrayBase, arraySize * sizeof uint32_t);
    pointerArray[finalArrSize - 1] = m_arrayTerminator;

    return std::move(pointerArray);
}

uintptr_t ObjectManager::GetLocalPlayerAddress()
{
    return g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oLocalPlayer);
}

std::unique_ptr<GameObject> ObjectManager::GetLocalPlayer()
{
    const uintptr_t pLocalPlayer{GetLocalPlayerAddress()};
    std::unique_ptr<GameObject> localPlayer{
        std::make_unique<GameObject>(g::MEM.Read<GameObject>(pLocalPlayer).value())
    };

    if (localPlayer)
        return std::move(localPlayer);
    return nullptr;
}

uintptr_t ObjectManager::GetFirstObjectAddress()
{
    const uintptr_t pGOM{g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oGameObjectManager)};
    uintptr_t pFirstObj{g::MEM.ReadChecked<uintptr_t>(pGOM + offsets::oGOMArray)};
    const uintptr_t pLastObj{g::MEM.ReadChecked<uintptr_t>(pGOM + offsets::oGOMLastObj)};

    if (pFirstObj == pLastObj)
        return NULL;
    while (pFirstObj & 1 || !pFirstObj)
    {
        pFirstObj += 0x4;
        if (pFirstObj == pLastObj)
            return NULL;
    }

    return pFirstObj;
}

std::unique_ptr<GameObject> ObjectManager::GetFirstObject()
{
    const uintptr_t pFirstObj{GetFirstObjectAddress()};
    std::unique_ptr<GameObject> firstObject{
        std::make_unique<GameObject>(g::MEM.ReadChecked<GameObject>(g::MEM.Read<uintptr_t>(pFirstObj).value()))
    };

    if (firstObject)
        return std::move(firstObject);
    return nullptr;
}

uintptr_t ObjectManager::GetNextObjectAddress(const uintptr_t curAddress)
{
    const uintptr_t pGOM{g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oGameObjectManager)};
    const uintptr_t pFirstObj{g::MEM.ReadChecked<uintptr_t>(pGOM + offsets::oGOMArray)};
    const uintptr_t pLastObj{g::MEM.ReadChecked<uintptr_t>(pGOM + offsets::oGOMLastObj)};
    uint16_t v3{
        static_cast<uint16_t>(g::MEM.ReadChecked<uint16_t>(
            g::MEM.ReadChecked<uintptr_t>(curAddress) + offsets::oObjIndex) + 0x1)
    };
    const uint16_t v4{static_cast<uint16_t>((pLastObj - pFirstObj) >> 2)};

    if (v3 >= v4)
        return NULL;
    uintptr_t pNextObject{pFirstObj + 0x4 * v3};
    while ((g::MEM.ReadChecked<uint8_t>(pNextObject) & 1) != 0 || !g::MEM.ReadChecked<uint8_t>(pNextObject))
    {
        ++v3;
        pNextObject += 0x4;
        if (v3 >= v4)
            return NULL;
    }
    return pNextObject;
}

std::unique_ptr<GameObject> ObjectManager::GetNextObject(const uintptr_t objAddress)
{
    const uintptr_t pNextObj{GetNextObjectAddress(objAddress)};
    std::unique_ptr<GameObject> nextObject{
        std::make_unique<GameObject>(g::MEM.ReadChecked<GameObject>(g::MEM.Read<uintptr_t>(pNextObj).value()))
    };

    if (nextObject)
        return std::move(nextObject);
    return nullptr;
}

uint16_t ObjectManager::GetHighestIndex()
{
    const uintptr_t arrayPadding{750};
    const uintptr_t pGOM{g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oGameObjectManager)};
    const uint32_t arraySize{g::MEM.ReadChecked<uint32_t>(pGOM + offsets::oGOMArraySize) + arrayPadding};
    const uintptr_t pObjectArray{g::MEM.ReadChecked<uintptr_t>(pGOM + offsets::oGOMArray)};

    const uint32_t finalArrSize{arraySize * sizeof uint32_t};

    const std::unique_ptr<uintptr_t[]> objects{std::make_unique<uintptr_t[]>(finalArrSize)};
    g::MEM.ReadBytes(objects.get(), pObjectArray, finalArrSize);

    uint16_t index{static_cast<uint16_t>(arraySize * 0.75f)};
    uintptr_t pObj{objects[index]};
    while (pObj != 0x1)
        pObj = objects[++index];

    return index;
}

std::unique_ptr<GameObject> ObjectManager::GetObjectByIndex(const uint16_t index)
{
    const uint16_t highestIndex = GetHighestIndex();
    if (index > highestIndex)
        return nullptr;

    const uintptr_t pGOM{g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oGameObjectManager)};
    const uint32_t arraySize{highestIndex};
    const uintptr_t pObjectArray{g::MEM.ReadChecked<uintptr_t>(pGOM + offsets::oGOMArray)};

    const uint32_t finalArrSize{arraySize * sizeof uint32_t};

    const std::unique_ptr<uintptr_t[]> objects{std::make_unique<uintptr_t[]>(finalArrSize)};
    g::MEM.ReadBytes(objects.get(), pObjectArray, finalArrSize);

    std::unique_ptr<GameObject> object{std::make_unique<GameObject>(g::MEM.ReadChecked<GameObject>(objects[index]))};

    if (object)
        return std::move(object);
    return nullptr;
}

std::unique_ptr<uintptr_t[]> ObjectManager::GetHeroPointerArr()
{
    auto arr{GetObjectArr(g::PROC_BASE_ADDRESS + offsets::oAIHeroClient)};
    return std::move(arr);
}

std::unique_ptr<uintptr_t[]> ObjectManager::GetMinionPointerArr()
{
    auto arr{GetObjectArr(g::PROC_BASE_ADDRESS + offsets::oAIMinionClient)};
    return std::move(arr);
}

std::unique_ptr<uintptr_t[]> ObjectManager::GetTurretPointerArr()
{
    auto arr{GetObjectArr(g::PROC_BASE_ADDRESS + offsets::oAITurretClient)};
    return std::move(arr);
}

std::unique_ptr<uintptr_t[]> ObjectManager::GetInhibitorPointerArr()
{
    auto arr{GetObjectArr(g::PROC_BASE_ADDRESS + offsets::oAIInhibitorClient)};
    return std::move(arr);
}

uint32_t ObjectManager::GetArrayTerminator() { return m_arrayTerminator; }
