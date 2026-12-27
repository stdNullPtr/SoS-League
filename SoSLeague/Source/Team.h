#pragma once
#include <cstdint>
#include <string>

class Team
{
public:
    uint32_t m_teamNum{0};

    operator std::string() const
    {
        const std::string teamNumStr{std::to_string(m_teamNum)};
        if (m_teamNum == 100)
        {
            return "[Bot team(" + teamNumStr + ")]";
        }
        if (m_teamNum == 200)
        {
            return "[Top team(" + teamNumStr + ")]";
        }
        if (m_teamNum == 300)
        {
            return "[Neutral team(" + teamNumStr + ")]";
        }

        return "[Unknown team num: " + teamNumStr + ']';
    }

    friend std::ostream& operator<<(std::ostream& os, const Team& t)
    {
        os << std::string(t);
        return os;
    }
};
