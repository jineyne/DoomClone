#pragma once

#include <cmath>

struct FQuat
{
public:
    float X;
    float Y;
    float Z;
    float W;

public:
    FQuat()
        : X(0.0f)
        , Y(0.0f)
        , Z(0.0f)
        , W(1.0f)
    {
    }

    FQuat(float InX, float InY, float InZ, float InW)
        : X(InX)
        , Y(InY)
        , Z(InZ)
        , W(InW)
    {
    }

public:
    static FQuat Identity()
    {
        return FQuat(0.0f, 0.0f, 0.0f, 1.0f);
    }

    static FQuat Normalize(const FQuat &Q)
    {
        float LengthSquared = Q.X * Q.X + Q.Y * Q.Y + Q.Z * Q.Z + Q.W * Q.W;
        if (LengthSquared <= 0.0f)
        {
            return Identity();
        }

        float InvLength = 1.0f / static_cast<float>(std::sqrt(LengthSquared));
        return FQuat(Q.X * InvLength, Q.Y * InvLength, Q.Z * InvLength, Q.W * InvLength);
    }

    static FQuat Multiply(const FQuat &A, const FQuat &B)
    {
        FQuat Result;

        Result.W = A.W * B.W - A.X * B.X - A.Y * B.Y - A.Z * B.Z;
        Result.X = A.W * B.X + A.X * B.W + A.Y * B.Z - A.Z * B.Y;
        Result.Y = A.W * B.Y - A.X * B.Z + A.Y * B.W + A.Z * B.X;
        Result.Z = A.W * B.Z + A.X * B.Y - A.Y * B.X + A.Z * B.W;

        return Result;
    }

    static FQuat FromAxisAngle(float AxisX, float AxisY, float AxisZ, float AngleRadians)
    {
        float HalfAngle = AngleRadians * 0.5f;
        float S = static_cast<float>(std::sin(HalfAngle));
        float C = static_cast<float>(std::cos(HalfAngle));

        return Normalize(FQuat(
            AxisX * S,
            AxisY * S,
            AxisZ * S,
            C));
    }

    static FQuat FromEuler(float PitchRadians, float YawRadians, float RollRadians)
    {
        float HalfPitch = PitchRadians * 0.5f;
        float HalfYaw = YawRadians * 0.5f;
        float HalfRoll = RollRadians * 0.5f;

        float SinPitch = static_cast<float>(std::sin(HalfPitch));
        float CosPitch = static_cast<float>(std::cos(HalfPitch));
        float SinYaw = static_cast<float>(std::sin(HalfYaw));
        float CosYaw = static_cast<float>(std::cos(HalfYaw));
        float SinRoll = static_cast<float>(std::sin(HalfRoll));
        float CosRoll = static_cast<float>(std::cos(HalfRoll));

        FQuat Result;

        Result.W = CosYaw * CosPitch * CosRoll + SinYaw * SinPitch * SinRoll;
        Result.X = CosYaw * SinPitch * CosRoll + SinYaw * CosPitch * SinRoll;
        Result.Y = SinYaw * CosPitch * CosRoll - CosYaw * SinPitch * SinRoll;
        Result.Z = CosYaw * CosPitch * SinRoll - SinYaw * SinPitch * CosRoll;

        return Normalize(Result);
    }
};

