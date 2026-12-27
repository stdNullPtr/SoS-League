#pragma once
#include <cmath>
#include <string>
#include "Offsets.h"

#define NULLVECTOR2 Vector2(0, 0)
#define NULLVECTOR3 Vector3(0, 0, 0)
#define NULLVECTOR4 Vector4(0, 0, 0, 0)

struct Vector3
{
    float X, Y, Z;

    Vector3()
    {
        X = 0.0f;
        Y = 0.0f;
        Z = 0.0f;
    }

    Vector3(const float x, const float y, const float z)
    {
        X = x;
        Y = y;
        Z = z;
    }

    Vector3 operator +(const Vector3& A) const
    {
        return Vector3(X + A.X, Y + A.Y, Z + A.Z);
    }

    Vector3 operator +(const float A) const
    {
        return Vector3(X + A, Y + A, Z + A);
    }

    Vector3 operator *(const float A) const
    {
        return Vector3(X * A, Y * A, Z * A);
    }

    Vector3 operator *(const Vector3& A) const
    {
        return Vector3(X * A.X, Y * A.Y, Z * A.Z);
    }

    Vector3 operator -(const float A) const
    {
        return Vector3(X * A, Y * A, Z * A);
    }

    Vector3 operator -(const Vector3& A) const
    {
        return Vector3(X - A.X, Y - A.Y, Z - A.Z);
    }

    Vector3 operator /(const float A) const
    {
        return Vector3(X / A, Y / A, Z / A);
    }

    Vector3 operator /(const Vector3& A) const
    {
        return Vector3(X / A.X, Y / A.Y, Z / A.Z);
    }

    Vector3 CrossProduct(const Vector3& vec) const
    {
        return Vector3(Y * vec.Z - Z * vec.Y, Z * vec.X - X * vec.Z, X * vec.Y - Y * vec.X);
    }

    float DotProduct(const Vector3& vec) const
    {
        return X * vec.X + Y * vec.Y + Z * vec.Z;
    }

    float LengthSquared() const
    {
        return X * X + Y * Y + Z * Z;
    }

    float Length() const
    {
        return static_cast<float>(sqrt(LengthSquared()));
    }

    Vector3 PerpendicularTo() const
    {
        return Vector3(Z, Y, -X);
    }

    Vector3 Normalize()
    {
        const float length = this->Length();
        if (length != 0)
        {
            const float inv = 1.0f / length;
            X *= inv;
            Y *= inv;
            Z *= inv;
        }
        return Vector3(X, Y, Z);
    }

    float DistanceTo(const Vector3& A) const
    {
        const float out = sqrtf(powf(X - A.X, 2) + powf(Y - A.Y, 2) + powf(Z - A.Z, 2));
        return out < 0 ? out * -1 : out;
    }

    operator std::string() const
    {
        return std::string("[X: " + std::to_string(X) + " Y: " + std::to_string(Y) + " Z: " + std::to_string(Z) + "]");
    }

    friend std::ostream& operator<<(std::ostream& os, const Vector3& vec)
    {
        os << std::string(vec);
        return os;
    }
}typedef Vector3;

struct Vector4
{
    float X, Y, Z, W;

    Vector4()
    {
        X = 0.0f;
        Y = 0.0f;
        Z = 0.0f;
        W = 0.0f;
    }

    Vector4(const float x, const float y, const float z, const float w)
    {
        X = x;
        Y = y;
        Z = z;
        W = w;
    }

    Vector4 operator +(const Vector4& A) const
    {
        return Vector4(X + A.X, Y + A.Y, Z + A.Z, W + A.W);
    }

    Vector4 operator +(const float A) const
    {
        return Vector4(X + A, Y + A, Z + A, W + A);
    }

    Vector4 operator *(const float A) const
    {
        return Vector4(X * A, Y * A, Z * A, W * A);
    }

    Vector4 operator *(const Vector4& A) const
    {
        return Vector4(X * A.X, Y * A.Y, Z * A.Z, W * A.W);
    }

    Vector4 operator -(const float A) const
    {
        return Vector4(X * A, Y * A, Z * A, W * A);
    }

    Vector4 operator -(const Vector4& A) const
    {
        return Vector4(X - A.X, Y - A.Y, Z - A.Z, W - A.W);
    }

