#include "MappingLoader.h"

#include <fstream>
#include <stdexcept>

#include <nlohmann/json.hpp>

using json = nlohmann::json;

Mapping MappingLoader::load(const std::string& mappingJsonPath, const KinematicModel& model)
{
    Mapping mapping;

    std::ifstream file(mappingJsonPath);

    if (!file.is_open())
    {
        throw std::runtime_error("Failed to open mapping configuration: " + mappingJsonPath);
    }

    json config;
    file >> config;

    const auto& mappings = config.at("mapping");

    for (const auto& mappingConfig : mappings)
    {
        int signalIndex = mappingConfig.at("signal");
        std::string jointName = mappingConfig.at("joint");

        float scale = mappingConfig.value("scale", 1.0f);
        float offset = mappingConfig.value("offset", 0.0f);

        const KinematicNode& node = model.getNodeByName(jointName);

        int jointId = node.getJointId();

        if (jointId < 0)
        {
            throw std::runtime_error("Node has no joint: " + jointName);
        }

        mapping.addEntry({ signalIndex, jointId, scale, offset });
    }

    return mapping;
}