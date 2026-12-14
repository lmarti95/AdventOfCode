#include "Year2026Day4.h"
#include "../../Shared/ReadHelper.h"
#include "../../Shared/StringHelper.h"

#include <iostream>
#include <set>

int CalculateShortestSequence(std::string input);
int GetShortestSequence(std::string input);
std::string FillInCharacter(std::string input, std::string characters);
void GetNextPermutation(std::string& wildCardOnes, std::string characters);

int Process(std::string input);

void Year2026Day4::Run(std::string filenamePath) {
    RunPart1(filenamePath);
    RunPart2(filenamePath);
}

void Year2026Day4::RunPart1(std::string filenamePath) {
    std::cout << "Part 1" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;

    for (auto& line : lines) {
        result += Process(line);
    }

    std::cout << "Result: " << result << std::endl;
}

void Year2026Day4::RunPart2(std::string filenamePath) {
    std::cout << std::endl << "Part 2" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;

    std::string longString = "";

    for (auto& line : lines) {
        longString.append(line);
    }

    result += Process(longString);


    std::cout << "Result: " << result << std::endl;
}

int Process(std::string input) {
    for (int i = 1; i <= input.size(); i++) {
        bool valid = true;
        for (int j = 0; j < i; j++) {
            if (!valid) {
                break;
            }
            char letter = '?';
            for (int k = 0; k+j < input.size(); k+=i) {
                char c = input[k+j];
                if (letter == input[k+j] || input[k+j] == '?') {
                    continue;
                }

                if (letter == '?') {
                    letter = input[k+j];
                    continue;
                }

                valid = false;
                break;
            }
        }

        if (valid) {
            return i;
        }
    }

    return -1;
}