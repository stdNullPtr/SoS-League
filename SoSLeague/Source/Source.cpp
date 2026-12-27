#include "Engine.h"
#include "GameObject.h"
#include "Globals.h"
#include "Memory.h"
#include "ObjectManager.h"
#include "Orbwalker.h"
#include "SpellClass.h"
#include "SpellBook.h"
#include "XorStr.h"
#include "Vector.h"
#include <iostream>
#include <thread>
#include "DrawManager.h"

using std::cout;
using std::wcout;
using std::uppercase;
using std::hex;
using std::dec;
using std::string;

void Cls(short fromLine);

void ShowConsoleCursor(bool showFlag);

// TODO: not using atomic, for performance gain, is this the best solution?
// TODO: not accounting for unsealed spellbook changes
// TODO: check IsReady()
void StartAutoSmiteWatcher(uintptr_t& pMonsterObj, const bool& terminate);

void ShowAsciiArt();

// TODO: all global objects should be set here
void SetGlobals();

void InitDraw(const bool& terminate);

void StartAutoSmiteRoutine(const bool& terminate);

// TODO: league window checks
int main()
{
    try
    {
        ShowConsoleCursor(false);

        const uint32_t baseAddress{ g::PROC_BASE_ADDRESS };
        if (!baseAddress)
            return EXIT_FAILURE;

        ShowAsciiArt();
        cout << xor ("[*] Starting...\n");
        wcout << xor ("[*] Found ") << g::LOL_PROC_NAME << "!\n";
        cout << xor ("    Base Address: 0x") << uppercase << hex << baseAddress << "\n\n";

        if (Engine::GetGameVersion() != g::GAME_VERSION)
        {
            std::cerr << xor ("[-] Game version differs, run an offset update!\n");
            std::cerr << xor ("    Actual: ") << Engine::GetGameVersion() << '\n';
            std::cerr << xor ("    Expected: ") << g::GAME_VERSION << '\n';

            return EXIT_FAILURE;
        }

        cout << xor ("[*] Waiting for game to start...\n");
        while (!Engine::GameStarted())
        {
            std::cerr << xor ("[-] Failed to find an active game... Checking again in 3s\n");
            std::this_thread::sleep_for(std::chrono::seconds(3));
            Cls(17);
        }
        cout << xor ("[*] Game has begun, have fun!\n\n");

        SetGlobals();

        bool terminate{ false };
        // TODO: implement RAII
        std::thread drawThread(InitDraw, std::cref(terminate));
        std::thread findEpicMonsterThread(StartAutoSmiteRoutine, std::cref(terminate));

        // FOR TESTING: GameObjectManager looping and sorting
        /*
        std::vector<GameObject> allObjects{};
        std::vector<GameObject> heroObjects{};
        std::vector<GameObject> minionObjects{};
        std::vector<GameObject> turretObjects{};
        std::vector<GameObject> inhibitorObjects{};
        std::vector<GameObject> nexusObjects{};
        std::vector<GameObject> wardObjects{};
        for (uintptr_t i = ObjectManager::GetFirstObjectAddress(); i; i = ObjectManager::GetNextObjectAddress(i))
        {
            const uintptr_t pObj{ g::MEM.ReadChecked<uintptr_t>(i) };
            auto obj{ std::make_unique<std::optional<GameObject>>(g::MEM.Read<GameObject>(pObj)) };

            if (obj->has_value())
            {
                //cout << hex << i << " | " << obj->value().GetName() << " | pObj: " << obj->value().GetBaseAddress() << '\n';
                allObjects.push_back(obj->value());
                if (GameObject::IsHero(pObj))
                    heroObjects.push_back(obj->value());
                if (GameObject::IsMinion(pObj))
                    minionObjects.push_back(obj->value());
                if (GameObject::IsTurret(pObj))
                    turretObjects.push_back(obj->value());
                if (obj->value().IsInhibitor())
                    inhibitorObjects.push_back(obj->value());
                if (obj->value().IsNexus())
                    nexusObjects.push_back(obj->value());
                if (obj->value().IsWard())
                    wardObjects.push_back(obj->value());
            }
        }
        */

        // FOR TESTING: Orbwalker loop to click at mouse pos
        /*
        Orbwalker orbwalker;
        while (true)
        {
            const std::unique_ptr<GameObject> localPlayer{ ObjectManager::GetLocalPlayer() };
            const std::string localPlayerName{ std::string(localPlayer->GetChampionName()) };

            while (GetAsyncKeyState(VK_SPACE) && !Engine::IsChatBoxOpen())
            {
                orbwalker.Orbwalk(0, 0, false);

                if (localPlayerName == "Vayne" && GetAsyncKeyState(VK_Q))
                {
                    orbwalker.AAReset = true;
                    //TODO: AIManager check if tumbling instead of static delay
                    const int tumbleMaxDelay{ 333 };
                    std::this_thread::sleep_for(std::chrono::milliseconds(tumbleMaxDelay));
                    orbwalker.Orbwalk(0, 0, false);
                }
            }
        }
        */

        // FOR TESTING: Orbwalker timing testings
        /*
        while(true)
        {
            cout << dec << "GameTick: " << Engine::GetGameTickCount() << " | Ping: " << Engine::GetPing() << " | AttackDelay: " << ObjectManager::GetLocalPlayer()->GetAttackDelay() << " | Windup Time: " << ObjectManager::GetLocalPlayer()->GetWindupTime() << "\n";
            cout << '\n';

            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
        */

        while (!GetAsyncKeyState(VK_INSERT))
        {
            Cls(19);

            const std::unique_ptr<GameObject> localPlayer{ ObjectManager::GetLocalPlayer() };

            cout << dec << xor ("Ping: ") << Engine::GetPing() << '\n';
            cout << xor ("Player name: ") << localPlayer->GetName() << '\n';
            cout << xor ("My coords: ") << localPlayer->GetPos() << "\n\n";

            const std::unique_ptr<uintptr_t[]> minions{ ObjectManager::GetMinionPointerArr() };
            for (size_t i{ 0 }; minions[i] != ObjectManager::GetArrayTerminator(); ++i)
            {
                const std::unique_ptr<GameObject> obj{ std::make_unique<GameObject>(g::MEM.Read<GameObject>(minions[i]).value()) };
                //cout << obj->GetName() << ' ';
                //cout << dec << obj->GetHealth() << ' ';
                //cout << obj->GetTeam() << ' ';
                //cout << obj->GetPos() << '\n';
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        terminate = true;
        findEpicMonsterThread.join();
        drawThread.join();
    }
    catch (const std::system_error& se)
    {
        std::cerr << se.what();
    }
    catch (const std::runtime_error& re)
    {
        std::cerr << re.what();
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what();
    }

    return EXIT_SUCCESS;
}

void Cls(const short fromLine)
{
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), COORD{ 0, fromLine });
    cout << std::string(10000, ' ');
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), COORD{ 0, fromLine });
}

