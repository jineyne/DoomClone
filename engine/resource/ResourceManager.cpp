#include "resource/ResourceManager.h"

#include <Windows.h>
#include <io.h>
#include <cstring>
#include <fstream>

#include "core/Log.h"
#include "graphics/Texture.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Mesh.h"

DResourceManager::DResourceManager()
    : bInitialized(false)
    , AssetsRoot()
    , AssetPathMap()
    , Textures()
    , Shaders()
    , Meshes()
{
}

DResourceManager::~DResourceManager()
{
    ClearResources();
}

bool DResourceManager::Initialize()
{
    if (bInitialized)
    {
        return true;
    }

    std::string ExecutableDirectory = GetExecutableDirectory();
    if (ExecutableDirectory.empty())
    {
        DLog::Info("ResourceManager: Failed to get executable directory.");
        return false;
    }

    AssetsRoot = ExecutableDirectory + "\\..\\assets";

    ScanAssets();

    bInitialized = true;

    return true;
}

const std::string &DResourceManager::GetAssetsRoot() const
{
    return AssetsRoot;
}

DTexture *DResourceManager::LoadTexture(const std::string &Id)
{
    std::map<std::string, DTexture *>::iterator Existing = Textures.find(Id);
    if (Existing != Textures.end())
    {
        return Existing->second;
    }

    std::string FullPath;
    if (!ResolveAssetPath(Id, FullPath))
    {
        DLog::Info("ResourceManager: Texture asset not found.");
        return 0;
    }

    DTexture *NewTexture = new DTexture();
    if (!NewTexture->LoadFromFile(FullPath.c_str()))
    {
        delete NewTexture;
        DLog::Info("ResourceManager: Failed to load texture file.");
        return 0;
    }

    Textures[Id] = NewTexture;
    return NewTexture;
}

DTexture *DResourceManager::GetTexture(const std::string &Id) const
{
    std::map<std::string, DTexture *>::const_iterator It = Textures.find(Id);
    if (It == Textures.end())
    {
        return 0;
    }

    return It->second;
}

DTexture *DResourceManager::RegisterTexture(const std::string &Id, DTexture *Texture)
{
    if (Texture == 0)
    {
        return 0;
    }

    std::map<std::string, DTexture *>::iterator Existing = Textures.find(Id);
    if (Existing != Textures.end())
    {
        return Existing->second;
    }

    Textures[Id] = Texture;
    return Texture;
}

DShaderProgram *DResourceManager::CreateShaderFromSource(const std::string &Id, const char *VertexSource, const char *FragmentSource)
{
    std::map<std::string, DShaderProgram *>::iterator Existing = Shaders.find(Id);
    if (Existing != Shaders.end())
    {
        return Existing->second;
    }

    if (VertexSource == 0 || FragmentSource == 0)
    {
        return 0;
    }

    DShaderProgram *NewShader = new DShaderProgram();
    if (!NewShader->InitializeFromSource(VertexSource, FragmentSource))
    {
        delete NewShader;
        DLog::Info("ResourceManager: Failed to create shader from source.");
        return 0;
    }

    Shaders[Id] = NewShader;
    return NewShader;
}

DShaderProgram *DResourceManager::GetShader(const std::string &Id) const
{
    std::map<std::string, DShaderProgram *>::const_iterator It = Shaders.find(Id);
    if (It == Shaders.end())
    {
        return 0;
    }

    return It->second;
}

DMesh *DResourceManager::RegisterMesh(const std::string &Id, DMesh *Mesh)
{
    if (Mesh == 0)
    {
        return 0;
    }

    std::map<std::string, DMesh *>::iterator Existing = Meshes.find(Id);
    if (Existing != Meshes.end())
    {
        return Existing->second;
    }

    Meshes[Id] = Mesh;
    return Mesh;
}

DMesh *DResourceManager::GetMesh(const std::string &Id) const
{
    std::map<std::string, DMesh *>::const_iterator It = Meshes.find(Id);
    if (It == Meshes.end())
    {
        return 0;
    }

    return It->second;
}

DShaderProgram *DResourceManager::CreateShaderFromFiles(const std::string &Id, const std::string &VertexRelativePath, const std::string &FragmentRelativePath)
{
    std::map<std::string, DShaderProgram *>::iterator Existing = Shaders.find(Id);
    if (Existing != Shaders.end())
    {
        return Existing->second;
    }

    std::string VertexFullPath;
    std::string FragmentFullPath;
    if (!ResolveAssetPath(VertexRelativePath, VertexFullPath) || !ResolveAssetPath(FragmentRelativePath, FragmentFullPath))
    {
        DLog::Info("ResourceManager: Shader asset not found.");
        return 0;
    }

    std::string VertexSource;
    std::string FragmentSource;
    if (!LoadTextFile(VertexFullPath, VertexSource) || !LoadTextFile(FragmentFullPath, FragmentSource))
    {
        DLog::Info("ResourceManager: Failed to load shader source file.");
        return 0;
    }

    DShaderProgram *NewShader = new DShaderProgram();
    if (!NewShader->InitializeFromSource(VertexSource.c_str(), FragmentSource.c_str()))
    {
        delete NewShader;
        DLog::Info("ResourceManager: Failed to create shader from files.");
        return 0;
    }

    Shaders[Id] = NewShader;
    return NewShader;
}

