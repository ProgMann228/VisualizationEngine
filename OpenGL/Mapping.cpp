#include <iostream>

#include "Mapping.h"

void Mapping::addEntry(const MappingEntry& entry)
{
    entries.push_back(entry);
}

void Mapping::apply(const CPGOutput& output, KinematicModel& model) const
{

    for (const auto& entry : entries)
    {
        if (entry.signalIndex < 0 || entry.signalIndex >= output.values.size()) {
            continue;
        }
        if (entry.jointId < 0 || entry.jointId >= static_cast<int>(model.getJointCount()))
        {
            continue;
        }

        float value = output.values[entry.signalIndex] * entry.scale + entry.offset;

        model.getJoint(entry.jointId).setValue(value);
    }

}

int Mapping::getEntryCount() const
{
    return static_cast<int>(entries.size());
}