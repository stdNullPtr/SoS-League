#pragma once
#include "GameObject.h"
#include "Globals.h"
#include "InputHandler.h"
#include "ObjectManager.h"
#include "Offsets.h"
#include "Vector.h"

/* Just storing a small timehack because I'm lazy
    auto STARTTIMEHACK = std::chrono::steady_clock::now();
    auto ENDTIMEHACK = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - STARTTIMEHACK);
    cout << xor ("Elapsed MS: ") << dec << ENDTIMEHACK.count() << '\n';
*/

class Engine
{
public:
    static std::string GetGameVersion()
    {
        return g::MEM.ReadStringAddress(g::PROC_BASE_ADDRESS + offsets::oGameVersion);
    }

    static float GetGameTime()
    {
        return g::MEM.ReadChecked<float>(g::PROC_BASE_ADDRESS + offsets::oGameTime);
    }

    static int GetGameTickCount()
    {
        return static_cast<int>(g::MEM.ReadChecked<float>(g::PROC_BASE_ADDRESS + offsets::oGameTime) * 1000.0f);
    }

    static int GetPing()
    {
        const uintptr_t pHUDOverlay{ g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oHUDOverlay) };
        const uintptr_t pHUDOverlayInformation{ g::MEM.ReadChecked<uintptr_t>(pHUDOverlay + offsets::oHUDOverlayInformation) };

        const unsigned short pingMS1{ g::MEM.ReadChecked<unsigned short>(pHUDOverlayInformation + 0x60) };
        const unsigned short enableCheck1{ g::MEM.ReadChecked<unsigned short>(pHUDOverlayInformation + 0x64) };
        const unsigned short pingMS2{ g::MEM.ReadChecked<unsigned short>(g::MEM.ReadChecked<uintptr_t>(pHUDOverlay + offsets::oHUDOverlayInformation + 0x4) + 0x20) };
        const unsigned short enableCheck2{ g::MEM.ReadChecked<unsigned short>(g::MEM.ReadChecked<uintptr_t>(pHUDOverlay + offsets::oHUDOverlayInformation + 0x4) + 0x24) };

