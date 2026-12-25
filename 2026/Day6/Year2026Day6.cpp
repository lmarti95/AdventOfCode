#include "Year2026Day6.h"
#include "../../Shared/ReadHelper.h"
#include "../../Shared/StringHelper.h"

#include <iostream>
#include <set>

class Light {
public:
    int id;
    std::set<int> connectedLights;
    bool included = false;
};

Light* CreateLight(std::string& input);
Light* FindFirstNotConnected(int id1, int id2);
Light* FindSideLightNotConnected(int id);
Light* FindCorner();
Light* FindLight(int id);

void HandlePositioning(std::vector<std::vector<Light*>>& grid, int fromI, int fromJ, int toI, int toJ);
std::vector<std::vector<Light*>> RotateGrid(std::vector<std::vector<Light*>> grid);
void FlipGrid(std::vector<std::vector<Light*>>& grid);
void Print(std::vector<std::vector<Light*>> grid);
void StopAtCorrectGrid(int& i, int& j);

std::set<Light*> lights;
std::vector<std::vector<Light*>> grid;

void Year2026Day6::Run(std::string filenamePath) {
    RunPart1(filenamePath);
    RunPart2(filenamePath);
}

void Year2026Day6::RunPart1(std::string filenamePath) {
    std::cout << "Part 1" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;

    for (auto& line : lines) {
        lights.emplace(CreateLight(line));
    }

    Light* corner = FindCorner();

    corner->included = true;

    grid.push_back(std::vector<Light*>{});
    grid[0].push_back(corner);

    int fromI = 0;
    int fromJ = 1;

    int toI = 1;
    int toJ = 0;

    bool topPartGoingRight = true;
    bool bottomPartGoingDown = true;

    while (fromI != toI && fromJ != toJ) {
        Light* light = nullptr;
        if (topPartGoingRight) {
            light = FindSideLightNotConnected(grid[fromI][fromJ-1]->id);
            if (light->connectedLights.size() == 2) {
                topPartGoingRight = false;
            }
        }
        else {
            light = FindSideLightNotConnected(grid[fromI-1][fromJ]->id);
        }

        light->included = true;
        grid[fromI].push_back(light);

        HandlePositioning(grid, fromI+1, fromJ-1, toI, toJ);

        if (bottomPartGoingDown) {
            light = FindSideLightNotConnected(grid[toI-1][toJ]->id);
            if (light->connectedLights.size() == 2) {
                bottomPartGoingDown = false;
            }
            grid.push_back(std::vector<Light*>{});
        }
        else {
            light = FindSideLightNotConnected(grid[toI][toJ-1]->id);
        }

        light->included = true;
        grid[toI].push_back(light);

        if (topPartGoingRight) {
            fromJ++;
        }
        else {
            fromI++;
        }

        if (bottomPartGoingDown) {
            toI++;
        }
        else {
            toJ++;
        }
    }

    Light* light = FindSideLightNotConnected(grid[fromI-1][fromJ]->id);
    light->included = true;
    grid[fromI].push_back(light);

    result = grid[grid.size()/2][grid[0].size()/2]->id;

    std::cout << "Result: " << result << std::endl;
}

void Year2026Day6::RunPart2(std::string filenamePath) {
    std::cout << std::endl << "Part 2" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);

    bool found = false;
    int offsetI = 0;
    int offsetJ = 0;

    StopAtCorrectGrid(offsetI, offsetJ);

    int cordI = 0;
    int cordJ = 0;

    for (int i = 0; i < grid.size(); i++) {
        if (cordI != 0) {
            break;
        }
        for (int j = 0; j < grid[i].size(); j++) {
            if (grid[i][j]->id == 2026) {
                cordI = i + offsetI;
                cordJ = j + offsetJ;
                break;
            }
        }
    }

    for (auto light : lights) {
        delete light;
    }

    std::cout << "Result: "<< cordI << "," << cordJ << std::endl;
}

void HandlePositioning(std::vector<std::vector<Light*>>& grid, int fromI, int fromJ, int toI, int toJ) {

    while (fromI < toI && fromJ > toJ) {

        Light* light = FindFirstNotConnected(grid[fromI-1][fromJ]->id, grid[fromI][fromJ-1]->id);
        light->included = true;
        grid[fromI].push_back(light);

        fromI++;
        fromJ--;
    }
}

Light* CreateLight(std::string& input) {
    auto parts = StringHelper::SplitString(input, "-");

    Light* light = FindLight(std::stoi(parts[0]));
    if (light == nullptr) {
        light = new Light();
        light->id = std::stoi(parts[0]);
    }

    auto connectedLights = StringHelper::SplitString(parts[1], ",");
    for (auto& connectedLight : connectedLights) {
        light->connectedLights.emplace(std::stoi(connectedLight));
        Light* connectedLightObject = FindLight(std::stoi(connectedLight));

        if (connectedLightObject == nullptr) {
            connectedLightObject = new Light();
            connectedLightObject->id = std::stoi(connectedLight);
            lights.emplace(connectedLightObject);
        }

        connectedLightObject->connectedLights.emplace(light->id);
    }

    return light;
}

Light* FindFirstNotConnected(int id1, int id2) {
    for (auto light : lights) {
        if (!light->included && light->connectedLights.contains(id1) && light->connectedLights.contains(id2)) {
            return light;
        }
    }
    return nullptr;
}

Light* FindSideLightNotConnected(int id) {
    for (auto light : lights) {
        if (!light->included && light->connectedLights.contains(id) && light->connectedLights.size() < 4) {
            return light;
        }
    }
    return nullptr;
}

Light* FindCorner() {
    for (auto light : lights) {
        if (light->connectedLights.size() == 2) {
            return light;
        }
    }

    return nullptr;
}

Light* FindLight(int id) {
    for (auto& light : lights) {
        if (light->id == id) {
            return light;
        }
    }

    return nullptr;
}

void FlipGrid(std::vector<std::vector<Light*>>& grid) {
    for (int i = 0; i < grid.size(); i++) {
        for (int j = i; j < grid[i].size(); j++) {
            std::swap(grid[i][j], grid[j][i]);
        }
    }
}

std::vector<std::vector<Light*>> RotateGrid(std::vector<std::vector<Light*>> grid) {
    std::vector<std::vector<Light*>> newGrid;
    for (int i = 0; i < grid.size(); i++) {
        newGrid.push_back(std::vector<Light*>{});
        for (int j = grid[0].size()-1; j > -1; j--) {
            newGrid[i].push_back(grid[i][j]);
        }
    }

    return newGrid;
}

void Print(std::vector<std::vector<Light*>> grid) {
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            std::cout << grid[i][j]->id << " ";
        }
        std::cout << std::endl;
    }
}

void StopAtCorrectGrid(int& i, int& j) {
    for (i = 16; i < 30; i++) {
        for (j = 19; j < 31 ; j ++) {
            for (int k = 0; k < 5; k++) {
                if (grid[47-i][30-j]->id == 1 && grid[29-i][59-j]->id == 2 && grid[56-i][35-j]->id == 3) {
                    return;
                }

                FlipGrid(grid);

                if (grid[47-i][30-j]->id == 1 && grid[29-i][59-j]->id == 2 && grid[56-i][35-j]->id == 3) {
                    return;
                }

                grid = RotateGrid(grid);
            }
        }
    }
}