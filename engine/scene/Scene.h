#pragma once

#include <vector>

class AActor;
class DRenderer;

class DScene
{
private:
    std::vector<AActor *> Actors;

public:
    DScene();
    virtual ~DScene();

public:
    void AddActor(AActor *Actor);
    void RemoveActor(AActor *Actor);

public:
    void UpdateActors(double DeltaTime);
    void CollectRenderElements(DRenderer *Renderer);

public:
    virtual void OnGui();
};