        int pingMS{ 0 };
        if (enableCheck1 == 0u || enableCheck1 == 1u)
            pingMS = pingMS1;
        else if (enableCheck2 == 0u || enableCheck2 == 1u)
            pingMS = pingMS2;
        return pingMS;
    }

    static int GetFPS()
    {
        const uintptr_t pHUDOverlay{ g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oHUDOverlay) };
        const uintptr_t pHUDOverlayInformation{ g::MEM.ReadChecked<uintptr_t>(pHUDOverlay + offsets::oHUDOverlayInformation) };

        return g::MEM.ReadChecked<int>(pHUDOverlayInformation + offsets::oHUDOverlayFPS);
    }

    static bool GameStarted()
    {
        return GetGameTime() > 1.0f;
    }

    /*
    static bool GameFinished()
    {
        //If Nexus HP <= 0.0f
    }
    */

    // TODO: Implement winapi version of foregrounded window checks
    /*
     *static bool IsGameBackgrounded()
    {

    }
    */

    static bool IsChatBoxOpen()
    {
        const uintptr_t pChatClient{ g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oChatClientPtr) };
        const uintptr_t pChatBox{ g::MEM.ReadChecked<uintptr_t>(pChatClient + offsets::oChatBoxPtr) };

        return g::MEM.ReadChecked<bool>(pChatBox + offsets::oChatBoxOpen);
    }

    static bool IsChatBoxActive()
    {
        const uintptr_t pChatClient{ g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oChatClientPtr) };
        const uintptr_t pChatBox{ g::MEM.ReadChecked<uintptr_t>(pChatClient + offsets::oChatBoxPtr) };

        return g::MEM.ReadChecked<bool>(pChatBox + offsets::oChatBoxActive);
    }

    static void ActivateChat()
    {
        const uintptr_t pChatClient{ g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oChatClientPtr) };
        const uintptr_t pChatBox{ g::MEM.ReadChecked<uintptr_t>(pChatClient + offsets::oChatBoxPtr) };

        const Vector2 chatBoxTopLeft{ g::MEM.ReadChecked<Vector2>(pChatBox + offsets::oChatBoxTopLeft) };
        const Vector2 chatBoxBottomRight{ g::MEM.ReadChecked<Vector2>(pChatBox + offsets::oChatBoxBottomRight) };
        const Vector2 chatBoxCenter{ ((chatBoxTopLeft.X + chatBoxBottomRight.X) / 2), ((chatBoxTopLeft.Y + chatBoxBottomRight.Y) / 2) };

        const Vector2 previousMousePos{ GetMouseScreenPosition() };
        const Vector2 movePos{ chatBoxCenter };

        InputHandler::MoveMouseSmooth(movePos.X, movePos.Y);
        InputHandler::PressLeftMouseButton();
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
        InputHandler::MoveMouseSmooth(previousMousePos.X, previousMousePos.Y);
    }

    // Pressing F9 detaches mouse from the game window allowing you to go between monitors freely
    static bool IsMouseAttachedToGame()
    {
        const uintptr_t pHUDInstance{ g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oHUDInstance) };
        const uintptr_t pHUDInputLogic{ g::MEM.ReadChecked<uintptr_t>(pHUDInstance + offsets::oHUDInputLogic) };

        return g::MEM.ReadChecked<bool>(pHUDInputLogic + offsets::oMouseAttachedToGame);
    }

    static Vector2 GetMouseScreenPosition()
    {
        const uintptr_t pHUDInstance{ g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oHUDInstance) };
        const uintptr_t pHUDInputLogic{ g::MEM.ReadChecked<uintptr_t>(pHUDInstance + offsets::oHUDInputLogic) };

        // This method loses the floating point precision that 3D position has
        return Vector2(g::MEM.ReadChecked<int>(pHUDInputLogic + offsets::oMouseScreenPos), g::MEM.ReadChecked<int>(pHUDInputLogic + offsets::oMouseScreenPos + 0x4));
    }

    static Vector3 GetMouseWorldPosition()
    {
        const uintptr_t pHUDInstance{ g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oHUDInstance) };
        const uintptr_t pHUDInformation{ g::MEM.ReadChecked<uintptr_t>(pHUDInstance + offsets::oHUDInformation) };

        return g::MEM.ReadChecked<Vector3>(pHUDInformation + offsets::oMouseWorldPos);
    }

    static Vector3 GetLastClickPosition()
    {
        const uintptr_t pHUDInstance{ g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oHUDInstance) };
        const uintptr_t pHUDInformation{ g::MEM.ReadChecked<uintptr_t>(pHUDInstance + offsets::oHUDInformation) };

        return g::MEM.ReadChecked<Vector3>(pHUDInformation + offsets::oLastClickPos);
    }

    static uint16_t GetUnderMouseObjectIndex()
    {
        const uintptr_t pHUDInstance{ g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oHUDInstance) };
        const uintptr_t pHUDInformation{ g::MEM.ReadChecked<uintptr_t>(pHUDInstance + offsets::oHUDInformation) };

        return g::MEM.ReadChecked<uint16_t>(pHUDInformation + offsets::oObjUnderMouse);
    }

    static uint16_t GetSelectedObjectIndex()
    {
        const uintptr_t pHUDInstance{ g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oHUDInstance) };
        const uintptr_t pHUDSelectLogic{ g::MEM.ReadChecked<uintptr_t>(pHUDInstance + offsets::oHUDSelectLogic) };

        return g::MEM.ReadChecked<uint16_t>(pHUDSelectLogic + offsets::oSelectedObjectIndex);
    }

    static void MoveTo(const Vector3 pos) {
        const Vector2 previousMousePos{ GetMouseScreenPosition() };
        const Vector2 movePos{ Vector2::WorldToScreen(pos) };

        InputHandler::MoveMouseSmooth(movePos.X, movePos.Y);
        InputHandler::PressRightMouseButton();
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
        InputHandler::MoveMouseSmooth(previousMousePos.X, previousMousePos.Y);
    }

    static void AttackTarget(const GameObject& target) {
        const Vector2 previousMousePos{ GetMouseScreenPosition() };
        const Vector2 targetMousePos{ Vector2::WorldToScreen(target.GetPos()) };
        InputHandler::MoveMouseSmooth(targetMousePos.X, targetMousePos.Y);
        InputHandler::PressRightMouseButton();
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
        InputHandler::MoveMouseSmooth(previousMousePos.X, previousMousePos.Y);
    }

    static void SelfCastSpell(const uint32_t id) {
        const std::unique_ptr<GameObject> localPlayer{ ObjectManager::GetLocalPlayer() };
        const Vector2 previousMousePos{ GetMouseScreenPosition() };
        const Vector2 targetMousePos{ Vector2::WorldToScreen(localPlayer->GetPos()) };
        InputHandler::MoveMouseSmooth(targetMousePos.X, targetMousePos.Y);
        switch (id) {
        case 0:
            InputHandler::PressKey(scan_codes::KEYBOARD_Q);
            break;
        case 1:
            InputHandler::PressKey(scan_codes::KEYBOARD_W);
            break;
        case 2:
            InputHandler::PressKey(scan_codes::KEYBOARD_E);
            break;
        case 3:
            InputHandler::PressKey(scan_codes::KEYBOARD_R);
            break;
        case 4:
            InputHandler::PressKey(scan_codes::KEYBOARD_D);
            break;
        case 5:
            InputHandler::PressKey(scan_codes::KEYBOARD_F);
            break;
        default:
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
        InputHandler::MoveMouseSmooth(previousMousePos.X, previousMousePos.Y);
    }

    static void CastSpellPos(const uint32_t id, const Vector3 castPos) {
        const Vector2 previousMousePos{ GetMouseScreenPosition() };
        const Vector2 targetMousePos{ Vector2::WorldToScreen(castPos) };
        InputHandler::MoveMouseSmooth(targetMousePos.X, targetMousePos.Y);
        switch (id) {
        case 0:
            InputHandler::PressKey(scan_codes::KEYBOARD_Q);
            break;
        case 1:
            InputHandler::PressKey(scan_codes::KEYBOARD_W);
            break;
        case 2:
            InputHandler::PressKey(scan_codes::KEYBOARD_E);
            break;
        case 3:
            InputHandler::PressKey(scan_codes::KEYBOARD_R);
            break;
        case 4:
            InputHandler::PressKey(scan_codes::KEYBOARD_D);
            break;
        case 5:
            InputHandler::PressKey(scan_codes::KEYBOARD_F);
            break;
        default:
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
        InputHandler::MoveMouseSmooth(previousMousePos.X, previousMousePos.Y);
    }

    static void CastSpellTargeted(const uint32_t id, const GameObject& target)
    {
        const Vector2 previousMousePos{ GetMouseScreenPosition() };
        const Vector2 targetMousePos{ Vector2::WorldToScreen(target.GetPos()) };
        InputHandler::MoveMouseSmooth(targetMousePos.X, targetMousePos.Y);
        switch (id) {
        case 0:
            InputHandler::PressKey(scan_codes::KEYBOARD_Q);
            break;
        case 1:
            InputHandler::PressKey(scan_codes::KEYBOARD_W);
            break;
        case 2:
            InputHandler::PressKey(scan_codes::KEYBOARD_E);
            break;
        case 3:
            InputHandler::PressKey(scan_codes::KEYBOARD_R);
            break;
        case 4:
            InputHandler::PressKey(scan_codes::KEYBOARD_D);
            break;
        case 5:
            InputHandler::PressKey(scan_codes::KEYBOARD_F);
            break;
        default:
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
        InputHandler::MoveMouseSmooth(previousMousePos.X, previousMousePos.Y);
    }
};
