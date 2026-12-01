#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <vector>
#include <string>

#include "KinematicNode.h"
#include "Joint.h"

class KinematicModel {

private:
    std::vector<KinematicNode> nodes;
    std::vector<Joint> joints;
    std::vector<glm::mat4> worldTransforms;

    int rootNodeId;

public:
    KinematicModel();

    int addNode();

    int addJoint(const std::string& name, JointType type, Axis axis, float minValue = -180.0f, float maxValue = 180.0f);

    KinematicNode& getNode(int id);
    const KinematicNode& getNode(int id) const;

    KinematicNode& getNodeByName(const std::string& name);
    const KinematicNode& getNodeByName(const std::string& name) const;

    Joint& getJoint(int id);
    const Joint& getJoint(int id) const;

    Joint& getJointByName(const std::string& name);
    const Joint& getJointByName(const std::string& name) const;

    int getNodeCount() const;
    int getJointCount() const;

    int getRoot() const;
    void setRoot(int nodeId);

    void attachNode(int parentNodeId, int childNodeId);

    void updateTransforms();

    glm::mat4 getWorldTransform(int nodeId) const;
};