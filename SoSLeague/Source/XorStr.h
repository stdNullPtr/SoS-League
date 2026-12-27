#pragma once
#include <cstddef>
#include <cstdint>
#include <type_traits>

// Compile-time string obfuscation. xor("text") stores the literal encoded in the binary
// and decodes a temporary copy when it is converted to a character pointer.
// The decoded pointer is only valid until the end of the full expression.
namespace xorstr
{
    constexpr std::uint32_t MakeSeed(const char* text, const std::uint32_t salt)
    {
        std::uint32_t seed{ 2166136261u ^ salt };
        while (*text != '\0')
        {
            seed = (seed ^ static_cast<std::uint32_t>(*text)) * 16777619u;
            ++text;
        }
        return seed;
    }

    template <typename CharT, std::size_t Length, std::uint32_t Seed>
    class EncodedString
    {
    private:
        CharT m_data[Length]{};
        bool m_encoded{ true };

        static constexpr CharT KeyAt(const std::size_t position)
        {
            std::uint32_t state{ Seed + static_cast<std::uint32_t>(position) * 2654435769u };
            state ^= state >> 15;
            state *= 2246822519u;
            state ^= state >> 13;
            return static_cast<CharT>((state & 0x7Eu) | 0x1u);
        }

    public:
        constexpr explicit EncodedString(const CharT (&text)[Length])
        {
            for (std::size_t i{ 0 }; i < Length; ++i)
                m_data[i] = static_cast<CharT>(text[i] ^ KeyAt(i));
        }

        operator CharT*()
        {
            if (m_encoded)
            {
                for (std::size_t i{ 0 }; i < Length; ++i)
                    m_data[i] = static_cast<CharT>(m_data[i] ^ KeyAt(i));
                m_encoded = false;
            }
            return m_data;
        }
    };
}

#define xor(str) \
    ([] \
    { \
        constexpr static ::xorstr::EncodedString< \
            std::remove_const_t<std::remove_reference_t<decltype((str)[0])>>, \
            sizeof(str) / sizeof((str)[0]), \
            ::xorstr::MakeSeed(__TIME__, __LINE__)> encoded{ str }; \
        return encoded; \
    }())
