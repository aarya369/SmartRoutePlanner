#ifndef TRAFFIC_PREDICTOR_H
#define TRAFFIC_PREDICTOR_H

enum class RoadType {
    Highway,
    MainRoad,
    MarketRoad,
    SchoolZone,
    LocalRoad
};

class TrafficPredictor {
public:
    double predictTraffic(
        double baseTraffic,
        RoadType roadType,
        int hour,
        bool isWeekend) const;
};

#endif