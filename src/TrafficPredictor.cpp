#include "TrafficPredictor.h"

#include <algorithm>

using namespace std;

double TrafficPredictor::predictTraffic(
    double baseTraffic,
    RoadType roadType,
    int hour,
    bool isWeekend) const {

    double traffic = baseTraffic;

    const bool isLateNight = hour >= 22 || hour <= 5;
    const bool isWeekdayMorningRush =
        !isWeekend && hour >= 7 && hour <= 10;

    const bool isWeekdayEveningRush =
        !isWeekend && hour >= 17 && hour <= 20;

    if (isWeekdayMorningRush) {
        traffic += 3.0;

        switch (roadType) {
        case RoadType::MainRoad:
            traffic += 1.5;
            break;

        case RoadType::MarketRoad:
            traffic += 2.0;
            break;

        case RoadType::SchoolZone:
            traffic += 4.0;
            break;

        case RoadType::Highway:
            traffic += 1.0;
            break;

        default:
            break;
        }
    }

    if (isWeekdayEveningRush) {
        traffic += 3.5;

        switch (roadType) {
        case RoadType::MainRoad:
            traffic += 2.0;
            break;

        case RoadType::MarketRoad:
            traffic += 3.0;
            break;

        case RoadType::LocalRoad:
            traffic += 1.0;
            break;

        case RoadType::Highway:
            traffic += 1.5;
            break;

        default:
            break;
        }
    }

    if (!isWeekend &&
        roadType == RoadType::SchoolZone &&
        hour >= 7 &&
        hour <= 9) {
        traffic += 4.0;
    }

    if (!isWeekend &&
        roadType == RoadType::SchoolZone &&
        hour >= 13 &&
        hour <= 15) {
        traffic += 3.0;
    }

    if (isWeekend &&
        roadType == RoadType::MarketRoad &&
        hour >= 11 &&
        hour <= 21) {
        traffic += 4.0;
    }

    if (isWeekend &&
        roadType == RoadType::MainRoad &&
        hour >= 12 &&
        hour <= 20) {
        traffic += 1.5;
    }

    if (isWeekend &&
        roadType == RoadType::Highway &&
        hour >= 10 &&
        hour <= 13) {
        traffic += 1.0;
    }

    if (isWeekend &&
        roadType == RoadType::SchoolZone) {
        traffic -= 1.5;
    }

    if (isLateNight) {
        traffic -= 2.0;
    }

    if (roadType == RoadType::Highway) {
        traffic -= 0.5;
    }

    if (isLateNight &&
        roadType == RoadType::Highway) {
        traffic -= 0.5;
    }

    return max(1.0, min(15.0, traffic));
}