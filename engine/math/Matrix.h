#pragma once

#include <cstring>
#include <cmath>

#include "math/Vector.h"

struct FMatrix4
{
    // Column-major 4x4 matrix (OpenGL style)
    float M[16];

public:
    FMatrix4()
    {
        SetIdentity();
    }

public:
    void SetIdentity()
    {
        std::memset(M, 0, sizeof(M));
        M[0] = 1.0f;
        M[5] = 1.0f;
        M[10] = 1.0f;
        M[15] = 1.0f;
    }

    const float *Data() const
    {
        return M;
    }

public:
    static FMatrix4 Identity()
    {
        FMatrix4 Result;
        Result.SetIdentity();
        return Result;
    }

    static FMatrix4 Translation(const FVector3 &T)
    {
        FMatrix4 Result = Identity();
        Result.M[12] = T.X;
        Result.M[13] = T.Y;
        Result.M[14] = T.Z;
        return Result;
    }

    static FMatrix4 RotationY(float Radians)
    {
        FMatrix4 Result = Identity();

        float C = std::cos(Radians);
        float S = std::sin(Radians);

        Result.M[0] = C;
        Result.M[2] = S;
        Result.M[8] = -S;
        Result.M[10] = C;

        return Result;
    }

    static FMatrix4 Perspective(float FovRadians, float Aspect, float NearPlane, float FarPlane)
    {
        float F = 1.0f / std::tan(FovRadians * 0.5f);

        FMatrix4 Result;
        std::memset(Result.M, 0, sizeof(Result.M));

        Result.M[0] = F / Aspect;
        Result.M[5] = F;
        Result.M[10] = (FarPlane + NearPlane) / (NearPlane - FarPlane);
        Result.M[11] = -1.0f;
        Result.M[14] = (2.0f * FarPlane * NearPlane) / (NearPlane - FarPlane);

        return Result;
    }

    static FMatrix4 LookAt(const FVector3 &Eye, const FVector3 &Center, const FVector3 &Up)
    {
        FVector3 F = FVector3::Normalize(FVector3::Subtract(Center, Eye));
        FVector3 S = FVector3::Normalize(FVector3::Cross(F, Up));
        FVector3 U = FVector3::Cross(S, F);

        FMatrix4 Result = Identity();

        Result.M[0] = S.X;
        Result.M[4] = S.Y;
        Result.M[8] = S.Z;

        Result.M[1] = U.X;
        Result.M[5] = U.Y;
        Result.M[9] = U.Z;

        Result.M[2] = -F.X;
        Result.M[6] = -F.Y;
        Result.M[10] = -F.Z;

        Result.M[12] = -FVector3::Dot(S, Eye);
        Result.M[13] = -FVector3::Dot(U, Eye);
        Result.M[14] = FVector3::Dot(F, Eye);

        return Result;
    }

    static FMatrix4 Multiply(const FMatrix4 &A, const FMatrix4 &B)
    {
        FMatrix4 Result;

        for (int Row = 0; Row < 4; ++Row)
        {
            for (int Col = 0; Col < 4; ++Col)
            {
                Result.M[Col * 4 + Row] =
                    A.M[0 * 4 + Row] * B.M[Col * 4 + 0] +
                    A.M[1 * 4 + Row] * B.M[Col * 4 + 1] +
                    A.M[2 * 4 + Row] * B.M[Col * 4 + 2] +
                    A.M[3 * 4 + Row] * B.M[Col * 4 + 3];
            }
        }

        return Result;
    }
};

inline FMatrix4 operator*(const FMatrix4 &A, const FMatrix4 &B)
{
    return FMatrix4::Multiply(A, B);
}

