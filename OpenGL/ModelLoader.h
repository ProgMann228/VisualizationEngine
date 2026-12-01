#pragma once

#include <string>
#include <iostream>
#include <vector>

#include "KinematicModel.h"
#include "LoadedModel.h"


class ModelLoader {

public:
    LoadedModel load(const std::string& glbPath, const std::string& modelJsonPath);
};
