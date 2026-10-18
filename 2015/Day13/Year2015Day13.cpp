#include "Year2015Day13.h"
#include "../../Shared/ReadHelper.h"
#include "../../Shared/StringHelper.h"

#include <iostream>
#include <map>
#include <set>

std::map<std::string, int> HappinessValues;

int CalculateHappiness(std::string table);

void Year2015Day13::Run(std::string filenamePath) {
    RunPart1(filenamePath);
    RunPart2(filenamePath);
}

void Year2015Day13::RunPart1(std::string filenamePath) {
    std::cout << "Part 1" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);

    std::set<std::string> names;

    for (auto& line : lines) {
        auto parts = StringHelper::SplitString(line, " ");
        int value = std::stoi(parts[3]);
        if (parts[2] == "lose") {
            value *= -1;
        }

        names.emplace(parts[0].substr(0,1));
        names.emplace(parts[10].substr(0,1));

        HappinessValues[parts[0].substr(0,1)+parts[10].substr(0,1)] += value;
        HappinessValues[parts[10].substr(0,1)+parts[0].substr(0,1)] += value;
    }

    std::string table;

    for (auto& name : names) {
        table += name;
    }

    int maxHappinness = CalculateHappiness(table);

    while (std::next_permutation(table.begin(), table.end())) {
        maxHappinness = std::max(maxHappinness, CalculateHappiness(table));
    }

    std::cout << "Result: " << maxHappinness << std::endl;
}

void Year2015Day13::RunPart2(std::string filenamePath) {
    std::cout << std::endl << "Part 2" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);

    std::set<std::string> names;
    HappinessValues.clear();

    for (auto& line : lines) {
        auto parts = StringHelper::SplitString(line, " ");
        int value = std::stoi(parts[3]);
        if (parts[2] == "lose") {
            value *= -1;
        }

        names.emplace(parts[0].substr(0,1));
        names.emplace(parts[10].substr(0,1));

        HappinessValues[parts[0].substr(0,1)+parts[10].substr(0,1)] += value;
        HappinessValues[parts[10].substr(0,1)+parts[0].substr(0,1)] += value;
    }

    std::string table;

    for (auto& name : names) {
        table += name;
        HappinessValues[name+'Z'] = 0;
        HappinessValues['Z'+name] = 0;
    }

    table+='Z';

    int maxHappinness = CalculateHappiness(table);

    while (std::next_permutation(table.begin(), table.end())) {
        maxHappinness = std::max(maxHappinness, CalculateHappiness(table));
    }

    std::cout << "Result: " << maxHappinness << std::endl;
}

int CalculateHappiness(std::string table) {;
    int count = HappinessValues[table[0]+std::string(1, table[table.length()-1])];
    for (int i = 0; i < table.length()-1; i++) {
        count += HappinessValues[table[i]+std::string(1, table[i+1])];
    }

    return count;
}