#include "Year2026Day2.h"
#include "../../Shared/ReadHelper.h"
#include "../../Shared/StringHelper.h"

#include <iostream>
#include <map>

int GetTravelledDistance(char currentPos, char nextPos);
std::string waypointPattern = "roygbvroygbv";

void Year2026Day2::Run(std::string filenamePath) {
    RunPart1(filenamePath);
    RunPart2(filenamePath);
}

void Year2026Day2::RunPart1(std::string filenamePath) {
    std::cout << "Part 1" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;

    char currentPos = 'r';
    for (auto nextPos : lines[0]) {
        result+= GetTravelledDistance(currentPos, nextPos);
        currentPos = nextPos;
    }

    std::cout << "Result: " << result << std::endl;
}

void Year2026Day2::RunPart2(std::string filenamePath) {
    std::cout << std::endl << "Part 2" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;

    std::map<char, int> letterCount;

    for (char c : lines[0]) {
        letterCount[c]++;
    }

    int prevPos = 0;
    std::string pattern = "rvbgyo";
    for (int i = 0; i < pattern.size(); i++) {
        if (i == 0) {
            result+=(letterCount[pattern[i]])*6;
            continue;
        }

        if (letterCount[pattern[i]] > 0) {
            result += 6 - i + prevPos;
            prevPos = i;

            result+=(letterCount[pattern[i]]-1)*6;
        }
    }


    std::cout << "Result: " << result << std::endl;
}

int GetTravelledDistance(char currentPos, char nextPos) {
    std::string shortPattern = waypointPattern.substr(waypointPattern.find(currentPos)+1);
    return shortPattern.find(nextPos)+1;
}