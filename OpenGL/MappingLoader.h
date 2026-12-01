#pragma once

#include <string>

#include "Mapping.h"
#include "KinematicModel.h"

class MappingLoader {

public:

    Mapping load(const std::string& mappingJsonPath, const KinematicModel& model);
};