#pragma once

#include <string>

#include <map>

class ExperienceChecker
{
private:
public:
    std::map<int,int> loadFromFileExp(const std::string &path);
};
class ExpTable{
    private:
std::string path = "data/Experience.json";
ExperienceChecker experienceChecker;
public:
    const std::string &expPath()const{
        return path;
    }
    std::map<int,int> requiredExpTest(){
        return experienceChecker.loadFromFileExp(path);
    }

};
