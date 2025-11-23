#pragma once

#include "math/Vector.h"
#include "math/Matrix.h"
#include "math/Quat.h"

struct FTransform
{
public:
    FVector3 Position;
    FQuat Rotation;
    FVector3 Scale;

public:
    FTransform()
        : Position(0.0f, 0.0f, 0.0f)
        , Rotation(FQuat::Identity())
        , Scale(1.0f, 1.0f, 1.0f)
    {
    }

public:
    void SetRotationFromEuler(const FVector3 &EulerRadians)
    {
        Rotation = FQuat::FromEuler(EulerRadians.X, EulerRadians.Y, EulerRadians.Z);
    }

    FMatrix4 ToMatrix() const
    {
        FMatrix4 TranslationMatrix = FMatrix4::Translation(Position);
        FMatrix4 RotationMatrix = FMatrix4::FromQuaternion(Rotation);

        FMatrix4 ScaleMatrix = FMatrix4::Identity();
        ScaleMatrix.M[0] = Scale.X;
        ScaleMatrix.M[5] = Scale.Y;
        ScaleMatrix.M[10] = Scale.Z;

        return TranslationMatrix * RotationMatrix * ScaleMatrix;
    }
};
