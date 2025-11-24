#include "physics/Raycast.h"

#include <cmath>

#include "physics/PhysicsWorld.h"
#include "physics/LevelCollision.h"
#include "level/LevelGeometry.h"

bool DRaycast::RaycastLevel(const DLevelGeometry *Geometry,
                            const IDoorQuery *DoorQuery,
                            const FVector3 &Origin,
                            const FVector3 &Direction,
                            float MaxDistance,
                            FRaycastHit &OutHit)
{
    if (Geometry == 0)
    {
        OutHit = FRaycastHit();
        return false;
    }

    const std::vector<FMapVertex> &Vertices = Geometry->GetVertices();
    const std::vector<FLevelLinedef> &Linedefs = Geometry->GetLinedefs();
    const std::vector<FLevelSector> &Sectors = Geometry->GetSectors();

    if (Vertices.empty() || Linedefs.empty())
    {
        OutHit = FRaycastHit();
        return false;
    }

    float Ax = Origin.X;
    float Az = Origin.Z;

    float Rdx = Direction.X;
    float Rdz = Direction.Z;

    float MaxDistanceSq = MaxDistance * MaxDistance;

    bool bHit = false;
    float BestT = MaxDistance;

    for (size_t Index = 0; Index < Linedefs.size(); ++Index)
    {
        const FLevelLinedef &LineDef = Linedefs[Index];

        if (LineDef.FrontSector < 0)
        {
            continue;
        }

        bool bIsBlocking = false;

        if (DoorQuery != 0 && DoorQuery->IsDoorClosed(static_cast<int>(Index)))
        {
            bIsBlocking = true;
        }

        if (!bIsBlocking && LineDef.BackSector < 0)
        {
            bIsBlocking = true;
        }
        else if (!bIsBlocking &&
                 !Sectors.empty() &&
                 LineDef.FrontSector < static_cast<int>(Sectors.size()) &&
                 LineDef.BackSector < static_cast<int>(Sectors.size()))
        {
            const FLevelSector &FrontSector = Sectors[static_cast<size_t>(LineDef.FrontSector)];
            const FLevelSector &BackSector = Sectors[static_cast<size_t>(LineDef.BackSector)];

            float FrontFloor = FrontSector.FloorHeight;
            float BackFloor = BackSector.FloorHeight;

            float FloorDiff = FrontFloor - BackFloor;
            if (FloorDiff < 0.0f)
            {
                FloorDiff = -FloorDiff;
            }

            if (FloorDiff > 0.5f)
            {
                bIsBlocking = true;
            }
        }

        if (!bIsBlocking)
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

        float Cx = V1.X;
        float Cz = V1.Y;
        float Dx = V2.X;
        float Dz = V2.Y;

        float Sdx = Dx - Cx;
        float Sdz = Dz - Cz;

        float Denom = Rdx * Sdz - Rdz * Sdx;
        if (std::fabs(Denom) <= 0.000001f)
        {
            continue;
        }

        float InvDenom = 1.0f / Denom;

        float CXAX = Cx - Ax;
        float CZAZ = Cz - Az;

        float t = (CXAX * Sdz - CZAZ * Sdx) * InvDenom;
        float u = (CXAX * Rdz - CZAZ * Rdx) * InvDenom;

        if (t >= 0.0f && u >= 0.0f && u <= 1.0f)
        {
            float DistSq = t * t * (Rdx * Rdx + Rdz * Rdz);
            if (DistSq <= MaxDistanceSq && t < BestT)
            {
                BestT = t;
                bHit = true;
            }
        }
    }

    if (!bHit)
    {
        OutHit = FRaycastHit();
        return false;
    }

    OutHit = FRaycastHit();
    OutHit.bHit = true;
    OutHit.Position.X = Origin.X + Direction.X * BestT;
    OutHit.Position.Y = Origin.Y + Direction.Y * BestT;
    OutHit.Position.Z = Origin.Z + Direction.Z * BestT;

    float DX = OutHit.Position.X - Origin.X;
    float DY = OutHit.Position.Y - Origin.Y;
    float DZ = OutHit.Position.Z - Origin.Z;
    OutHit.Distance = static_cast<float>(std::sqrt(DX * DX + DY * DY + DZ * DZ));

    OutHit.Normal = FVector3();
    OutHit.HitEntityId = -1;

    return true;
}
