#pragma once

#include <cmath>

struct FVector3
{
    float X;
    float Y;
    float Z;

public:
    FVector3()
        : X(0.0f)
        , Y(0.0f)
        , Z(0.0f)
    {
    }

    FVector3(float InX, float InY, float InZ)
        : X(InX)
        , Y(InY)
        , Z(InZ)
    {
    }

public:
    static FVector3 Subtract(const FVector3 &A, const FVector3 &B)
    {
        return FVector3(A.X - B.X, A.Y - B.Y, A.Z - B.Z);
    }

    static FVector3 Cross(const FVector3 &A, const FVector3 &B)
    {
        return FVector3(
            A.Y * B.Z - A.Z * B.Y,
            A.Z * B.X - A.X * B.Z,
            A.X * B.Y - A.Y * B.X);
    }

    static float Dot(const FVector3 &A, const FVector3 &B)
    {
        return A.X * B.X + A.Y * B.Y + A.Z * B.Z;
    }

    static FVector3 Normalize(const FVector3 &V)
    {
        float LengthSquared = V.X * V.X + V.Y * V.Y + V.Z * V.Z;
        if (LengthSquared <= 0.0f)
        {
            return FVector3(0.0f, 0.0f, 0.0f);
        }

        float InvLength = 1.0f / static_cast<float>(std::sqrt(LengthSquared));
        return FVector3(V.X * InvLength, V.Y * InvLength, V.Z * InvLength);
    }
};
