#pragma once

#include <vector>

#include "Mesh.h"

class VisualModel {

private:
    std::vector<Mesh> meshes;

public:
    int addMesh(const Mesh& mesh);
    Mesh& getMesh(int id);
    const Mesh& getMesh(int id) const;
    int getMeshCount() const;
};