#ifndef GRAPH_H
#define GRAPH_H

#include "TrafficPredictor.h"

#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Node {
    double firstCoordinate;
    double secondCoordinate;
};

enum class CoordinateMode {
    Geographic,
    Planar
};

RoadType parseRoadType(const std::string& text);

std::string roadTypeToString(RoadType roadType);

struct Edge {
    string to;
    double distanceKm;
    double timeMinutes;
    double trafficScore;
    RoadType roadType;
};

enum class RoutePreference {
    Distance,
    Time,
    Balanced
};

enum class RouteAlgorithm {
    Dijkstra,
    AStar
};

struct TrafficContext {
    int hour;
    bool isWeekend;
};

struct RouteResult {
    bool found;

    double totalDistanceKm;
    double totalTimeMinutes;
    double totalTrafficScore;

    double averageTrafficScore;

    double score;

    int stopCount;

    int nodesExpanded;

    vector<string> path;
};

class Graph {
public:
    bool loadFromCsv(const string& filename);
    bool loadNodesFromCsv(const string& filename);
    bool loadEdgesFromCsv(const string& filename);
    void addNode(const string& name, double firstCoordinate, double secondCoordinate);
    public:
    void setCoordinateMode(CoordinateMode mode);
    void addEdge(
    const string& from,
    const string& to,
    double distanceKm,
    double timeMinutes,
    double trafficScore,
    RoadType roadType);
    RouteResult shortestPath(
        const string& source,
        const string& destination,
        RoutePreference preference,
        RouteAlgorithm algorithm,
        const TrafficContext& trafficContext) const;
    vector<RouteResult> topAlternativeRoutes(
        const string& source,
        const string& destination,
        RoutePreference preference,
        RouteAlgorithm algorithm,
        const TrafficContext& trafficContext,
        int maxRoutes) const;
    bool hasNode(const string& node) const;
    vector<string> nodes() const;
    const unordered_map<string, vector<Edge>>& getAdjacencyList() const;
    const unordered_map<string, Node>& getNodeCoordinates() const;
    CoordinateMode getCoordinateMode() const;

private:
    unordered_map<string, vector<Edge>> adjacencyList;
    unordered_map<string, Node> nodeCoordinates;
    CoordinateMode coordinateMode = CoordinateMode::Geographic;

    double heuristic(
        const string& current,
        const string& destination,
        RoutePreference preference) const;
    double predictedTraffic(const Edge& edge, const TrafficContext& trafficContext) const;
    double predictedTime(const Edge& edge, const TrafficContext& trafficContext) const;
    double edgeScore(
        const Edge& edge,
        RoutePreference preference,
        const TrafficContext& trafficContext) const;
    double pathSimilarity(
    const std::vector<std::string>& first,
    const std::vector<std::string>& second) const;
    RouteResult shortestPathWithBlockedEdges(
        const string& source,
        const string& destination,
        RoutePreference preference,
        RouteAlgorithm algorithm,
        const TrafficContext& trafficContext,
        const vector<pair<string, string>>& blockedEdges) const;
    bool isBlockedEdge(
        const string& from,
        const string& to,
        const vector<pair<string, string>>& blockedEdges) const;
    bool edgeExists(
    const string& from,
    const string& to) const;
    TrafficPredictor trafficPredictor;
};

#endif
