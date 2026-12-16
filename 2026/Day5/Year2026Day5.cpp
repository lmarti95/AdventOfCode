#include "Year2026Day5.h"
#include "../../Shared/ReadHelper.h"
#include "../../Shared/StringHelper.h"

#include <iostream>
#include <set>
#include <sstream>

enum class ButtonOperation{Value, Multiply, Divide, Replace, Octal, Backspace};

class Button {
public:
    ButtonOperation operation;
    int value1 = -1;
    int value2 = -1;
};

void FillSet(std::vector<Button>& buttons);
void FillSetPart2(std::vector<Button>& buttons);
Button CreateButton(std::string input);
int ButtonPush(Button& button, int input);

std::set<int> possibleNumbers;

void Year2026Day5::Run(std::string filenamePath) {
    RunPart1(filenamePath);
    RunPart2(filenamePath);
}

void Year2026Day5::RunPart1(std::string filenamePath) {
    std::cout << "Part 1" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;

    auto linesParts = StringHelper::SplitString(lines[0], " ");

    std::vector<Button> buttons;

    for (auto& linePart : linesParts) {
        buttons.push_back(CreateButton(linePart));
    }

    possibleNumbers.emplace(0);

    FillSet(buttons);

    for (int possibleNumber : possibleNumbers) {
        result += possibleNumber;
    }

    std::cout << "Result: " << result << std::endl;
}

void Year2026Day5::RunPart2(std::string filenamePath) {
    std::cout << std::endl << "Part 2" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;

    auto linesParts = StringHelper::SplitString(lines[0], " ");

    std::vector<Button> buttons;

    for (auto& linePart : linesParts) {
        buttons.push_back(CreateButton(linePart));
    }

    possibleNumbers.emplace(0);

    FillSetPart2(buttons);

    for (int possibleNumber : possibleNumbers) {
        result += possibleNumber;
    }

    std::cout << "Result: " << result << std::endl;
}

void FillSet(std::vector<Button>& buttons) {
    std::set<int> tempResult;
    for (int i = 0; i < 3; i++) {
        for (int input : possibleNumbers) {
            for (auto& button : buttons) {
                tempResult.emplace(ButtonPush(button, input));
            }
        }
        possibleNumbers.merge(tempResult);
        tempResult.clear();
    }
}

void FillSetPart2(std::vector<Button>& buttons) {
    std::set<int> tempResult;
    std::set<int> tempResult2;
    while (true) {
        for (int input : possibleNumbers) {
            for (auto& button : buttons) {
                int buttonPushResult = ButtonPush(button, input);
                if (buttonPushResult > 9999) {
                    continue;
                }
                tempResult.emplace(buttonPushResult);
            }
        }
        if (tempResult == tempResult2) {
            break;
        }

        tempResult2.clear();
        tempResult2.insert(tempResult.begin(), tempResult.end());
        possibleNumbers.merge(tempResult);
        tempResult.clear();
    }
}

Button CreateButton(std::string input) {
    Button button;
    if (input == "[bksp]") {
        button.operation = ButtonOperation::Backspace;
        return button;
    }
    if (input == "[oct]") {
        button.operation = ButtonOperation::Octal;
        return button;
    }

    if (input.substr(0,2) == "[/") {
        button.operation = ButtonOperation::Divide;
        button.value1 = std::stoi(input.substr(2, input.length()-3));
        return button;
    }

    if (input.substr(0,2) == "[*") {
        button.operation = ButtonOperation::Multiply;
        button.value1 = std::stoi(input.substr(2, input.length()-3));
        return button;
    }

    auto inputParts = StringHelper::SplitString(input, "->");
    if (inputParts.size() == 1) {
        button.operation = ButtonOperation::Value;
        button.value1 = std::stoi(input.substr(1, input.size() -2));
        return button;
    }

    button.operation = ButtonOperation::Replace;
    button.value1 = std::stoi(inputParts[0].substr(1));
    button.value2 = std::stoi(inputParts[1].substr(0, inputParts[1].length()-1));
    return button;
}

int ButtonPush(Button& button, int input) {
    switch (button.operation) {
        case ButtonOperation::Value: {
            if (input == 0) {
                return button.value1;
            }
            return input*10+button.value1;
        }
        case ButtonOperation::Backspace : {
            if (input < 10) {
                return 0;
            }
            return input / 10;
        }
        case ButtonOperation::Divide : {
            if (input == 0) {
                return  0;
            }
            return input / button.value1;
        }
        case ButtonOperation::Multiply : {
            return input*button.value1;
        }
        case ButtonOperation::Replace : {
            std::string temp = std::to_string(input);
            int result = 0;
            for (char c : temp) {
                if (c - '0' == button.value1) {
                    result = result * 10 + button.value2;
                }
                else {
                    result = result * 10 + (c - '0');
                }
            }
            return result;
        }
        case ButtonOperation::Octal : {
            std::ostringstream result;
            result << std::oct << input;

            return std::stoi(result.str());
        }
    }
}