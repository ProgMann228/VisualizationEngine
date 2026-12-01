#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include <iostream>
#include <vector>
#include <string>

class VisualComponent;

class KinematicNode {

private:
    int id;
    int parentId;
    int jointId;
    int meshId;

    std::vector<int> childrenIds;
    std::string name;

    glm::vec3 localPosition;
    glm::quat localRotation;
    glm::vec3 localScale;

    VisualComponent* visual;

public:
    KinematicNode(int id) : id(id), name(""), parentId(-1), jointId(-1), meshId(-1), localPosition(0.0f),
        localRotation(glm::quat(1.0f, 0.0f, 0.0f, 0.0f)), localScale(1.0f), visual(nullptr) { }

    int getId() const
    {
        return id;
    }

    int getParentId() const
    {
        return parentId;
    }

    const std::string& getName() const
    {
        return name;
    }

    void setName(const std::string& name)
    {
        this->name = name;
    }

    void setParentId(int parentId)
    {
        this->parentId = parentId;
    }

    int getJointId() const
    {
        return jointId;
    }

    void setJointId(int jointId)
    {
        this->jointId = jointId;
    }

    int getMeshId() const
    {
        return meshId;
    }

    void setMeshId(int meshId)
    {
        this->meshId = meshId;
    }

    void addChild(int childId)
    {
        childrenIds.push_back(childId);
    }

    const std::vector<int>& getChildren() const
    {
        return childrenIds;
    }

    glm::vec3 getLocalPosition() const
    {
        return localPosition;
    }

    void setLocalPosition(const glm::vec3& position)
    {
        localPosition = position;
    }

    glm::quat getLocalRotation() const
    {
        return localRotation;
    }

    void setLocalRotation(const glm::quat& rotation)
    {
        localRotation = rotation;
    }

    glm::vec3 getLocalScale() const
    {
        return localScale;
    }

    void setLocalScale(const glm::vec3& scale)
    {
        localScale = scale;
    }

    glm::mat4 getLocalTransform() const
    {
        glm::mat4 transform(1.0f);

        transform = glm::translate(transform, localPosition);
        transform *= glm::mat4_cast(localRotation);
        transform = glm::scale(transform, localScale);

        return transform;
    }

    void setVisual(VisualComponent* visual)
    {
        this->visual = visual;
    }

    VisualComponent* getVisual() const
    {
        return visual;
    }

};