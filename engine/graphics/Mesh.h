#pragma once

class DMesh
{
private:
    unsigned int VertexArrayObject;
    unsigned int VertexBufferObject;
    unsigned int IndexBufferObject;
    int IndexCount;

public:
    DMesh();
    ~DMesh();

public:
    bool Initialize(const float *Vertices, int VertexCount, const unsigned int *Indices, int IndexCount);
    void Draw() const;
};
