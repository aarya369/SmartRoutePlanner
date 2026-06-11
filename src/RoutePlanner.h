#ifndef ROUTE_PLANNER_H
#define ROUTE_PLANNER_H

#include "Graph.h"

class RoutePlanner {
public:
    explicit RoutePlanner(const Graph& graph);

    RouteResult shortestPath(
        const std::string& source,
        const std::string& destination,
        RoutePreference preference,
        RouteAlgorithm algorithm,
        const TrafficContext& trafficContext) const;
    
    std::vector<RouteResult> topAlternativeRoutes(
    const std::string& source,
    const std::string& destination,
    RoutePreference preference,
    RouteAlgorithm algorithm,
    const TrafficContext& trafficContext,
    int maxRoutes) const;

    std::vector<RouteResult> findRoutes(
    const std::string& source,
    const std::string& destination,
    RoutePreference preference,
    RouteAlgorithm algorithm,
    const TrafficContext& trafficContext,
    int maxRoutes) const;

private:
    const Graph& graph;
};

#endif