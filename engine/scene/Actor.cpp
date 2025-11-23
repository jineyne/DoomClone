#include "scene/Actor.h"

AActor::AActor()
    : Transform()
    , bIsActive(true)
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

const FTransform &AActor::GetTransform() const
{
    return Transform;
}

void AActor::SetTransform(const FTransform &InTransform)
{
    Transform = InTransform;
}