bool DResourceManager::ResolveAssetPath(const std::string &RelativePath, std::string &OutFullPath) const
{
    OutFullPath.clear();

    if (!bInitialized)
    {
        return false;
    }

    std::string Key = RelativePath;
    for (size_t Index = 0; Index < Key.size(); ++Index)
    {
        if (Key[Index] == '\\')
        {
            Key[Index] = '/';
        }
    }

    std::map<std::string, std::string>::const_iterator It = AssetPathMap.find(Key);
    if (It == AssetPathMap.end())
    {
        return false;
    }

    OutFullPath = It->second;
    return true;
}

bool DResourceManager::GetAssetFullPath(const std::string &RelativePath, std::string &OutFullPath) const
{
    return ResolveAssetPath(RelativePath, OutFullPath);
}

bool DResourceManager::LoadTextFile(const std::string &FullPath, std::string &OutContents) const
{
    OutContents.clear();

    std::ifstream File(FullPath.c_str(), std::ios::in | std::ios::binary);
    if (!File)
    {
        return false;
    }

    File.seekg(0, std::ios::end);
    std::ifstream::pos_type Size = File.tellg();
    if (Size <= 0)
    {
        return false;
    }

    OutContents.resize(static_cast<size_t>(Size));
    File.seekg(0, std::ios::beg);
    File.read(&OutContents[0], Size);

    return File.good();
}

void DResourceManager::ScanAssets()
{
    AssetPathMap.clear();

    ScanDirectoryRecursive(AssetsRoot, "", AssetPathMap);
}

void DResourceManager::ScanDirectoryRecursive(const std::string &Root, const std::string &Relative, std::map<std::string, std::string> &OutMap)
{
    std::string SearchPath = Root;
    if (!Relative.empty())
    {
        SearchPath += "\\";
        SearchPath += Relative;
    }
    SearchPath += "\\*";

    _finddata_t FileInfo;
    intptr_t Handle = _findfirst(SearchPath.c_str(), &FileInfo);
    if (Handle == -1)
    {
        return;
    }

    do
    {
        const char *Name = FileInfo.name;
        if (Name == 0)
        {
            continue;
        }

        if (std::strcmp(Name, ".") == 0 || std::strcmp(Name, "..") == 0)
        {
            continue;
        }

        bool bIsDirectory = (FileInfo.attrib & _A_SUBDIR) != 0;

        std::string NewRelative;
        if (Relative.empty())
        {
            NewRelative = Name;
        }
        else
        {
            NewRelative = Relative;
            NewRelative += "\\";
            NewRelative += Name;
        }

        if (bIsDirectory)
        {
            ScanDirectoryRecursive(Root, NewRelative, OutMap);
        }
        else
        {
            std::string RelativePath = NewRelative;
            for (size_t Index = 0; Index < RelativePath.size(); ++Index)
            {
                if (RelativePath[Index] == '\\')
                {
                    RelativePath[Index] = '/';
                }
            }

            std::string FullPath = Root;
            FullPath += "\\";
            FullPath += NewRelative;

            OutMap[RelativePath] = FullPath;
        }
    } while (_findnext(Handle, &FileInfo) == 0);

    _findclose(Handle);
}

std::string DResourceManager::GetExecutableDirectory()
{
    char Buffer[MAX_PATH] = {};
    DWORD Length = GetModuleFileNameA(0, Buffer, MAX_PATH);
    if (Length == 0 || Length == MAX_PATH)
    {
        return std::string();
    }

    std::string FullPath(Buffer, Length);

    size_t LastSeparator = FullPath.find_last_of("\\/");
    if (LastSeparator == std::string::npos)
    {
        return std::string();
    }

    return FullPath.substr(0, LastSeparator);
}

void DResourceManager::ClearResources()
{
    for (std::map<std::string, DTexture *>::iterator It = Textures.begin(); It != Textures.end(); ++It)
    {
        delete It->second;
        It->second = 0;
    }
    Textures.clear();

    for (std::map<std::string, DShaderProgram *>::iterator It = Shaders.begin(); It != Shaders.end(); ++It)
    {
        delete It->second;
        It->second = 0;
    }
    Shaders.clear();

    for (std::map<std::string, DMesh *>::iterator It = Meshes.begin(); It != Meshes.end(); ++It)
    {
        delete It->second;
        It->second = 0;
    }
    Meshes.clear();
}
