#include "InputHandler.h"

void InputHandler::PressKey(const BYTE scanCode)
{
    INPUT input{};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = 0;
    input.ki.time = 0;
    input.ki.dwExtraInfo = 0;
    input.ki.wScan = scanCode;

    input.ki.dwFlags = KEYEVENTF_SCANCODE;
    (void)SendInput(1, &input, sizeof(input));

    std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<long long>(Utils::GetRandomInteger(30, 55))));

    input.ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;
    (void)SendInput(1, &input, sizeof(input));
}

void InputHandler::PressLeftMouseButton()
{
    INPUT input{};
    input.type = INPUT_MOUSE;
    input.mi.dx = 0;
    input.mi.dy = 0;
    input.mi.mouseData = 0;
    input.mi.dwExtraInfo = 0;
    input.mi.time = 0;

    input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    (void)SendInput(1, &input, sizeof(input));

    std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<long long>(Utils::GetRandomInteger(30, 55))));

    input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
    (void)SendInput(1, &input, sizeof(input));
}

void InputHandler::PressRightMouseButton()
{
    INPUT input{};
    input.type = INPUT_MOUSE;
    input.mi.dx = 0;
    input.mi.dy = 0;
    input.mi.mouseData = 0;
    input.mi.dwExtraInfo = 0;
    input.mi.time = 0;

    input.mi.dwFlags = MOUSEEVENTF_RIGHTDOWN;
    (void)SendInput(1, &input, sizeof(input));

    std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<long long>(Utils::GetRandomInteger(30, 55))));

    input.mi.dwFlags = MOUSEEVENTF_RIGHTUP;
    (void)SendInput(1, &input, sizeof(input));
}

void InputHandler::MoveMouseSmooth(const int& endX, const int& endY)
{
    constexpr int stepCnt{333};
    int moveX{}, moveY{};

    POINT cursor{};
    (void)GetCursorPos(&cursor);

    for (int step{1}; step <= stepCnt; step++)
    {
        moveX = cursor.x + (endX - cursor.x) * step / stepCnt;
        moveY = cursor.y + (endY - cursor.y) * step / stepCnt;
        SetCursorPos(moveX, moveY);
    }
}
