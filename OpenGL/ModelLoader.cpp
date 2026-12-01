#include <fstream>
#include <stdexcept>

#include <nlohmann/json.hpp>

#include "ModelLoader.h"

#include "GLTFLoader.h"

using json = nlohmann::json;

LoadedModel ModelLoader::load(const std::string& glbPath, const std::string& modelJsonPath)
{
    // 1. Load GLB
    GLTFLoader gltfLoader;
    LoadedModel loadedModel = gltfLoader.load(glbPath);

    KinematicModel& model = loadedModel.kinematic;

    std::cout << "=== GLB NODES ===" << std::endl;

    for (int i = 0; i < model.getNodeCount(); ++i)
    {
        const KinematicNode& node = model.getNode(i);

        std::cout
            << "Node "
            << node.getId()
            << ": name = '"
            << node.getName()
            << "'"
            << std::endl;
    }

    // 2. Load model.json
    std::ifstream file(modelJsonPath);

    if (!file.is_open())
    {
        throw std::runtime_error(
            "Failed to open model configuration: " + modelJsonPath
        );
    }

    json config;
    file >> config;

    // 3. Create joints
    const auto& joints = config.at("joints");

    for (const auto& jointConfig : joints)
    {
        std::string nodeName = jointConfig.at("node");
        std::string type = jointConfig.at("type");
        std::string axis = jointConfig.at("axis");

        float minValue = jointConfig.at("min");
        float maxValue = jointConfig.at("max");

        JointType jointType;

        if (type == "revolute")
        {
            jointType = JointType::Revolute;
        }
        else
        {
            throw std::runtime_error(
                "Unknown joint type: " + type
            );
        }

        Axis jointAxis;

        if (axis == "X")
        {
            jointAxis = Axis::X;
        }
        else if (axis == "Y")
        {
            jointAxis = Axis::Y;
        }
        else if (axis == "Z")
        {
            jointAxis = Axis::Z;
        }
        else
        {
            throw std::runtime_error(
                "Unknown joint axis: " + axis
            );
        }

        KinematicNode& node = model.getNodeByName(nodeName);

        int jointId = model.addJoint(nodeName, jointType, jointAxis, minValue, maxValue);
        node.setJointId(jointId);
    }


    return loadedModel;
}