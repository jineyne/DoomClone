#include "actors/Enemy.h"

#include <cmath>

#include "GameScene.h"
#include "actors/Player.h"
#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "graphics/Renderer.h"
#include "level/LevelMap.h"

namespace
{
    bool HasLineOfSight(const DLevelMap *LevelMap, float TileSize, const FVector3 &From, const FVector3 &To)
    {
        if (LevelMap == 0 || TileSize <= 0.0f)
        {
            return false;
        }

        const FLevelLayer *Layer = LevelMap->GetLayer(0);
        if (Layer == 0)
        {
            return false;
        }

        FVector3 Start(From.X, 0.0f, From.Z);
        FVector3 End(To.X, 0.0f, To.Z);

        float DirX = End.X - Start.X;
        float DirZ = End.Z - Start.Z;

        float DistanceSq = DirX * DirX + DirZ * DirZ;
        if (DistanceSq <= 0.0001f)
        {
            return true;
        }

        float Distance = static_cast<float>(std::sqrt(DistanceSq));
        DirX /= Distance;
        DirZ /= Distance;

        float Step = TileSize * 0.5f;
        if (Step <= 0.0f)
        {
            Step = 0.5f;
        }

        float Traveled = 0.0f;

        while (Traveled < Distance)
        {
            float SampleX = Start.X + DirX * Traveled;
            float SampleZ = Start.Z + DirZ * Traveled;

            int TileX = static_cast<int>(std::floor(SampleX / TileSize + 0.5f));
            int TileY = static_cast<int>(std::floor(SampleZ / TileSize + 0.5f));

            if (TileX < 0 || TileY < 0 || TileX >= Layer->Width || TileY >= Layer->Height)
            {
                return false;
            }

            const FLevelTile &Tile = Layer->GetTile(TileX, TileY);
            if (Tile.bSolid)
            {
                return false;
            }

            Traveled += Step;
        }

        return true;
    }
}

AEnemy::AEnemy(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader, DGameScene *InGameScene)
    : AActor()
    , Mesh(InMesh)
    , Texture(InTexture)
    , Shader(InShader)
    , GameScene(InGameScene)
    , MoveSpeed(0.5f)
    , BaseHeight(0.0f)
    , BobTime(0.0f)
    , DetectionRadius(6.0f)
    , StopDistance(1.0f)
    , Health(50.0f)
    , bIsAlive(true)
{
}

AEnemy::~AEnemy()
{
}

void AEnemy::Update(double DeltaTime)
{
    if (!bIsAlive)
    {
        return;
    }

    float Delta = static_cast<float>(DeltaTime);

    if (BobTime == 0.0f)
    {
        BaseHeight = Transform.Position.Y;
    }

    FVector3 Position = Transform.Position;

    if (GameScene != 0)
    {
        const APlayer *Player = GameScene->GetPlayer();
        const DLevelMap *LevelMap = GameScene->GetLevelMap();

        if (Player != 0 && LevelMap != 0)
        {
            const FVector3 &PlayerPosition = Player->GetTransform().Position;

            FVector3 ToPlayer(
                PlayerPosition.X - Position.X,
                0.0f,
                PlayerPosition.Z - Position.Z);

            float DistanceSq = ToPlayer.X * ToPlayer.X + ToPlayer.Z * ToPlayer.Z;
            if (DistanceSq > 0.0001f)
            {
                float Distance = static_cast<float>(std::sqrt(DistanceSq));

                if (Distance <= DetectionRadius)
                {
                    float TileSize = GameScene->GetTileSize();

                    if (HasLineOfSight(LevelMap, TileSize, Position, PlayerPosition))
                    {
                        if (Distance > StopDistance)
                        {
                            float InvDistance = 1.0f / Distance;
                            ToPlayer.X *= InvDistance;
                            ToPlayer.Z *= InvDistance;

                            Position.X += ToPlayer.X * MoveSpeed * Delta;
                            Position.Z += ToPlayer.Z * MoveSpeed * Delta;
                        }
                    }
                }
            }
        }
    }

    BobTime += Delta * 2.0f;
    float BobOffset = static_cast<float>(std::sin(BobTime)) * 0.1f;

    Position.Y = BaseHeight + BobOffset;

    Transform.Position = Position;
}

void AEnemy::SubmitRender(DRenderer *Renderer)
{
    if (!bIsAlive)
    {
        return;
    }

    if (Renderer == 0 || Mesh == 0 || Shader == 0)
    {
        return;
    }

    FRenderElement Element;
    Element.Mesh = Mesh;
    Element.Texture = Texture;
    Element.Shader = Shader;
    Element.WorldMatrix = Transform.ToMatrix();
    Element.bDepthTest = true;
    Element.bTransparent = false;

    Renderer->Submit(Element);
}

void AEnemy::ApplyDamage(float Amount)
{
    if (!bIsAlive || Amount <= 0.0f)
    {
        return;
    }

    Health -= Amount;
    if (Health <= 0.0f)
    {
        Health = 0.0f;
        bIsAlive = false;
    }
}

bool AEnemy::IsAlive() const
{
    return bIsAlive;
}