void ShowConsoleCursor(const bool showFlag)
{
    const HANDLE out{ GetStdHandle(STD_OUTPUT_HANDLE) };

    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = showFlag;
    SetConsoleCursorInfo(out, &cursorInfo);
}

void StartAutoSmiteWatcher(uintptr_t& pMonsterObj, const bool& terminate)
{
    std::unique_ptr<GameObject> localPlayer{ ObjectManager::GetLocalPlayer() };

    const float smiteRange{ 625.0f + localPlayer->GetBoundingRadius() };
    const SpellClass dSpell{ SpellBook::GetSpellClassByID(ObjectManager::GetLocalPlayerAddress(), SpellClass::eSpellSlot::D) };
    const SpellClass fSpell{ SpellBook::GetSpellClassByID(ObjectManager::GetLocalPlayerAddress(), SpellClass::eSpellSlot::F) };
    SpellClass smite{};
    uint32_t key;

    if (dSpell.GetSpellName().find(xor ("Smite")) != std::string::npos)
    {
        smite = dSpell;
        key = SpellClass::eSpellSlot::D;
    }
    else if (fSpell.GetSpellName().find(xor ("Smite")) != std::string::npos)
    {
        smite = fSpell;
        key = SpellClass::eSpellSlot::F;
    }
    else
        return;

    while (!terminate)
    {
        if (pMonsterObj)
        {
            // not checking return type for maximum performance - should be always set correctly from caller
            const std::unique_ptr<GameObject> monster{ std::make_unique<GameObject>(g::MEM.Read<GameObject>(pMonsterObj).value()) };

            if (monster->GetHealth() <= smite.GetTrueDamage() && monster->GetPos().DistanceTo(localPlayer->GetPos()) < smiteRange)
            {
                if (key == SpellClass::eSpellSlot::D)
                    Engine::CastSpellTargeted(4, *monster);
                if (key == SpellClass::eSpellSlot::F)
                    Engine::CastSpellTargeted(5, *monster);
                std::this_thread::sleep_for(std::chrono::seconds(10));
            }
            std::this_thread::sleep_for(std::chrono::microseconds(100));
        }
        else
        {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

        localPlayer = ObjectManager::GetLocalPlayer();
    }
}

void ShowAsciiArt()
{
    cout << xor (
        "    /$$$$$$             /$$$$$$        /$$                                                        \n"
        "   /$$__  $$           /$$__  $$      | $$                                                        \n"
        "  | $$  \\__/  /$$$$$$ | $$  \\__/      | $$        /$$$$$$   /$$$$$$   /$$$$$$  /$$   /$$  /$$$$$$ \n"
        "  |  $$$$$$  /$$__  $$|  $$$$$$       | $$       /$$__  $$ |____  $$ /$$__  $$| $$  | $$ /$$__  $$\n"
        "   \\____  $$| $$  \\ $$ \\____  $$      | $$      | $$$$$$$$  /$$$$$$$| $$  \\ $$| $$  | $$| $$$$$$$$\n"
        "   /$$  \\ $$| $$  | $$ /$$  \\ $$      | $$      | $$_____/ /$$__  $$| $$  | $$| $$  | $$| $$_____/\n"
        "  |  $$$$$$/|  $$$$$$/|  $$$$$$/      | $$$$$$$$|  $$$$$$$|  $$$$$$$|  $$$$$$$|  $$$$$$/|  $$$$$$$\n"
        "   \\______/  \\______/  \\______/       |________/ \\_______/ \\_______/ \\____  $$ \\______/  \\_______/\n"
        "                                                                     /$$  \\ $$                    \n"
        "                                                                    |  $$$$$$/                    \n"
        "                                                                     \\______/                     \n"
        "\n");
}

void SetGlobals()
{
    RECT leagueWindowRect{};
    const HWND windowHandle(FindWindowW(nullptr, g::LOL_WINDOW_NAME_WS.c_str()));
    GetWindowRect(windowHandle, &leagueWindowRect);
    g::GAME_WIDTH = static_cast<float>(leagueWindowRect.right - leagueWindowRect.left);
    g::GAME_HEIGHT = static_cast<float>(leagueWindowRect.bottom - leagueWindowRect.top);
}

void InitDraw(const bool& terminate)
{
    // FOR TESTING
    //XMFLOAT2 posT1{ 300.0f, 300.0f };
    //XMFLOAT2 posT3{ posT1.x - 200.0f, 500.0f };
    //XMFLOAT2 posT2{ posT1.x + 200.0f, 500.0f };

    //XMFLOAT2 posB1{ 500.0f, 500.0f };
    //XMFLOAT2 posB2{ 500.0f + 100.0f, 500.0f };
    //XMFLOAT2 posB3{ 500.0f + 100.0f, 500.0f + 100.0f };
    //XMFLOAT2 posB4{ 500.0f, 500.0f + 100.0f };

    //draw.SetCallback([&]
    //    {
    //        draw.DrawTriangle(posT1, posT2, posT3);
    //        draw.DrawBorderBox(posB1, posB2, posB3, posB4);
    //    });

    g::DRAW_MANAGER.SetCallback([&]
    {
        // 1 read per frame
        const DirectX::XMMATRIX viewMatrix{ g::MEM.Read<DirectX::XMMATRIX>(g::MEM.GetModuleBaseAddress(L"").value() + offsets::oViewMatrix).value() };
        const std::unique_ptr<GameObject> localPlayer{ ObjectManager::GetLocalPlayer() };
        const Vector3 localPlayerPos{ localPlayer->GetPos() };
        const D3DXCOLOR CYAN(0.0f, 1.0f, 1.0f, 1.0f);

        // Drawing AA range on local player
        if (localPlayer->IsAlive() && Vector2::IsOnScreen(Vector2::WorldToScreen(localPlayerPos)))
        {
            const float aaRange{ localPlayer->GetTrueAttackRange() };
            constexpr int pointsCount{ 32 };
            // +1 because we connect last one to first
            XMFLOAT2 points[pointsCount + 1];
            for (int i{ 0 }; i <= pointsCount; i++)
            {
                const float angle{ (static_cast<float>(i) / pointsCount) * 360.f };
                const Vector2 m{ Vector2::CoordinatesAtAngle(angle, aaRange) };
                Vector3 locAlpha{ localPlayerPos };
                locAlpha.X += m.X;
                locAlpha.Z += m.Y;
                const Vector2 screenLoc{ Vector2::WorldToScreen(locAlpha, viewMatrix) };

                points[i] = { screenLoc.X, screenLoc.Y };
            }
            // +1 because we connect last one to first
            g::DRAW_MANAGER.DrawLines(points, pointsCount + 1, CYAN);
        }

        /* // THIS IS CAUSING CRASHES (Look below for specific line) WORKS SOME GAMES AND NOT OTHERS??
           // Will reimplement later Since I now figured out both turret types :) low priority

        // Drawing AA range on turret and coloring based on danger
        const std::unique_ptr<uintptr_t[]> turrets{ ObjectManager::GetTurretPointerArr() };
        for (size_t i{ 0 }; turrets[i] != ObjectManager::GetArrayTerminator(); ++i)
        {
            // THIS IS CAUSING THE CRASHES
            const std::unique_ptr<GameObject> turret{ std::make_unique<GameObject>(g::MEM.Read<GameObject>(turrets[i]).value()) };
            const Vector3 turretPos{ turret->GetPos() };

            // TODO: GetHealth Cant read IsAlive from object because we are using the wrong turret type. Works for now but will fix later for entire project
            if (turret->GetHealth() > 0.0f && Vector2::IsNearScreen(Vector2::WorldToScreen(turretPos)))
            {
                // TODO: Bounding radius + turret atk range. Cant read from object because we are using the wrong turret type. Works for now but will fix later for entire project
                float aaRange{ 125.0f + 750.0f };
                if (std::string(turret->GetName()).find("Shrine") != std::string::npos)
                    aaRange = 700.0f + 750.0f;

                constexpr int pointsCount{ 32 };
                XMFLOAT2 points[pointsCount + 1];
                for (int i{ 0 }; i <= pointsCount; i++)
                {
                    const float angle{ (static_cast<float>(i) / pointsCount) * 360.f };
                    const Vector2 m{ Vector2::CoordinatesAtAngle(angle, aaRange) };
                    Vector3 locAlpha{ turretPos };
                    locAlpha.X += m.X;
                    locAlpha.Z += m.Y;
                    const Vector2 screenLoc{ Vector2::WorldToScreen(locAlpha, viewMatrix) };

                    points[i] = { screenLoc.X, screenLoc.Y };
                }

                // TODO: Add red indicator for having turret aggro. Get turrets current target?
                if (localPlayer->GetTeam().m_teamNum != turret->GetTeam().m_teamNum && localPlayerPos.DistanceTo(turretPos) < aaRange)
                    g::DRAW_MANAGER.DrawLines(points, pointsCount + 1, D3DXCOLOR(1.0f, 1.0f, 0.0f, 1.0f));
                else
                    g::DRAW_MANAGER.DrawLines(points, pointsCount + 1);
            }
        }
        */
    });

    g::DRAW_MANAGER.InitOverlay(terminate);
}

void StartAutoSmiteRoutine(const bool& terminate)
{
    uintptr_t pDragonObj{ 0x0 };
    uintptr_t pBaronObj{ 0x0 };
    uintptr_t pHeraldObj{ 0x0 };

    std::thread smiteDragonThread(StartAutoSmiteWatcher, std::ref(pDragonObj), std::cref(terminate));
    std::thread smiteBaronThread(StartAutoSmiteWatcher, std::ref(pBaronObj), std::cref(terminate));
    std::thread smiteHeraldThread(StartAutoSmiteWatcher, std::ref(pHeraldObj), std::cref(terminate));

    while (!terminate)
    {
        bool dragonFound{ false };
        bool baronFound{ false };
        bool heraldFound{ false };

        const std::unique_ptr<uintptr_t[]> minions{ ObjectManager::GetMinionPointerArr() };
        for (size_t i{ 0 }; minions[i] != ObjectManager::GetArrayTerminator(); ++i)
        {
            const std::unique_ptr<GameObject> obj{ std::make_unique<GameObject>(g::MEM.Read<GameObject>(minions[i]).value()) };
            if (obj->IsDragon())
            {
                pDragonObj = minions[i];
                dragonFound = true;
            }
            else if (obj->IsBaron())
            {
                pBaronObj = minions[i];
                baronFound = true;
            }
            else if (obj->IsHerald())
            {
                pHeraldObj = minions[i];
                heraldFound = true;
            }
        }

        if (!dragonFound)
        {
            pDragonObj = 0x0;
        }
        if (!baronFound)
        {
            pBaronObj = 0x0;
        }
        if (!heraldFound)
        {
            pHeraldObj = 0x0;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }

    smiteDragonThread.join();
    smiteBaronThread.join();
    smiteHeraldThread.join();
}