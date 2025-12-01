#pragma once

#include <map>
#include <string>

class DTexture;
class DShaderProgram;
class DMesh;

class DResourceManager
{
private:
    bool bInitialized;
    std::string AssetsRoot;
    std::map<std::string, std::string> AssetPathMap;
    std::map<std::string, DTexture *> Textures;
    std::map<std::string, DShaderProgram *> Shaders;
    std::map<std::string, DMesh *> Meshes;

public:
    DResourceManager();
    ~DResourceManager();

public:
    bool Initialize();
    const std::string &GetAssetsRoot() const;

    DTexture *LoadTexture(const std::string &Id);
    DTexture *GetTexture(const std::string &Id) const;
    DTexture *RegisterTexture(const std::string &Id, DTexture *Texture);

    DShaderProgram *CreateShaderFromSource(const std::string &Id, const char *VertexSource, const char *FragmentSource);
    DShaderProgram *CreateShaderFromFiles(const std::string &Id, const std::string &VertexRelativePath, const std::string &FragmentRelativePath);
    DShaderProgram *GetShader(const std::string &Id) const;

    DMesh *RegisterMesh(const std::string &Id, DMesh *Mesh);
    DMesh *GetMesh(const std::string &Id) const;

private:
    bool ResolveAssetPath(const std::string &RelativePath, std::string &OutFullPath) const;
    bool LoadTextFile(const std::string &FullPath, std::string &OutContents) const;

public:
    bool GetAssetFullPath(const std::string &RelativePath, std::string &OutFullPath) const;

private:
    void ScanAssets();
    static void ScanDirectoryRecursive(const std::string &Root, const std::string &Relative, std::map<std::string, std::string> &OutMap);
    static std::string GetExecutableDirectory();
    void ClearResources();
};
