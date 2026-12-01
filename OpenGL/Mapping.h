#pragma once

#define _USE_MATH_DEFINES

#include <vector>
#include <cmath>

#include "CPGOutput.h"
#include "KinematicModel.h"

struct MappingEntry
{
    int signalIndex;
    int jointId;

    float scale = 1.0f;
    float offset = 0.0f;
};

class Mapping {

private:

    std::vector<MappingEntry> entries;

public:

    void addEntry(const MappingEntry& entry);

    void apply(const CPGOutput& output, KinematicModel& model) const;

    int getEntryCount() const;
};
