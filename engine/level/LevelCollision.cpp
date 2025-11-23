#include "level/LevelCollision.h"

#include <cmath>

#include "level/LevelGeometry.h"

DLevelCollision::DLevelCollision(const DLevelGeometry *InGeometry, float InPlayerRadius)
    : Geometry(InGeometry)
    , PlayerRadius(InPlayerRadius)
{
}

void DLevelCollision::ResolveMovement(FVector3 &Position, const FVector3 &DesiredPosition) const
{
    if (Geometry == 0)
    {
        Position = DesiredPosition;
        return;
    }

    FVector3 NewPosition = DesiredPosition;

    const std::vector<FMapVertex> &Vertices = Geometry->GetVertices();
    const std::vector<FLevelLinedef> &Linedefs = Geometry->GetLinedefs();

    for (int Iteration = 0; Iteration < 2; ++Iteration)
    {
        for (size_t Index = 0; Index < Linedefs.size(); ++Index)
        {
            const FLevelLinedef &LineDef = Linedefs[Index];

            if (LineDef.FrontSector < 0)
            {
                continue;
            }

            // Treat lines that have a back sector as portals between sectors,
            // not as solid blocking walls.
            if (LineDef.BackSector >= 0)
            {
                continue;
            }

            if (LineDef.Vertex1 < 0 || LineDef.Vertex1 >= static_cast<int>(Vertices.size()) ||
                LineDef.Vertex2 < 0 || LineDef.Vertex2 >= static_cast<int>(Vertices.size()))
            {
                continue;
            }

            const FMapVertex &V1 = Vertices[static_cast<size_t>(LineDef.Vertex1)];
            const FMapVertex &V2 = Vertices[static_cast<size_t>(LineDef.Vertex2)];

            float X1 = V1.X;
            float Z1 = V1.Y;
            float X2 = V2.X;
            float Z2 = V2.Y;

            float PX = NewPosition.X;
            float PZ = NewPosition.Z;

            float EdgeX = X2 - X1;
            float EdgeZ = Z2 - Z1;

            float EdgeLengthSq = EdgeX * EdgeX + EdgeZ * EdgeZ;
            if (EdgeLengthSq <= 0.0001f)
            {
                continue;
            }

            float DX = PX - X1;
            float DZ = PZ - Z1;

            float t = (DX * EdgeX + DZ * EdgeZ) / EdgeLengthSq;
            if (t < 0.0f)
            {
                t = 0.0f;
            }
            else if (t > 1.0f)
            {
                t = 1.0f;
            }

            float ClosestX = X1 + EdgeX * t;
            float ClosestZ = Z1 + EdgeZ * t;

            float DiffX = PX - ClosestX;
            float DiffZ = PZ - ClosestZ;

            float DistSq = DiffX * DiffX + DiffZ * DiffZ;
            if (DistSq >= PlayerRadius * PlayerRadius || DistSq <= 0.000001f)
            {
                continue;
            }

            float Dist = std::sqrt(DistSq);
            float Penetration = PlayerRadius - Dist;

            float NormalX = DiffX / Dist;
            float NormalZ = DiffZ / Dist;

            NewPosition.X += NormalX * Penetration;
            NewPosition.Z += NormalZ * Penetration;
        }
    }

    Position.X = NewPosition.X;
    Position.Z = NewPosition.Z;
}
