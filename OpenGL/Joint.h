#pragma once

#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Axis.h"

enum class JointType
{
    Revolute
};

class Joint {

private:
    int id;
    std::string name;

    JointType type;
    Axis axis;

    float value;
    float minValue;
    float maxValue;

public:
    Joint(int id, const std::string& name, JointType type, Axis axis, float minValue = -180.0f, float maxValue = 180.0f) :
        id(id), name(name), type(type), axis(axis), value(0.0f), minValue(minValue), maxValue(maxValue) { }

    int getId() const
    {
        return id;
    }

    const std::string& getName() const
    {
        return name;
    }

    JointType getType() const
    {
        return type;
    }

    Axis getAxis() const
    {
        return axis;
    }

    float getValue() const
    {
        return value;
    }

    void setValue(float value)
    {
        if (value < minValue)
            value = minValue;

        if (value > maxValue)
            value = maxValue;

        this->value = value;
    }

    float getMinValue() const
    {
        return minValue;
    }

    float getMaxValue() const
    {
        return maxValue;
    }

    glm::mat4 getTransform() const
    {
        glm::vec3 rotationAxis;

        switch (axis)
        {
        case Axis::X:
            rotationAxis = glm::vec3(1.0f, 0.0f, 0.0f);
            break;

        case Axis::Y:
            rotationAxis = glm::vec3(0.0f, 1.0f, 0.0f);
            break;

        case Axis::Z:
            rotationAxis = glm::vec3(0.0f, 0.0f, 1.0f);
            break;
        }

        return glm::rotate(
            glm::mat4(1.0f),
            value,
            rotationAxis
        );
    }
};