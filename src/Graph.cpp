#include "Graph.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <limits>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <utility>

using namespace std;

namespace {
const double EarthRadiusKm = 6371.0;
    
string trim(const string& value) {
    size_t start = 0;
    while (start < value.size() && isspace(static_cast<unsigned char>(value[start]))) {
        ++start;
    }

    size_t end = value.size();
    while (end > start && isspace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
    }

    return value.substr(start, end - start);
}

string toLower(string value) {
    transform(value.begin(), value.end(), value.begin(), [](unsigned char character) {
        return static_cast<char>(tolower(character));
    });
    return value;
}

double parseDouble(const string& text, double fallback) {
    const string value = trim(text);
    if (value.empty()) {
        return fallback;
    }

    try {
        return stod(value);
    } catch (const invalid_argument&) {
        return fallback;
    } catch (const out_of_range&) {
        return fallback;
    }
}

double toRadians(double degrees) {
    return degrees * 3.14159265358979323846 / 180.0;
}

double haversineKm(const Node& a, const Node& b) {
    const double lat1 = toRadians(a.firstCoordinate);
    const double lat2 = toRadians(b.firstCoordinate);
    const double deltaLat = toRadians(b.firstCoordinate - a.firstCoordinate);
    const double deltaLon = toRadians(b.secondCoordinate - a.secondCoordinate);

    const double sinLat = sin(deltaLat / 2.0);
    const double sinLon = sin(deltaLon / 2.0);
    const double h = sinLat * sinLat + cos(lat1) * cos(lat2) * sinLon * sinLon;

    return 2.0 * EarthRadiusKm * asin(sqrt(h));
}

double planarDistance(const Node& a, const Node& b) {
    const double deltaFirst = b.firstCoordinate - a.firstCoordinate;
    const double deltaSecond = b.secondCoordinate - a.secondCoordinate;
    return sqrt(deltaFirst * deltaFirst + deltaSecond * deltaSecond);
}


}

RoadType parseRoadType(const string& text) {

    const string value = toLower(trim(text));

    if (value == "highway")
        return RoadType::Highway;

    if (value == "main_road")
        return RoadType::MainRoad;

    if (value == "market_road")
        return RoadType::MarketRoad;

    if (value == "school_zone")
        return RoadType::SchoolZone;

    return RoadType::LocalRoad;
}

string roadTypeToString(RoadType roadType) {

    switch (roadType) {

    case RoadType::Highway:
        return "highway";

    case RoadType::MainRoad:
        return "main_road";

    case RoadType::MarketRoad:
        return "market_road";

    case RoadType::SchoolZone:
        return "school_zone";

    case RoadType::LocalRoad:
        return "local_road";
    }

    return "local_road";
}

bool Graph::loadFromCsv(const string& filename) {
    return loadEdgesFromCsv(filename);
}

bool Graph::loadNodesFromCsv(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    string line;
    getline(file, line);

    stringstream header(line);
    string nameHeader;
    string firstCoordinateHeader;
    string secondCoordinateHeader;
    getline(header, nameHeader, ',');
    getline(header, firstCoordinateHeader, ',');
    getline(header, secondCoordinateHeader, ',');

    const string firstColumn = toLower(trim(firstCoordinateHeader));
    const string secondColumn = toLower(trim(secondCoordinateHeader));
    if (firstColumn == "x" && secondColumn == "y") {
        coordinateMode = CoordinateMode::Planar;
    } else {
        coordinateMode = CoordinateMode::Geographic;
    }

    while (getline(file, line)) {
        if (trim(line).empty()) {
            continue;
        }

        stringstream ss(line);
        string name;
        string firstCoordinateText;
        string secondCoordinateText;

        getline(ss, name, ',');
        getline(ss, firstCoordinateText, ',');
        getline(ss, secondCoordinateText, ',');

        const double firstCoordinate = parseDouble(firstCoordinateText, numeric_limits<double>::quiet_NaN());
        const double secondCoordinate = parseDouble(secondCoordinateText, numeric_limits<double>::quiet_NaN());

        if (trim(name).empty() || isnan(firstCoordinate) || isnan(secondCoordinate)) {
            continue;
        }

        addNode(trim(name), firstCoordinate, secondCoordinate);
    }

    return true;
}

bool Graph::loadEdgesFromCsv(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    string line;
    getline(file, line);

    while (getline(file, line)) {
        if (trim(line).empty()) {
            continue;
        }

        stringstream ss(line);
        string from;
        string to;
        string distanceText;
        string timeText;
        string trafficText;
        string roadType;

        getline(ss, from, ',');
        getline(ss, to, ',');
        getline(ss, distanceText, ',');
        getline(ss, timeText, ',');
        getline(ss, trafficText, ',');
        getline(ss, roadType, ',');

        const double distanceKm = parseDouble(distanceText, -1.0);
        const double timeMinutes = parseDouble(timeText, distanceKm * 2.0);
        const double trafficScore = parseDouble(trafficText, 0.0);

        if (trim(from).empty() || trim(to).empty() || distanceKm <= 0.0 || timeMinutes <= 0.0 || trafficScore < 0.0) {
            continue;
        }

        RoadType parsedRoadType = trim(roadType).empty() ? RoadType::LocalRoad : parseRoadType(roadType);

        addEdge(trim(from), trim(to), distanceKm, timeMinutes, trafficScore, parsedRoadType);
    }

    return true;
}

