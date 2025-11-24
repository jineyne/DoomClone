#include "physics/LevelCollision.h"

#include <cmath>

#include "level/LevelGeometry.h"

DLevelCollision::DLevelCollision(const DLevelGeometry *InGeometry, float InPlayerRadius, const IDoorQuery *InDoorQuery)
    : Geometry(InGeometry)
    , DoorQuery(InDoorQuery)
    , PlayerRadius(InPlayerRadius)
{
}

const float DLevelCollision::MAX_STEP_HEIGHT = 0.5f;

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
    const std::vector<FLevelSector> &Sectors = Geometry->GetSectors();

    for (int Iteration = 0; Iteration < 2; ++Iteration)
    {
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

                if (FloorDiff > MAX_STEP_HEIGHT)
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

bool DLevelCollision::GetFloorHeightAtPosition(const FVector3 &Position, float &OutFloorHeight) const
{
    if (Geometry == 0)
    {
        return false;
    }

    const std::vector<FMapVertex> &Vertices = Geometry->GetVertices();
    const std::vector<FLevelLinedef> &Linedefs = Geometry->GetLinedefs();
    const std::vector<FLevelSector> &Sectors = Geometry->GetSectors();

    if (Vertices.empty() || Linedefs.empty() || Sectors.empty())
    {
        return false;
    }

    bool bFound = false;
    float BestFloor = 0.0f;

    for (size_t SectorIndex = 0; SectorIndex < Sectors.size(); ++SectorIndex)
    {
        float MinX = 0.0f;
        float MaxX = 0.0f;
        float MinZ = 0.0f;
        float MaxZ = 0.0f;
        bool bHasBounds = false;

        for (size_t LineIndex = 0; LineIndex < Linedefs.size(); ++LineIndex)
        {
            const FLevelLinedef &LineDef = Linedefs[LineIndex];
            if (LineDef.FrontSector != static_cast<int>(SectorIndex))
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

            if (!bHasBounds)
            {
                MinX = X1;
                MaxX = X1;
                MinZ = Z1;
                MaxZ = Z1;
                bHasBounds = true;
            }

            if (X1 < MinX) MinX = X1;
            if (X1 > MaxX) MaxX = X1;
            if (Z1 < MinZ) MinZ = Z1;
            if (Z1 > MaxZ) MaxZ = Z1;

            if (X2 < MinX) MinX = X2;
            if (X2 > MaxX) MaxX = X2;
            if (Z2 < MinZ) MinZ = Z2;
            if (Z2 > MaxZ) MaxZ = Z2;
        }

        if (!bHasBounds)
        {
            continue;
        }

        if (Position.X < MinX || Position.X > MaxX || Position.Z < MinZ || Position.Z > MaxZ)
        {
            continue;
        }

        float FloorHeight = Sectors[SectorIndex].FloorHeight;

        if (!bFound || FloorHeight > BestFloor)
        {
            BestFloor = FloorHeight;
            bFound = true;
        }
    }

    if (!bFound)
    {
        return false;
    }

    OutFloorHeight = BestFloor;
    return true;
}

bool DLevelCollision::HasLineOfSight(const FVector3 &From, const FVector3 &To) const
{
    if (Geometry == 0)
    {
        return true;
    }

    const std::vector<FMapVertex> &Vertices = Geometry->GetVertices();
    const std::vector<FLevelLinedef> &Linedefs = Geometry->GetLinedefs();
    const std::vector<FLevelSector> &Sectors = Geometry->GetSectors();

    if (Linedefs.empty() || Vertices.empty())
    {
        return true;
    }

    float Ax = From.X;
    float Az = From.Z;
    float Bx = To.X;
    float Bz = To.Z;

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

            if (FloorDiff > MAX_STEP_HEIGHT)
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

        float Rdx = Bx - Ax;
        float Rdz = Bz - Az;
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

        if (t >= 0.0f && t <= 1.0f && u >= 0.0f && u <= 1.0f)
        {
            if (t < 0.99f)
            {
                return false;
            }
        }
    }

    return true;
}

