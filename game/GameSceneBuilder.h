#pragma once

class DRenderer;
class DResourceManager;
class DCamera;
class DInput;
class DScene;

DScene *CreateGameScene(DRenderer *Renderer, DResourceManager *Resources, DCamera *Camera, DInput *Input);

