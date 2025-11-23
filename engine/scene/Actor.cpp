#include "scene/Actor.h"

AActor::AActor()
    : Transform()
    , bIsActive(true)
    , bPendingDestroy(false)
{
}

AActor::~AActor()
{
}

void AActor::Update(double DeltaTime)
{
    (void)DeltaTime;
}

void AActor::SubmitRender(DRenderer *Renderer)
{
    (void)Renderer;
}

void AActor::Destroy()
{
    bPendingDestroy = true;
}

bool AActor::IsPendingDestroy() const
{
    return bPendingDestroy;
}

const FTransform &AActor::GetTransform() const
{
    return Transform;
}

void AActor::SetTransform(const FTransform &InTransform)
{
    Transform = InTransform;
}
