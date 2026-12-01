
#include <functional>
#include <stdexcept>

#include "KinematicModel.h"

KinematicModel::KinematicModel() : rootNodeId(-1) {}

int KinematicModel::addNode()
{
    int id = static_cast<int>(nodes.size());
    nodes.emplace_back(id);

    worldTransforms.resize(nodes.size(), glm::mat4(1.0f));

    return id;
}

int KinematicModel::addJoint(const std::string& name, JointType type, Axis axis, float minValue, float maxValue)
{
    int id = static_cast<int>(joints.size());
    joints.emplace_back(id, name, type, axis, minValue, maxValue);

    return id;
}

KinematicNode& KinematicModel::getNode(int id)
{
    return nodes.at(id);
}

const KinematicNode& KinematicModel::getNode(int id) const
{
    return nodes.at(id);
}

KinematicNode& KinematicModel::getNodeByName(const std::string& name)
{
    for (auto& node : nodes)
    {
        if (node.getName() == name)
            return node;
    }

    throw std::runtime_error("Node not found: " + name);
}

const KinematicNode& KinematicModel::getNodeByName(const std::string& name) const
{
    for (const auto& node : nodes)
    {
        if (node.getName() == name)
            return node;
    }

    throw std::runtime_error("Node not found: " + name);
}

Joint& KinematicModel::getJoint(int id)
{
    return joints.at(id);
}

const Joint& KinematicModel::getJoint(int id) const
{
    return joints.at(id);
}

Joint& KinematicModel::getJointByName(const std::string& name)
{
    for (auto& joint : joints)
    {
        if (joint.getName() == name)
            return joint;
    }

    throw std::runtime_error("Joint not found: " + name);
}

int KinematicModel::getNodeCount() const
{
    return static_cast<int>(nodes.size());
}

int KinematicModel::getJointCount() const
{
    return static_cast<int>(joints.size());
}

int KinematicModel::getRoot() const
{
    return rootNodeId;
}

void KinematicModel::setRoot(int nodeId)
{
    rootNodeId = nodeId;
}

void KinematicModel::attachNode(int parentNodeId, int childNodeId)
{
    KinematicNode& parent = getNode(parentNodeId);
    KinematicNode& child = getNode(childNodeId);

    child.setParentId(parentNodeId);

    parent.addChild(childNodeId);
}

void KinematicModel::updateTransforms()
{
    if (rootNodeId < 0)
        return;

    worldTransforms[rootNodeId] = getNode(rootNodeId).getLocalTransform();

    // Recursive traversal
    std::function<void(int)> updateNode;

    updateNode = [&](int nodeId)
        {
            const KinematicNode& node = getNode(nodeId);

            for (int childId : node.getChildren())
            {
                const KinematicNode& child = getNode(childId);

                int jointId = child.getJointId();

                glm::mat4 jointTransform(1.0f);

                if (jointId >= 0)
                {
                    jointTransform = getJoint(jointId).getTransform();
                }

                worldTransforms[childId] =  worldTransforms[nodeId] * jointTransform * child.getLocalTransform();
                updateNode(childId);
            }
        };

    updateNode(rootNodeId);
}

glm::mat4 KinematicModel::getWorldTransform(int nodeId) const
{
    return worldTransforms.at(nodeId);
}