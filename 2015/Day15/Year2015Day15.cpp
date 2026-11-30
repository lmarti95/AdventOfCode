#include "Year2015Day15.h"
#include "../../Shared/ReadHelper.h"
#include "../../Shared/StringHelper.h"

#include <iostream>
#include <numeric>

struct Ingredient {
    int capacity;
    int durability;
    int flavor;
    int texture;
    int calories;
};

std::vector<Ingredient> ingredients;
Ingredient CreateIngredient(std::string line);
int CalculateCookie(std::vector<int>& values);
void GetNext(std::vector<int>& values);
bool CaloriesCheck(std::vector<int>& values, int expectedCalories);

void Year2015Day15::Run(std::string filenamePath) {
    RunPart1(filenamePath);
    RunPart2(filenamePath);
}

void Year2015Day15::RunPart1(std::string filenamePath) {
    std::cout << "Part 1" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;

    for (auto& line : lines) {
        ingredients.push_back(CreateIngredient(line));
    }

    std::vector<int> values;
    for (int i = 0; i <ingredients.size(); i++) {
        values.push_back(0);
    }

    while (values[0] != 100) {
        if (std::accumulate(values.begin(), values.end(), 0) > 100) {
            GetNext(values);
            continue;
        }
        result = std::max(result, CalculateCookie(values));
        GetNext(values);
    }

    result = std::max(result, CalculateCookie(values));

    std::cout << "Result: " << result << std::endl;
}

void Year2015Day15::RunPart2(std::string filenamePath) {
    std::cout << std::endl << "Part 2" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;
    ingredients.clear();

    for (auto& line : lines) {
        ingredients.push_back(CreateIngredient(line));
    }

    std::vector<int> values;
    for (int i = 0; i <ingredients.size(); i++) {
        values.push_back(0);
    }

    while (values[0] != 100) {
        if (std::accumulate(values.begin(), values.end(), 0) > 100) {
            GetNext(values);
            continue;
        }
        if (!CaloriesCheck(values, 500)) {
            GetNext(values);
            continue;
        }
        result = std::max(result, CalculateCookie(values));
        GetNext(values);
    }

    result = std::max(result, CalculateCookie(values));

    std::cout << "Result: " << result << std::endl;
}

Ingredient CreateIngredient(std::string line) {
    Ingredient ingredient;
    auto parts = StringHelper::SplitString(line, ",");
    ingredient.capacity = std::stoi(parts[0].substr(parts[0].size()-2));
    ingredient.durability = std::stoi(parts[1].substr(parts[1].size()-2));
    ingredient.flavor = std::stoi(parts[2].substr(parts[2].size()-2));
    ingredient.texture = std::stoi(parts[3].substr(parts[3].size()-2));
    ingredient.calories = std::stoi(parts[4].substr(parts[4].size()-2));

    return ingredient;
}

int CalculateCookie(std::vector<int>& values) {
    int capacity = 0;
    int durability = 0;
    int flavor = 0;
    int texture = 0;
    for (int i = 0; i < values.size(); i++) {
        capacity += ingredients[i].capacity*values[i];
        durability += ingredients[i].durability*values[i];
        flavor += ingredients[i].flavor*values[i];
        texture += ingredients[i].texture*values[i];
    }

    if (std::min(capacity, durability) <= 0 || std::min(flavor, texture) <= 0) {
        return 0;
    }

    return capacity*durability*flavor*texture;
}

void GetNext(std::vector<int>& values) {
    int max = 100;
    for (int i = 0; i < values.size()-1; i++) {
        max -= values[i];
    }
    values[values.size()-1]++;
    if (values[values.size()-1] > max) {
        values[values.size()-1] = 0;
        values[values.size()-2]++;
        for (int i = values.size()-2; i > -1; i--) {
            if (values[i] > 100) {
                values[i] = 0;
                if (i > 0) {
                    values[i-1]++;
                }
            }
            else {
                break;
            }
        }
    }
}

bool CaloriesCheck(std::vector<int>& values, int expectedCalories) {
    int calories = 0;
    for (int i = 0; i < values.size(); i++) {
        calories += ingredients[i].calories*values[i];
    }

    return calories == expectedCalories;
}