#pragma once
#include "Globals.h"
#include <iostream>

class LeagueString
{
private:
    char m_content[0x10];
    int m_contentLength{0};
    int m_maxContentLength{0};

public:
    int GetContentLength() const { return m_contentLength; }

    operator std::string() const
    {
        if (m_maxContentLength >= 0x10)
        {
            const uint32_t ptrAddress{
                static_cast<uint32_t>(static_cast<unsigned char>(m_content[3]) << 24 |
                    static_cast<unsigned char>(m_content[2]) << 16 |
                    static_cast<unsigned char>(m_content[1]) << 8 |
                    static_cast<unsigned char>(m_content[0]))
            };

            return g::MEM.ReadStringAddress(ptrAddress);
        }

        return m_content;
    }

    friend std::ostream& operator<<(std::ostream& os, const LeagueString& ls)
    {
        os << std::string(ls);
        return os;
    }
};
