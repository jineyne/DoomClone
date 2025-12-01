#include "actors/DoorActor.h"

#include <cmath>

#include "GameScene.h"
#include "graphics/Mesh.h"
#include "graphics/Renderer.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "graphics/Material.h"
#include "level/LevelGeometry.h"

ADoorActor::ADoorActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader, FDoorState *InDoorState)
    : AActor()
    , Mesh(InMesh)
    , Material()
    , Shader(InShader)
    , DoorState(InDoorState)
{
    Material.BaseTexture = InTexture;
}

ADoorActor::~ADoorActor()
{
}

void ADoorActor::Update(double DeltaTime)
{
    (void)DeltaTime;

    if (DoorState == 0)
    {
        return;
    }

    const float Delta = static_cast<float>(DeltaTime);

    if (DoorState->bIsOpening)
    {
        DoorState->OpenAmount += DoorState->OpenSpeed * Delta;
        if (DoorState->OpenAmount >= 1.0f)
        {
            DoorState->OpenAmount = 1.0f;
            DoorState->bIsOpening = false;
        }
    }
    else if (DoorState->bIsClosing)
    {
        DoorState->OpenAmount -= DoorState->OpenSpeed * Delta;
        if (DoorState->OpenAmount <= 0.0f)
        {
            DoorState->OpenAmount = 0.0f;
            DoorState->bIsClosing = false;
        }
    }

    FVector3 Position = DoorState->ClosedPosition;

    if (DoorState->Type == Door_Vertical)
    {
        Position.Y += DoorState->OpenAmount * DoorState->VerticalOpenHeight;
    }
    else if (DoorState->Type == Door_Sliding)
    {
        float Distance = DoorState->OpenAmount * DoorState->SlideDistance;
        Position.X += DoorState->SlideDirection.X * Distance;
        Position.Y += DoorState->SlideDirection.Y * Distance;
        Position.Z += DoorState->SlideDirection.Z * Distance;
    }

    FTransform NewTransform;
    NewTransform = Transform;
    NewTransform.Position = Position;
    Transform = NewTransform;
}

void ADoorActor::SubmitRender(DRenderer *Renderer)
{
    if (Renderer == 0 || Mesh == 0 || Shader == 0)
    {
        return;
    }

    if (DoorState != 0 && DoorState->OpenAmount >= 1.0f && !DoorState->bIsClosing) 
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

    const float UNITS_PER_TILE = 1.0f;
    float Length = Transform.Scale.X;
    float Height = Transform.Scale.Y;
    Material.TilingU = Length / UNITS_PER_TILE;
    Material.TilingV = Height / UNITS_PER_TILE;

    Renderer->Submit(Element);
}