    Vector4 operator /(const float A) const
    {
        return Vector4(X / A, Y / A, Z / A, W / A);
    }

    Vector4 operator /(const Vector4& A) const
    {
        return Vector4(X / A.X, Y / A.Y, Z / A.Z, W / A.W);
    }

    float DotProduct(const Vector4& vec) const
    {
        return X * vec.X + Y * vec.Y + Z * vec.Z + W * vec.W;
    }

    float LengthSquared() const
    {
        return X * X + Y * Y + Z * Z + W * W;
    }

    float Length() const
    {
        return static_cast<float>(sqrt(LengthSquared()));
    }

    Vector4 PerpendicularTo() const
    {
        return Vector4(Z, W, -X, -Y);
    }

    Vector4 Normalize()
    {
        const float length = this->Length();
        if (length != 0)
        {
            const float inv = 1.0f / length;
            X *= inv;
            Y *= inv;
            Z *= inv;
            W *= inv;
        }
        return Vector4(X, Y, Z, W);
    }

    float DistanceTo(const Vector4& A) const
    {
        const float out = sqrtf(powf(X - A.X, 2) + powf(Y - A.Y, 2) + powf(Z - A.Z, 2) + powf(W - A.W, 2));
        return out < 0 ? out * -1 : out;
    }

    operator std::string() const
    {
        return std::string(
            "[X: " + std::to_string(X) + " Y: " + std::to_string(Y) + " Z: " + std::to_string(Z) + " W: " +
            std::to_string(W) + "]");
    }

    friend std::ostream& operator<<(std::ostream& os, const Vector4& vec)
    {
        os << std::string(vec);
        return os;
    }
}typedef Vector4;

struct Vector2
{
    float X, Y;

    Vector2()
    {
        X = 0.0f;
        Y = 0.0f;
    }

    Vector2(const float x, const float y)
    {
        X = x;
        Y = y;
    }

    Vector2 operator +(const Vector2& A) const
    {
        return Vector2(X + A.X, Y + A.Y);
    }

    Vector2 operator +(const float A) const
    {
        return Vector2(X + A, Y + A);
    }

    Vector2 operator *(const float A) const
    {
        return Vector2(X * A, Y * A);
    }

    Vector2 operator *(const Vector2& A) const
    {
        return Vector2(X * A.X, Y * A.Y);
    }

    Vector2 operator -(const float A) const
    {
        return Vector2(X * A, Y * A);
    }

    Vector2 operator -(const Vector2& A) const
    {
        return Vector2( X - A.X, Y - A.Y);
    }

    Vector2 operator /(const float A) const
    {
        return Vector2(X / A, Y / A);
    }

    Vector2 operator /(const Vector2& A) const
    {
        return Vector2(X / A.X, Y / A.Y);
    }

    float DotProduct(const Vector2& vec) const
    {
        return X * vec.X + Y * vec.Y;
    }

    float LengthSquared() const
    {
        return X * X + Y * Y;
    }

    float Length() const
    {
        return static_cast<float>(sqrt(LengthSquared()));
    }

    Vector2 PerpendicularTo() const
    {
        return Vector2(Y, -X);
    }

    Vector2 Normalize()
    {
        const float length = this->Length();
        if (length != 0)
        {
            const float inv = 1.0f / length;
            X *= inv;
            Y *= inv;
        }
        return Vector2(X, Y);
    }

    static Vector2 WorldToScreen(const Vector3& pos)
    {
        const DirectX::XMMATRIX viewMatrix{
            g::MEM.Read<DirectX::XMMATRIX>(g::MEM.GetModuleBaseAddress(L"").value() + offsets::oViewMatrix).value()
        };

        return WorldToScreen(pos, viewMatrix);
    }