void Graph::addNode(const string& name, double firstCoordinate, double secondCoordinate) {
    nodeCoordinates[name] = {firstCoordinate, secondCoordinate};
    adjacencyList[name];
}

void Graph::addEdge(
    const string& from,
    const string& to,
    double distanceKm,
    double timeMinutes,
    double trafficScore,
    RoadType roadType) {
    if (edgeExists(from, to)) {
        return;
}
    adjacencyList[from].push_back({to, distanceKm, timeMinutes, trafficScore, roadType});
    adjacencyList[to].push_back({from, distanceKm, timeMinutes, trafficScore, roadType});
}
void Graph::setCoordinateMode(CoordinateMode mode)
{
    coordinateMode = mode;
}

bool Graph::hasNode(const string& node) const {
    return adjacencyList.find(node) != adjacencyList.end();
}
bool Graph::edgeExists(
    const string& from,
    const string& to) const {

    auto it = adjacencyList.find(from);

    if (it == adjacencyList.end()) {
        return false;
    }

    for (const Edge& edge : it->second) {
        if (edge.to == to) {
            return true;
        }
    }

    return false;
}
vector<string> Graph::nodes() const {
    vector<string> result;
    result.reserve(adjacencyList.size());

    for (const auto& nodeAndEdges : adjacencyList) {
        result.push_back(nodeAndEdges.first);
    }

    sort(result.begin(), result.end());
    return result;
}

double Graph::heuristic(
    const string& current,
    const string& destination,
    RoutePreference preference) const {
    const auto currentIt = nodeCoordinates.find(current);
    const auto destinationIt = nodeCoordinates.find(destination);

    if (currentIt == nodeCoordinates.end() || destinationIt == nodeCoordinates.end()) {
        return 0.0;
    }

    const double straightLineKm = coordinateMode == CoordinateMode::Geographic
        ? haversineKm(currentIt->second, destinationIt->second)
        : planarDistance(currentIt->second, destinationIt->second);

    switch (preference) {
        case RoutePreference::Distance:
        return straightLineKm;
        case RoutePreference::Time: {
            constexpr double MaxSpeedKmPerHour = 80.0;
            return (straightLineKm / MaxSpeedKmPerHour) * 60.0;
        }
        case RoutePreference::Balanced: {
            constexpr double MaxSpeedKmPerHour = 80.0;
            const double estimatedTime = (straightLineKm / MaxSpeedKmPerHour) * 60.0;
            return (straightLineKm * 1.5) + (estimatedTime * 0.8);
        }
    }
    return straightLineKm;
}

double Graph::predictedTraffic(const Edge& edge, const TrafficContext& trafficContext) const {
    return trafficPredictor.predictTraffic(
        edge.trafficScore,
        edge.roadType,
        trafficContext.hour,
        trafficContext.isWeekend);
}

double Graph::predictedTime(const Edge& edge, const TrafficContext& trafficContext) const {
    const double traffic = predictedTraffic(edge, trafficContext);
    return edge.timeMinutes * (1.0 + traffic / 10.0);
}

double Graph::edgeScore(
    const Edge& edge,
    RoutePreference preference,
    const TrafficContext& trafficContext) const {
    const double traffic = predictedTraffic(edge, trafficContext);
    const double time = predictedTime(edge, trafficContext);

    switch (preference) {
    case RoutePreference::Distance:
        return edge.distanceKm;
    case RoutePreference::Time:
        return time;
    case RoutePreference::Balanced:
        return (edge.distanceKm * 1.5) + (time * 0.8) + (traffic * 2.0);
    }

    return edge.distanceKm;
}

RouteResult Graph::shortestPath(
    const string& source,
    const string& destination,
    RoutePreference preference,
    RouteAlgorithm algorithm,
    const TrafficContext& trafficContext) const {
    return shortestPathWithBlockedEdges(
        source,
        destination,
        preference,
        algorithm,
        trafficContext,
        {});
}

