#pragma once

#define _USE_MATH_DEFINES

#include <vector>
#include <cmath>

#include "CPGOutput.h"

//CPG Interface
class ICPG {

public:
    virtual ~ICPG() = default; //destructor

    virtual void step(float dt) = 0;
    virtual CPGOutput getOutput() const = 0;


};