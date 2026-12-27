#pragma once
#include "Memory.h"
#include "XorStr.h"
#include <string>
#include "DrawManager.h"

/*
 * What's the best naming prefix for a global variable?
 *
 * Answer: //
 *
 * C++ jokes are the best.
 */

namespace g
{
    const std::wstring LOL_PROC_NAME{xor(L"League of Legends.exe")};
    const std::string LOL_WINDOW_NAME{xor("League of Legends (TM) Client")};
    const std::wstring LOL_WINDOW_NAME_WS{xor(L"League of Legends (TM) Client")};
    const std::string GAME_VERSION{xor("Version 10.24.345.8390 [PUBLIC]")};
    const win_raii::SafeMemory MEM{
        LOL_PROC_NAME, win_raii::SafeMemory_ReadAccess, win_raii::SafeMemory::ConstructProcessName{}
    };
    const uint32_t PROC_BASE_ADDRESS{MEM.GetModuleBaseAddress(L"").value_or(NULL)}; // TODO: error handling
    inline DrawManager DRAW_MANAGER{LOL_WINDOW_NAME};

    // set initially in main
    // TODO: these values should be in one place, they are also defined in overlay project
    inline float GAME_WIDTH{0.0f};
    inline float GAME_HEIGHT{0.0f};
};
