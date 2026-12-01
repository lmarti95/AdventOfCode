#include "Year2026Day1.h"
#include "../../Shared/ReadHelper.h"
#include "../../Shared/StringHelper.h"

#include <iostream>
#include <map>

void Year2026Day1::Run(std::string filenamePath) {
    RunPart1(filenamePath);
    RunPart2(filenamePath);
}

void Year2026Day1::RunPart1(std::string filenamePath) {
    std::cout << "Part 1" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);

    std::map<int,int> IdCountMap;

    for (auto line : lines) {
        IdCountMap[std::stoi(line)]++;
    }

    std::vector<std::pair<int,int>> IdCountVector;

    for (auto mapPair : IdCountMap) {
        IdCountVector.push_back(std::make_pair(mapPair.first, mapPair.second));
    }

    std::sort(IdCountVector.begin(), IdCountVector.end(), [](std::pair<int,int> pair1, std::pair<int,int> pair2) {
        return pair1.second > pair2.second;
    });

    int result = 1;
    for (int i = 0; i < 3; i++) {
        result *= IdCountVector[i].first;
    }

    std::cout << "Result: " << result << std::endl;
}

void Year2026Day1::RunPart2(std::string filenamePath) {
    std::cout << std::endl << "Part 2" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);

    std::map<int,int> IdCountMap;

    for (auto line : lines) {
        IdCountMap[std::stoi(line)]++;
    }

    std::vector<std::pair<int,int>> IdCountVector;

    for (auto mapPair : IdCountMap) {
        IdCountVector.push_back(std::make_pair(mapPair.first, mapPair.second));
    }

    std::sort(IdCountVector.begin(), IdCountVector.end(), [](std::pair<int,int> pair1, std::pair<int,int> pair2) {
        return pair1.second < pair2.second;
    });

    int result = 1;
    for (int i = 0; i < 3; i++) {
        result *= IdCountVector[i].first;
    }

    std::cout << "Result: " << result << std::endl;
}
