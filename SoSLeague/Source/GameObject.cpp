#include "GameObject.h"
#include "Orbwalker.h"

float GameObject::GetBaseASRatio() const
{
    const uintptr_t pUCIPropertiesInstance{ g::MEM.ReadChecked<uintptr_t>(m_pUnitComponentInfo + offsets::oUCIPropertiesInstance) };
    const float baseASRatio{ g::MEM.ReadChecked<float>(pUCIPropertiesInstance + offsets::oUnitBaseASRatio) };

    return baseASRatio;
}

float GameObject::GetBoundingRadius() const
{
    const uintptr_t pUCIPropertiesInstance{ g::MEM.ReadChecked<uintptr_t>(m_pUnitComponentInfo + offsets::oUCIPropertiesInstance) };
    const float boundingRadius{ g::MEM.ReadChecked<float>(pUCIPropertiesInstance + offsets::oUnitBoundingRadius) };

    if (boundingRadius > 500.0f)
        return 65.0f;
    return boundingRadius;
}

uintptr_t GameObject::GetBaseAddress() const
{
    return m_pAddressHelper - 0x254;
}

uintptr_t GameObject::GetAIManagerAddress() const
{
    const uint32_t pObj{ GetBaseAddress() };
    if (pObj == NULL)
        return false;
    const uint32_t v1{ g::MEM.ReadChecked<byte>(pObj + 0x3000) };
    const uint32_t v2{ pObj + 0x2FF8 };
    uint32_t v3{ 0 };
    const uint32_t v4{ static_cast<uint32_t>(g::MEM.ReadChecked<byte>(v2 + 0x1)) };
    uint32_t v5{ g::MEM.ReadChecked<uint32_t>(v2 + 0x4 * v1 + 0xC) };
    uint32_t v13{ v5 };
    if (v4)
    {
        uint32_t v6{ v2 + 0x4 };
        uint32_t v7{};
        do
        {
            v7 = g::MEM.ReadChecked<uint32_t>(v6);
            ++v6;
            v13 ^= ~v7;
            ++v3;
        } while (v3 < v4);
        v5 = v13;
    }
    const byte v8 = g::MEM.ReadChecked<byte>(v2 + 0x2);
    if (!v8)
        return g::MEM.ReadChecked<uint32_t>(v5 + 0x8);

    const uint32_t v9{ static_cast<uint32_t>(0x4 - v8) };
    if (v9 >= 0x4)
        return g::MEM.ReadChecked<uint32_t>(v5 + 0x8);

    byte v10{ static_cast<byte>(v9 + v2 + 0x4) };
    byte v11{};
    do
    {
        v11 = v10++;
        v13 ^= ~v11;
    } while (v9 < 0x4);
    return g::MEM.ReadChecked<uint32_t>(v13 + 0x8);
}

bool GameObject::IsObjectType(const uintptr_t objAddress, const int typeFlag)
{
    const uint32_t v2{ objAddress };
    if (v2 == NULL)
        return false;
    uint32_t v3{ 0 };
    const uint8_t v4{ g::MEM.ReadChecked<uint8_t>(v2 + 0x51) };
    uint32_t v12{ g::MEM.ReadChecked<uint32_t>(v2 + static_cast<uint32_t>(g::MEM.ReadChecked<uint8_t>(v2 + 0x58) * 0x4) + 0x5C) };
    if (v4)
    {
        uint32_t v5{ v2 + 0x54 };
        uint32_t v6{};
        do
        {
            v6 = g::MEM.ReadChecked<uint32_t>(v5);
            ++v5;
            v12 = (v12 + v3) ^ ~v6;
            ++v3;
        } while (v3 < v4);
    }
    const uint8_t v7{ g::MEM.ReadChecked<uint8_t>(v2 + 0x52) };
    if (v7)
    {
        uint32_t v8{ static_cast<uint32_t>(0x4 - v7) };
        if (v8 < 0x4)
        {
            uint8_t v9{ g::MEM.ReadChecked<uint8_t>(v2 + v8 + 0x54) };
            do
            {
                const uint8_t v10{ static_cast<uint8_t>(v9++) };
                v12 = (static_cast<uint8_t>(v12) + v8++) ^ ~v10;
            } while (v8 < 0x4);
        }
    }
    return (v12 & typeFlag) != 0;
}

