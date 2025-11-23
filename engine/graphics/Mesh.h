#pragma once

class DMesh
{
public:
    DMesh();
    ~DMesh();

public:
    bool Initialize(const float *Vertices, int VertexCount, const unsigned int *Indices, int IndexCount);

public:
    void Draw() const;

private:
    unsigned int VertexArrayObject;
    unsigned int VertexBufferObject;
    unsigned int IndexBufferObject;
    int IndexCount;
};

