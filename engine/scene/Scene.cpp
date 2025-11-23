#include "scene/Scene.h"

#include "scene/Actor.h"
#include "graphics/Renderer.h"

DScene::DScene()
    : Actors()
{
}

DScene::~DScene()
{
    for (size_t Index = 0; Index < Actors.size(); ++Index)
    {
        if (Actors[Index] != 0)
        {
            delete Actors[Index];
            Actors[Index] = 0;
        }
    }

    Actors.clear();
}

void DScene::AddActor(AActor *Actor)
{
    if (Actor == 0)
    {
        return;
    }

    Actors.push_back(Actor);
}

void DScene::RemoveActor(AActor *Actor)
{
    if (Actor == 0)
    {
        return;
    }

    Actor->Destroy();
}

void DScene::UpdateActors(double DeltaTime)
{
    for (size_t Index = 0; Index < Actors.size(); ++Index)
    {
        AActor *Actor = Actors[Index];
        if (Actor != 0 && !Actor->IsPendingDestroy())
        {
            Actor->Update(DeltaTime);
        }
    }

    for (size_t Index = 0; Index < Actors.size(); )
    {
        AActor *Actor = Actors[Index];
        if (Actor != 0 && Actor->IsPendingDestroy())
        {
            delete Actor;
            Actors.erase(Actors.begin() + static_cast<long>(Index));
        }
        else
        {
            ++Index;
        }
    }
}

void DScene::CollectRenderElements(DRenderer *Renderer)
{
    if (Renderer == 0)
    {
        return;
    }

    for (size_t Index = 0; Index < Actors.size(); ++Index)
    {
        AActor *Actor = Actors[Index];
        if (Actor != 0)
        {
            Actor->SubmitRender(Renderer);
        }
    }
}

void DScene::OnGui()
{
}