bool GameObject::IsObjectType(const int typeFlag) const
{
    const uint32_t v2{ GetBaseAddress() };
    if (v2 == NULL)
        return false;
    uint32_t v3{ 0 };
    const uint8_t v4{ g::MEM.ReadChecked<uint8_t>(v2 + 0x51) };
    uint32_t v12{ g::MEM.ReadChecked<uint32_t>(v2 + static_cast<uint32_t>(g::MEM.ReadChecked<uint8_t>(v2 + 0x58) * 0x4) + 0x5C) };
    if (v4)
    {
        uint32_t v5{ v2 + 0x54 };
        uint32_t v6{};
        do
        {
            v6 = g::MEM.ReadChecked<uint32_t>(v5);
            ++v5;
            v12 = (v12 + v3) ^ ~v6;
            ++v3;
        } while (v3 < v4);
    }
    const uint8_t v7{ g::MEM.ReadChecked<uint8_t>(v2 + 0x52) };
    if (v7)
    {
        uint32_t v8{ static_cast<uint32_t>(0x4 - v7) };
        if (v8 < 0x4)
        {
            uint8_t v9{ g::MEM.ReadChecked<uint8_t>(v2 + v8 + 0x54) };
            do
            {
                const uint8_t v10{ static_cast<uint8_t>(v9++) };
                v12 = (static_cast<uint8_t>(v12) + v8++) ^ ~v10;
            } while (v8 < 0x4);
        }
    }
    return (v12 & typeFlag) != 0;
}

bool GameObject::IsObject(const uintptr_t objAddress)
{
    return IsObjectType(objAddress, eObjectTypeFlag::Object);
}

bool GameObject::IsObject() const
{
    return IsObjectType(eObjectTypeFlag::Object);
}

bool GameObject::IsInvalidObject(const uintptr_t objAddress)
{
    return IsObjectType(objAddress, eObjectTypeFlag::InvalidObject);
}

bool GameObject::IsInvalidObject() const
{
    return IsObjectType(eObjectTypeFlag::InvalidObject);
}

bool GameObject::IsHero(const uintptr_t objAddress)
{
    return IsObjectType(objAddress, eObjectTypeFlag::Hero);
}

bool GameObject::IsHero() const
{
    return IsObjectType(eObjectTypeFlag::Hero);
}

bool GameObject::IsMinion(const uintptr_t objAddress)
{
    return IsObjectType(objAddress, eObjectTypeFlag::Minion);
}

bool GameObject::IsMinion() const
{
    return IsObjectType(eObjectTypeFlag::Minion);
}

bool GameObject::IsTurret(const uintptr_t objAddress)
{
    return IsObjectType(objAddress, eObjectTypeFlag::Turret);
}

bool GameObject::IsTurret() const
{
    return IsObjectType(eObjectTypeFlag::Turret);
}

bool GameObject::IsInhibitor() const
{
    return std::string(m_name).find(xor ("Barracks_T")) != std::string::npos;
}

bool GameObject::IsNexus() const
{
    return std::string(m_name).find(xor ("HQ_T")) != std::string::npos;
}

bool GameObject::IsStructure(const uintptr_t objAddress) const
{
    return IsTurret(objAddress) || IsInhibitor() || IsNexus();
}

bool GameObject::IsStructure() const
{
    return IsTurret() || IsInhibitor() || IsNexus();
}

bool GameObject::IsMissile(const uintptr_t objAddress)
{
    return IsObjectType(objAddress, eObjectTypeFlag::Missile);
}

bool GameObject::IsMissile() const
{
    return IsObjectType(eObjectTypeFlag::Missile);
}

// NOTES: SRU_RiftHerald_Relic.troy (buff on ground)
// NOTES: SRU_Dragon_spawn_sound.troy/SRU_Dragon_death_sound.troy
// TODO: reverse league function
bool GameObject::IsTroyEnt() const
{
    return std::string(m_name).find(xor (".troy")) != std::string::npos;
}

bool GameObject::IsPlant() const
{
    return IsMinion() && IsJungle() && m_maxhealth == 1.0f;
}

