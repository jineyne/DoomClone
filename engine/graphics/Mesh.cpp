#include "graphics/Mesh.h"

#include <glad/glad.h>

DMesh::DMesh()
    : VertexArrayObject(0)
    , VertexBufferObject(0)
    , IndexBufferObject(0)
    , IndexCount(0)
{
}

DMesh::~DMesh()
{
    if (IndexBufferObject != 0)
    {
        glDeleteBuffers(1, &IndexBufferObject);
        IndexBufferObject = 0;
    }

    if (VertexBufferObject != 0)
    {
        glDeleteBuffers(1, &VertexBufferObject);
        VertexBufferObject = 0;
    }

    if (VertexArrayObject != 0)
    {
        glDeleteVertexArrays(1, &VertexArrayObject);
        VertexArrayObject = 0;
    }
}

bool DMesh::Initialize(const float *Vertices, int VertexCount, const unsigned int *Indices, int InIndexCount)
{
    if (Vertices == 0 || VertexCount <= 0 || Indices == 0 || InIndexCount <= 0)
    {
        return false;
    }

    IndexCount = InIndexCount;

    glGenVertexArrays(1, &VertexArrayObject);
    glGenBuffers(1, &VertexBufferObject);
    glGenBuffers(1, &IndexBufferObject);

    glBindVertexArray(VertexArrayObject);

    glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * VertexCount, Vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * IndexCount, Indices, GL_STATIC_DRAW);

    // position (location = 0, 3 floats)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8, reinterpret_cast<void *>(0));
    glEnableVertexAttribArray(0);

    // normal (location = 1, 3 floats)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8, reinterpret_cast<void *>(sizeof(float) * 3));
    glEnableVertexAttribArray(1);

    // texcoord (location = 2, 2 floats)
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 8, reinterpret_cast<void *>(sizeof(float) * 6));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    return true;
}

void DMesh::Draw() const
{
    if (VertexArrayObject == 0 || IndexCount <= 0)
    {
        return;
    }

    glBindVertexArray(VertexArrayObject);
    glDrawElements(GL_TRIANGLES, IndexCount, GL_UNSIGNED_INT, reinterpret_cast<void *>(0));
    glBindVertexArray(0);
}
