#include "Year2015Day14.h"
#include "../../Shared/ReadHelper.h"
#include "../../Shared/StringHelper.h"

#include <iostream>

enum class ReindeerStatus {Flying, Resting};

struct Reindeer {
    int speed;
    int flightTime;
    int restPeriod;
    int traveledDistance;
    int timeRemaining;
    ReindeerStatus currentStatus;
    int points = 0;
};

Reindeer CreateReindeer(std::string line);
void CalculateTraveledDistance(Reindeer& reindeer, int time);
void IncrementReindeer (Reindeer& reindeer);
void AllocatePoint(std::vector<Reindeer>& reindeers);

void Year2015Day14::Run(std::string filenamePath) {
    RunPart1(filenamePath);
    RunPart2(filenamePath);
}

void Year2015Day14::RunPart1(std::string filenamePath) {
    std::cout << "Part 1" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;

    std::vector<Reindeer> reindeers;

    for (auto& line : lines) {
        reindeers.push_back(CreateReindeer(line));
    }

    for (auto& reindeer : reindeers) {
        CalculateTraveledDistance(reindeer, 2503);
        result = std::max(result, reindeer.traveledDistance);
    }

    std::cout << "Result: " << result << std::endl;
}

void Year2015Day14::RunPart2(std::string filenamePath) {
    std::cout << std::endl << "Part 2" << std::endl;
    auto lines = ReadHelper::ReadLines(filenamePath);
    int result = 0;

    std::vector<Reindeer> reindeers;

    for (auto& line : lines) {
        reindeers.push_back(CreateReindeer(line));
    }

    for (int i = 0; i < 2503; i++) {
        for (auto& reindeer : reindeers) {
            IncrementReindeer(reindeer);
        }
        AllocatePoint(reindeers);
    }

    for (auto& reindeer : reindeers) {
        result = std::max(result, reindeer.points);
    }

    std::cout << "Result: " << result << std::endl;
}

Reindeer CreateReindeer(std::string line) {
    auto parts = StringHelper::SplitString(line, " ");
    Reindeer reindeer;
    reindeer.speed = std::stoi(parts[3]);
    reindeer.flightTime = std::stoi(parts[6]);
    reindeer.restPeriod = std::stoi(parts[13]);

    reindeer.currentStatus = ReindeerStatus::Flying;
    reindeer.timeRemaining = reindeer.flightTime;

    return reindeer;
}

void CalculateTraveledDistance(Reindeer& reindeer, int time) {
    int reindeerTotalTime = reindeer.flightTime+reindeer.restPeriod;
    int fullLaps = time / reindeerTotalTime;
    int remainder = time - fullLaps * reindeerTotalTime;
    reindeer.traveledDistance = fullLaps*reindeer.speed*reindeer.flightTime + std::min(remainder, reindeer.flightTime)*reindeer.speed;
}

void IncrementReindeer (Reindeer& reindeer) {
    if (reindeer.currentStatus == ReindeerStatus::Resting) {
        reindeer.timeRemaining--;
        if (reindeer.timeRemaining == 0) {
            reindeer.currentStatus = ReindeerStatus::Flying;
            reindeer.timeRemaining = reindeer.flightTime;
        }
        return;
    }

    reindeer.traveledDistance += reindeer.speed;
    reindeer.timeRemaining--;
    if (reindeer.timeRemaining == 0) {
        reindeer.timeRemaining = reindeer.restPeriod;
        reindeer.currentStatus = ReindeerStatus::Resting;
    }
}

void AllocatePoint(std::vector<Reindeer>& reindeers) {
    int maxDistance = 0;
    std::vector<int> maxDistanceReindeers;

    for (int i = 0; i < reindeers.size(); i++) {
        if (maxDistance == reindeers[i].traveledDistance) {
            maxDistanceReindeers.push_back(i);
        }
        if (maxDistance < reindeers[i].traveledDistance) {
            maxDistanceReindeers.clear();
            maxDistanceReindeers.push_back(i);

            maxDistance = reindeers[i].traveledDistance;
        }
    }

    for (auto reindeerPosition : maxDistanceReindeers) {
        reindeers[reindeerPosition].points++;
    }
}