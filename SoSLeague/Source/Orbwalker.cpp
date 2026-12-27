#include "Orbwalker.h"

bool Orbwalker::CanAttack(const int extraWindup) const
{
    return Engine::GetGameTickCount() + Engine::GetPing() / 2 >= m_lastAATick + ObjectManager::GetLocalPlayer()->GetAttackDelay() + extraWindup;
}

bool Orbwalker::CanMove(const int extraWindup, const bool disableMissileCheck = false) const
{
    if (disableMissileCheck)
        return true;

    const std::unique_ptr<GameObject> localPlayer{ ObjectManager::GetLocalPlayer() };
    const std::string localPlayerName{ std::string(localPlayer->GetChampionName()) };

    int localExtraWindup{ 0 };
    if (localPlayerName == "Rengar" /*&& (HasBuff("rengarqbase") || HasBuff("rengarqemp"))*/)
        localExtraWindup = 200;

    return Engine::GetGameTickCount() + Engine::GetPing() / 2 >= m_lastAATick + static_cast<int>(localPlayer->GetWindupTime()) + extraWindup + localExtraWindup
        || localPlayerName == "Kalista";
}

void Orbwalker::SetAATick()
{
    m_lastAATick = Engine::GetGameTickCount();
    AAReset = false;
}

void Orbwalker::SetMoveTick()
{
    m_lastMoveTick = Engine::GetGameTickCount();
}

void Orbwalker::Orbwalk(const int extraAttackWindup, const int extraMoveWindup, const bool disableMissileCheck = false)
{
    const std::unique_ptr<GameObject> localPlayer{ ObjectManager::GetLocalPlayer() };
    const std::unique_ptr<uintptr_t[]> heroes{ ObjectManager::GetHeroPointerArr() };
    for (size_t i{ 0 }; heroes[i] != ObjectManager::GetArrayTerminator(); ++i)
    {
        const std::unique_ptr<GameObject> obj{ std::make_unique<GameObject>(g::MEM.Read<GameObject>(heroes[i]).value()) };
        if (localPlayer->IsValidTarget(*obj) && Vector2::IsOnScreen(Vector2::WorldToScreen(obj->GetPos())))
            m_pTarget = std::make_unique<GameObject>(g::MEM.Read<GameObject>(heroes[i]).value());
    }

    if (CanAttack(extraAttackWindup) || AAReset)
    {
        const Vector2 previousMousePos{ Engine::GetMouseScreenPosition() };
        const Vector2 targetMousePos{ Vector2::WorldToScreen(m_pTarget->GetPos()) };
        InputHandler::MoveMouseSmooth(targetMousePos.X, targetMousePos.Y);
        InputHandler::PressRightMouseButton();
        SetAATick();
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
        InputHandler::MoveMouseSmooth(previousMousePos.X, previousMousePos.Y);
    }
    else if (CanMove(extraMoveWindup, disableMissileCheck))
    {
        InputHandler::PressRightMouseButton();
        SetMoveTick();
    }
}