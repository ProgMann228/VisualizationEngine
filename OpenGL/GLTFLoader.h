#pragma once

#include <string>

#include "LoadedModel.h"
#include "Mesh.h"
#include "tiny_gltf_v3.h"


class GLTFLoader {

public:
    LoadedModel load(const std::string& path);

private:
    Mesh loadMesh(const tg3_model& model, int meshId);

};