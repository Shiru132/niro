#pragma once
#include "classes/ClassDefinition.h"
#include "core/Types.h"

#include <string>
#include <unordered_map>
#include <vector>

class ClassRegistry
{
private:
    std::unordered_map<ClassId, ClassDefinition, ClassIdHash> classRegistry;

public:
    ClassRegistry(const std::vector<ClassDefinition>& Classs);
    void add(const ClassDefinition& ClassDefinition);

    const ClassDefinition& getClassDefinition(const ClassId& classId) const;
};
