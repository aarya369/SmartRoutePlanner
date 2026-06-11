#include "RoutePlanner.h"

RoutePlanner::RoutePlanner(const Graph& graph)
    : graph(graph)
{
}
RouteResult RoutePlanner::shortestPath(
    const std::string& source,
    const std::string& destination,
    RoutePreference preference,
    RouteAlgorithm algorithm,
    const TrafficContext& trafficContext) const
{
    return graph.shortestPath(
        source,
        destination,
        preference,
        algorithm,
        trafficContext);
}

std::vector<RouteResult> RoutePlanner::topAlternativeRoutes(
    const std::string& source,
    const std::string& destination,
    RoutePreference preference,
    RouteAlgorithm algorithm,
    const TrafficContext& trafficContext,
    int maxRoutes) const
{
    return graph.topAlternativeRoutes(
        source,
        destination,
        preference,
        algorithm,
        trafficContext,
        maxRoutes);
}

std::vector<RouteResult> RoutePlanner::findRoutes(
    const std::string& source,
    const std::string& destination,
    RoutePreference preference,
    RouteAlgorithm algorithm,
    const TrafficContext& trafficContext,
    int maxRoutes) const
{
    return graph.topAlternativeRoutes(
        source,
        destination,
        preference,
        algorithm,
        trafficContext,
        maxRoutes);
}