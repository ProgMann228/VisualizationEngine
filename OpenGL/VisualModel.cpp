#include "VisualModel.h"

int VisualModel::addMesh(const Mesh& mesh)
{
    int id = static_cast<int>(meshes.size());
    meshes.push_back(mesh);
    return id;
}

Mesh& VisualModel::getMesh(int id)
{
    return meshes.at(id);
}

const Mesh& VisualModel::getMesh(int id) const
{
    return meshes.at(id);
}

int VisualModel::getMeshCount() const
{
    return static_cast<int>(meshes.size());
}