// TODO: Filter from minions by health etc instead of pureley string checks
bool GameObject::IsWard() const
{
    return std::string(m_name).find(xor ("SightWard")) != std::string::npos || std::string(m_name).find(xor ("JammerDevice")) != std::string::npos || std::string(m_name) == "Ward" || std::string(m_name).find(xor ("Perks_GhostPoro_VisionRing")) != std::string::npos || std::string(m_championname).find(xor ("FiddleSticksEffigy")) != std::string::npos;
}

bool GameObject::IsDragon() const
{
    return std::string(m_name).find(xor ("SRU_Dragon_")) != std::string::npos && std::string(m_name).find(xor ("SRU_Dragon_idle")) == std::string::npos && std::string(m_name).find(xor ("SRU_Dragon_spawn")) == std::string::npos && std::string(m_name).find(xor ("SRU_Dragon_death")) == std::string::npos;
}

bool GameObject::IsHerald() const
{
    return std::string(m_name).find(xor ("SRU_RiftHerald")) != std::string::npos && std::string(m_name).find(xor ("SRU_RiftHerald_")) == std::string::npos;
}

bool GameObject::IsBaron() const
{
    return std::string(m_name).find(xor ("SRU_Baron")) != std::string::npos && std::string(m_name).find(xor ("SRU_Baron_")) == std::string::npos;
}

bool GameObject::IsValidTarget(const GameObject& object) const
{
    return IsAlive() && IsEnemyTo(object) && IsInRange(object) && IsVisible() && IsTargetable() && !IsInvulnerable();
}

float GameObject::GetWindupTime() const
{
    const auto [fst, snd]{ orb::AA_WINDUPS[std::string(m_championname)] };
    const float windupPercent{ fst };
    const float windupModifier{ snd };
    const float bWindupTime{ (1 / GetBaseASRatio()) * windupPercent };
    return 1000.0f * (bWindupTime + (((1 / GetAttackSpeed()) * windupPercent) - bWindupTime) * windupModifier);
}

int GameObject::GetAttackDelay() const
{
    return static_cast<int>(1000.0f / GetAttackSpeed());
}

Vector3 GameObject::GetBaseDrawPos() const
{
    const uint32_t v2{ GetBaseAddress() };
    if (v2 == NULL)
        return NULLVECTOR3;
    const byte v4{ g::MEM.ReadChecked<byte>(v2 + 0x3260) };
    uint32_t v5{ g::MEM.ReadChecked<uint32_t>(v2 + 0x3264 + static_cast<uint32_t>(v4 * 0x4)) }; //DecryptUnitInfoComponent
    const uint32_t v7{ g::MEM.ReadChecked<uint32_t>(v2 + 0x325C) };
    v5 ^= ~v7;

    const uint32_t a1{ g::MEM.ReadChecked<uint32_t>(v5 + 0x18) };
    const uint32_t a2{ g::MEM.ReadChecked<uint32_t>(a1 + 0x4) };
    const uint32_t a3{ g::MEM.ReadChecked<uint32_t>(a2 + 0x1C) };
    const float delta{ g::MEM.ReadChecked<float>(a3 + 0x88) };

    const Vector3 currentPos{ GetPos() };
    return Vector3(currentPos.X, currentPos.Y + delta, currentPos.Z);
}

Vector2 GameObject::GetHPBarPos() const
{
    const Vector3 baseDrawPosition{ GetBaseDrawPos() };
    const float delta{ std::abs(baseDrawPosition.Y - GetPos().Y) };
    Vector2 HPBarPos{ Vector2::WorldToScreen(baseDrawPosition) };

    const float fMaxZoom{ 2250.0f };
    const float fZoom{ g::MEM.ReadChecked<float>(g::MEM.ReadChecked<uint32_t>(g::MEM.ReadChecked<uint32_t>(g::PROC_BASE_ADDRESS + offsets::oHUDInstance) + 0xC) + 0x25C) };
    const float fZoomDelta{ fMaxZoom / fZoom };

    HPBarPos.Y = HPBarPos.Y - (g::GAME_HEIGHT * 0.00083333335f * fZoomDelta * delta);
    return Vector2(HPBarPos.X - 46, HPBarPos.Y - 24);
}