    static Vector2 WorldToScreen(const Vector3& pos, const DirectX::XMMATRIX& viewMatrix)
    {
        const static DirectX::XMMATRIX projectionMatrix{
            g::MEM.Read<DirectX::XMMATRIX>(g::MEM.GetModuleBaseAddress(L"").value() + offsets::oViewMatrix + 0x40).
                   value()
        };

        DirectX::XMMATRIX matrix{XMMatrixMultiply(viewMatrix, projectionMatrix)};
        Vector2 returnVec{Vector2(0, 0)};

        Vector4 clipCoords;
        clipCoords.X = pos.X * matrix.r->m128_f32[0] + pos.Y * matrix.r->m128_f32[4] + pos.Z * matrix.r->m128_f32[8] +
            matrix.r->m128_f32[12];
        clipCoords.Y = pos.X * matrix.r->m128_f32[1] + pos.Y * matrix.r->m128_f32[5] + pos.Z * matrix.r->m128_f32[9] +
            matrix.r->m128_f32[13];
        //clipCoords.Z = pos.X * matrix.r->m128_f32[2] + pos.Y * matrix.r->m128_f32[6] + pos.Z * matrix.r->m128_f32[10] + matrix.r->m128_f32[14]; unused
        clipCoords.W = pos.X * matrix.r->m128_f32[3] + pos.Y * matrix.r->m128_f32[7] + pos.Z * matrix.r->m128_f32[11] +
            matrix.r->m128_f32[15];

        if (clipCoords.W < 0.1f) return returnVec;

        Vector3 M;
        M.X = clipCoords.X / clipCoords.W;
        M.Y = clipCoords.Y / clipCoords.W;
        //M.Z = clipCoords.Z / clipCoords.W; unused

        returnVec.X = (g::GAME_WIDTH / 2.0f * M.X) + (M.X + g::GAME_WIDTH / 2.0f);
        returnVec.Y = -(g::GAME_HEIGHT / 2.0f * M.Y) + (M.Y + g::GAME_HEIGHT / 2.0f);

        return returnVec;
    }

    static Vector2 WorldToMinimap(const Vector3& pos)
    {
        const uintptr_t pMiniMap{ g::MEM.ReadChecked<uintptr_t>(g::PROC_BASE_ADDRESS + offsets::oMiniMap) };
        const uintptr_t pMiniMapInfo{ g::MEM.ReadChecked<uintptr_t>(pMiniMap + offsets::oMiniMapInfo) };
        const Vector2 screenSize{ Vector2(g::MEM.ReadChecked<float>(pMiniMapInfo + 0x6C), g::MEM.ReadChecked<float>(pMiniMapInfo + 0x70)) };
        const Vector2 screenStart{ Vector2(g::MEM.ReadChecked<float>(pMiniMapInfo + 0x5C), g::MEM.ReadChecked<float>(pMiniMapInfo + 0x60)) };
        const Vector2 bottomLeft{ screenStart + Vector2(0, screenSize.Y) };

        Vector2 W2MScale{ Vector2(screenSize.X / 10000, -(screenSize.Y / 10000)) };
        W2MScale = W2MScale / 1.5f;

        return bottomLeft + Vector2(W2MScale.X * pos.X, W2MScale.Y * pos.Z);
    }

    static bool IsOnScreen(const Vector2& coordinates)
    {
        if (coordinates.X <= 0.0f || coordinates.X >= g::GAME_WIDTH || coordinates.Y <= 0.0f || coordinates.Y >=
            g::GAME_HEIGHT)
            return false;
        return true;
    }

    static bool IsNearScreen(const Vector2& coordinates)
    {
        const float padding{250.0f};
        if ((coordinates.X == 0.0f && coordinates.Y == 0.0f) || (coordinates.X <= (0.0f - padding) || coordinates.X >= (
                g::GAME_WIDTH + padding) || coordinates.Y <= (0.0f - padding) || coordinates.Y >= (g::GAME_HEIGHT +
                padding)
        ))
            return false;
        return true;
    }

    static Vector2 CoordinatesAtAngle(float angle, const float& distance)
    {
        angle = static_cast<float>(D3DX_PI) * angle / 180.0f;
        const Vector2 point{distance * cos(angle), distance * sin(angle)};

        return point;
    }

    float DistanceTo(const Vector2& A) const
    {
        const float out = sqrtf(powf(X - A.X, 2) + powf(Y - A.Y, 2));
        return out < 0 ? out * -1 : out;
    }

    operator std::string() const
    {
        return std::string("[X: " + std::to_string(X) + " Y: " + std::to_string(Y) + "]");
    }

    friend std::ostream& operator<<(std::ostream& os, const Vector2& vec)
    {
        os << std::string(vec);
        return os;
    }
}typedef Vector2;
