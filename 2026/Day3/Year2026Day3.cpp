#include "Year2026Day3.h"
#include "../../Shared/ReadHelper.h"
#include "../../Shared/StringHelper.h"

#include <iostream>

int GetSquaresFromCords(std::vector<std::string>& lines, int i, int j);
int GetSquaresFromCordsRotate(std::vector<std::string>& lines, int i, int j);

void Year2026Day3::Run(std::string filenamePath) {
    RunPart1(filenamePath);
    RunPart2(filenamePath);
}

void Year2026Day3::RunPart1(std::string filenamePath) {
    std::cout << "Part 1" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;

    for (int i = 0; i < lines.size(); i++) {
        for (int j = 0; j < lines[i].size(); j++) {
            result+=GetSquaresFromCords(lines, i, j);
        }
    }

    std::cout << "Result: " << result << std::endl;
}

void Year2026Day3::RunPart2(std::string filenamePath) {
    std::cout << std::endl << "Part 2" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;

    for (int i = 0; i < lines.size(); i++) {
        for (int j = 0; j < lines[i].size(); j++) {
            result+=GetSquaresFromCordsRotate(lines, i, j);
        }
    }

    std::cout << "Result: " << result << std::endl;
}

int GetSquaresFromCords(std::vector<std::string>& lines, int i, int j) {
    if (lines[i][j] != '#') {
        return 0;
    }

    int count = 0;

    for (int k = 1; (i+k) < std::min(lines.size(), lines[i].size()) && (j+k) < std::min(lines.size(), lines[i].size())
        ; k++) {
        if (lines[i+k][j+k] == '#' && lines[i+k][j] == '#' && lines[i][j+k] == '#') {
            count++;
        }
    }
    return count;
}

int GetSquaresFromCordsRotate(std::vector<std::string>& lines, int i, int j) {
    if (lines[i][j] != '#') {
        return 0;
    }

    int count = 0;
    for (int k = 0; k < lines.size(); k++) {
        if (i+k >= lines.size()) {
            continue;
        }
        for (int l = 1; l < lines[i+k].size(); l++) {
            if (j+l >= lines.size()) {
                continue;
            }

            std::pair<int, int> cord1 = {i+k, j+l};
            std::pair<int, int> cord2 = {cord1.first+l, cord1.second-k};
            std::pair<int, int> cord3 = {cord2.first-k, cord2.second-l};

            if (cord1.first < 0 || cord2.first < 0 || cord3.first < 0) {
                continue;
            }

            if (cord1.second < 0 || cord2.second < 0 || cord3.second < 0) {
                continue;
            }

            if (cord1.first >= lines.size() || cord2.first >= lines.size() || cord3.first >= lines.size()) {
                continue;
            }

            if (cord1.second >= lines[0].size() || cord2.second >= lines[0].size() || cord3.second >= lines[0].size()) {
                continue;
            }

            if (lines[cord1.first][cord1.second] == '#' && lines[cord2.first][cord2.second] == '#' && lines[cord3.first][cord3.second] == '#') {
                count++;
            }
        }
    }

    return count;
}