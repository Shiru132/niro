#pragma once

#include <string>
#include <memory>
#include <map>
class ExperienceChecker
{
private:
public:
    std::map<int,int> loadFromFileExp(const std::string &path);
};