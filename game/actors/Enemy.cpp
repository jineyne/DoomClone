#include "actors/Enemy.h"

#include <cmath>

#include "GameScene.h"
#include "actors/Player.h"
#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "physics/PhysicsWorld.h"

AEnemy::AEnemy(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader, DGameScene *InGameScene)
    : AActor()
    , Mesh(InMesh)
    , Material()
    , Shader(InShader)
    , GameScene(InGameScene)
    , MoveSpeed(0.5f)
    , BaseHeight(0.0f)
    , BobTime(0.0f)
    , DetectionRadius(6.0f)
    , StopDistance(1.0f)
    , Health(50.0f)
    , MaxHealth(50.0f)
    , bIsAlive(true)
{
    Material.BaseTexture = InTexture;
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

        if (Player != 0)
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
                    if (Distance > StopDistance)
                    {
                        float InvDistance = 1.0f / Distance;
                        ToPlayer.X *= InvDistance;
                        ToPlayer.Z *= InvDistance;

                        const DPhysicsWorld *PhysicsWorld = GameScene->GetPhysicsWorld();
                        if (PhysicsWorld != 0)
                        {
                            FCharacterMoveInput MoveInput;
                            MoveInput.DeltaTime = Delta;
                            MoveInput.BaseMoveSpeed = MoveSpeed;
                            MoveInput.Acceleration = 0.0f;
                            MoveInput.Deceleration = 0.0f;
                            MoveInput.CurrentSpeed = MoveSpeed;
                            MoveInput.ForwardXZ = ToPlayer;
                            MoveInput.RightXZ = FVector3(1.0f, 0.0f, 0.0f);
                            MoveInput.bMoveForward = true;
                            MoveInput.bMoveBackward = false;
                            MoveInput.bMoveLeft = false;
                            MoveInput.bMoveRight = false;

                            FCharacterMoveResult MoveResult;
                            PhysicsWorld->ComputeCharacterMovement(MoveInput, Position, 0.0f, MoveResult);

                            Position = MoveResult.Position;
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
    Element.Material = &Material;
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

float AEnemy::GetHealth() const
{
    return Health;
}

float AEnemy::GetMaxHealth() const
{
    return MaxHealth;
}