vector<RouteResult> Graph::topAlternativeRoutes(
    const string& source,
    const string& destination,
    RoutePreference preference,
    RouteAlgorithm algorithm,
    const TrafficContext& trafficContext,
    int maxRoutes) const {
    vector<RouteResult> routes;
    if (maxRoutes <= 0) {
        return routes;
    }

    const RouteResult bestRoute = shortestPath(source, destination, preference, algorithm, trafficContext);
    if (!bestRoute.found) {
        return routes;
    }

    routes.push_back(bestRoute);

    for (size_t i = 0; i + 1 < bestRoute.path.size() && static_cast<int>(routes.size()) < maxRoutes; ++i) {
        vector<pair<string, string>> blockedEdges;
        blockedEdges.push_back({bestRoute.path[i], bestRoute.path[i + 1]});

        RouteResult alternative = shortestPathWithBlockedEdges(
            source,
            destination,
            preference,
            algorithm,
            trafficContext,
            blockedEdges);

        if (!alternative.found) {
            continue;
        }

        bool alreadyFound = false;

        for (const RouteResult& route : routes) {
            if (route.path == alternative.path) {
                alreadyFound = true;
                break;
    }

        const double similarity = pathSimilarity(route.path, alternative.path);
        if (similarity > 0.80) {
            alreadyFound = true;
            break;
    }
}
        if (!alreadyFound) {
            routes.push_back(alternative);
}
    }

    sort(routes.begin(), routes.end(), [](const RouteResult& left, const RouteResult& right) {
        return left.score < right.score;
    });

    return routes;
}

bool Graph::isBlockedEdge(
    const string& from,
    const string& to,
    const vector<pair<string, string>>& blockedEdges) const {
    for (const auto& edge : blockedEdges) {
        if ((edge.first == from && edge.second == to) || (edge.first == to && edge.second == from)) {
            return true;
        }
    }

    return false;
}

RouteResult Graph::shortestPathWithBlockedEdges(
    const string& source,
    const string& destination,
    RoutePreference preference,
    RouteAlgorithm algorithm,
    const TrafficContext& trafficContext,
    const vector<pair<string, string>>& blockedEdges) const {
    const double infinity = numeric_limits<double>::infinity();

    if (!hasNode(source) || !hasNode(destination)) {
        return {false, infinity, infinity, infinity, infinity, infinity, 0, 0, {}};
    }

    unordered_map<string, double> scores;
    unordered_map<string, string> previous;
    unordered_map<string, Edge> previousEdge;

    for (const auto& nodeAndEdges : adjacencyList) {
        scores[nodeAndEdges.first] = infinity;
    }
    scores[source] = 0.0;

    using QueueItem = pair<double, string>;
    priority_queue<QueueItem, vector<QueueItem>, greater<QueueItem>> pq;
    pq.push({0.0, source});

    int nodesExpanded = 0;

    while (!pq.empty()) {
        const auto [priority, currentNode] = pq.top();
        pq.pop();

        const double expectedPriority = scores[currentNode]
            + (algorithm == RouteAlgorithm::AStar ? heuristic(currentNode, destination, preference) : 0.0);

        if (priority > expectedPriority) {
            continue;
        }

        ++nodesExpanded;

        if (currentNode == destination) {
            break;
        }

        for (const Edge& edge : adjacencyList.at(currentNode)) {
            if (isBlockedEdge(currentNode, edge.to, blockedEdges)) {
                continue;
            }

            const double newScore = scores[currentNode] + edgeScore(edge, preference, trafficContext);

            if (newScore < scores[edge.to]) {
                scores[edge.to] = newScore;
                previous[edge.to] = currentNode;
                previousEdge[edge.to] = edge;

                const double nextPriority = newScore
                    + (algorithm == RouteAlgorithm::AStar ? heuristic(edge.to, destination, preference) : 0.0);
                pq.push({nextPriority, edge.to});
            }
        }
    }

    if (scores[destination] == infinity) {
        return {false, infinity, infinity, infinity, infinity, infinity, 0, 0, {}};
    }

    vector<string> path;
    string current = destination;
    double totalDistanceKm = 0.0;
    double totalTimeMinutes = 0.0;
    double totalTrafficScore = 0.0;

    while (current != source) {
        path.push_back(current);
        const Edge& edge = previousEdge[current];
        totalDistanceKm += edge.distanceKm;
        totalTimeMinutes += predictedTime(edge, trafficContext);
        totalTrafficScore += predictedTraffic(edge, trafficContext);
        current = previous[current];
    }
    path.push_back(source);
    reverse(path.begin(), path.end());
    const int stopCount =
    static_cast<int>(path.size()) - 1;

    const double averageTrafficScore = stopCount > 0 ? totalTrafficScore / stopCount : 0.0;
    return {
    true,
    totalDistanceKm,
    totalTimeMinutes,
    totalTrafficScore,
    averageTrafficScore,
    scores[destination],
    stopCount,
    nodesExpanded,
    path
};

}
const unordered_map<string, vector<Edge>>&
Graph::getAdjacencyList() const
{
    return adjacencyList;
}

const unordered_map<string, Node>&
Graph::getNodeCoordinates() const
{
    return nodeCoordinates;
}

CoordinateMode
Graph::getCoordinateMode() const
{
    return coordinateMode;
}
double Graph::pathSimilarity(
    const vector<string>& first,
    const vector<string>& second) const
{
    if (first.empty() || second.empty()) {
        return 0.0;
    }

    int commonNodes = 0;

    for (const string& node : first) {
        if (find(second.begin(), second.end(), node) != second.end()) {
            ++commonNodes;
        }
    }

    return static_cast<double>(commonNodes)
         / static_cast<double>(max(first.size(), second.size()));
}