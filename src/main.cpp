#include "Graph.h"
#include "GraphLoader.h"
#include "JsonExporter.h"
#include "RoutePlanner.h"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

enum class OutputFormat {
    Text,
    Json
};

void printPath(const vector<string>& path) {
    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i];
        if (i + 1 < path.size()) {
            cout << " -> ";
        }
    }
}

void printNodes(const vector<string>& nodes, ostream& out = cout) {
    for (size_t i = 0; i < nodes.size(); ++i) {
        out << nodes[i];
        if (i + 1 < nodes.size()) {
            out << ", ";
        }
    }
    out << "\n";
}

OutputFormat readOutputFormat() {
    cerr << "\nOutput format:\n";
    cerr << "  1. Text\n";
    cerr << "  2. JSON\n";
    cerr << "Choose option: ";

    int choice = 1;
    cin >> choice;

    if (choice == 2) {
        return OutputFormat::Json;
    }
    return OutputFormat::Text;
}

RoutePreference readPreference(ostream& promptOut = cout) {
    promptOut << "\nOptimize for:\n";
    promptOut << "  1. Shortest distance\n";
    promptOut << "  2. Fastest time\n";
    promptOut << "  3. Balanced route\n";
    promptOut << "Choose option: ";

    int choice = 3;
    cin >> choice;

    if (choice == 1) {
        return RoutePreference::Distance;
    }
    if (choice == 2) {
        return RoutePreference::Time;
    }
    return RoutePreference::Balanced;
}

int readAlgorithmChoice(ostream& promptOut = cout) {
    promptOut << "\nAlgorithm:\n";
    promptOut << "  1. Dijkstra\n";
    promptOut << "  2. A* Search\n";
    promptOut << "  3. Compare both\n";
    promptOut << "Choose option: ";

    int choice = 3;
    cin >> choice;
    return choice;
}

TrafficContext readTrafficContext(ostream& promptOut = cout) {
    promptOut << "\nEnter hour of day (0-23): ";

    int hour = 12;
    cin >> hour;

    if (hour < 0) {
        hour = 0;
    }
    if (hour > 23) {
        hour = 23;
    }

    promptOut << "\nDay type:\n";
    promptOut << "  1. Weekday\n";
    promptOut << "  2. Weekend\n";
    promptOut << "Choose option: ";

    int choice = 1;
    cin >> choice;

    return {hour, choice == 2};
}

string preferenceName(RoutePreference preference) {
    switch (preference) {
    case RoutePreference::Distance:
        return "shortest distance";
    case RoutePreference::Time:
        return "fastest time";
    case RoutePreference::Balanced:
        return "balanced route";
    }

    return "balanced route";
}

string algorithmName(RouteAlgorithm algorithm) {
    switch (algorithm) {
    case RouteAlgorithm::Dijkstra:
        return "Dijkstra";
    case RouteAlgorithm::AStar:
        return "A* Search";
    }

    return "Dijkstra";
}

string dayTypeName(const TrafficContext& trafficContext) {
    return trafficContext.isWeekend ? "Weekend" : "Weekday";
}

void printTrafficContext(const TrafficContext& trafficContext) {
    cout << "\nTraffic prediction context:";
    cout << "\nHour: " << trafficContext.hour;
    cout << "\nDay type: " << dayTypeName(trafficContext);
    cout << "\nModel: Rule-based traffic predictor\n";
}

void printRouteOption(
    int index,
    RoutePreference preference,
    const TrafficContext& trafficContext,
    const RouteResult& result) {
    cout << "\n" << index << ". ";
    printPath(result.path);
    cout << fixed << setprecision(1);
    cout << "\n   Distance: " << result.totalDistanceKm << " km";
    cout << "\n   Predicted time: " << result.totalTimeMinutes << " min";
    cout << "\n   Predicted traffic score: " << result.totalTrafficScore;
    cout << "\n   Average traffic score: " << result.averageTrafficScore;

    cout << "\n   Stops: " << result.stopCount;
    cout << "\n   Route score: " << result.score;
    cout << "\n   Nodes expanded: " << result.nodesExpanded << "\n";

    if (index == 1 && preference == RoutePreference::Balanced) {
        cout << "   Route explanation: This balanced route was selected for "
             << dayTypeName(trafficContext) << " hour " << trafficContext.hour
             << " by trading distance against predicted congestion and travel time.\n";
    }
}

void printRouteOptions(
    const string& source,
    const string& destination,
    RoutePreference preference,
    RouteAlgorithm algorithm,
    const TrafficContext& trafficContext,
    const vector<RouteResult>& routes) {
    cout << "\n" << algorithmName(algorithm) << " top route options";

    if (routes.empty()) {
        cout << "\nNo route found from " << source << " to " << destination << ".\n";
        return;
    }

    cout << "\nOptimized for: " << preferenceName(preference) << "\n";

    for (size_t i = 0; i < routes.size(); ++i) {
        printRouteOption(static_cast<int>(i + 1), preference, trafficContext, routes[i]);
    }
}

int main(int argc, char* argv[]) {
    const string edgesFile = argc > 1 ? argv[1] : "data/sample_graph.csv";
    const string nodesFile = argc > 2 ? argv[2] : "data/sample_nodes.csv";
    Graph graph;


    GraphLoader::loadNodesFromCsv(graph, nodesFile);

    GraphLoader::loadEdgesFromCsv(graph, edgesFile);
    RoutePlanner planner(graph);


    string source;
    string destination;

    const OutputFormat outputFormat = readOutputFormat();
    ostream& promptOut = outputFormat == OutputFormat::Json ? cerr : cout;

    promptOut << "Smart Route Planner - C++ Engine\n";
    promptOut << "Available nodes: ";
    printNodes(graph.nodes(), promptOut);

    promptOut << "Enter source node: ";
    cin >> source;

    promptOut << "Enter destination node: ";
    cin >> destination;

    const RoutePreference preference = readPreference(promptOut);
    const int algorithmChoice = readAlgorithmChoice(promptOut);
    const TrafficContext trafficContext = readTrafficContext(promptOut);

    if (outputFormat == OutputFormat::Text) {
        printTrafficContext(trafficContext);
    }

    vector<JsonRouteSet> routeSets;

    if (algorithmChoice == 1 || algorithmChoice == 3) {
        

        const vector<RouteResult> routes = planner.findRoutes(
            source,
            destination,
            preference,
            RouteAlgorithm::Dijkstra,
            trafficContext,
            3);
        if (outputFormat == OutputFormat::Json) {
            routeSets.push_back({algorithmName(RouteAlgorithm::Dijkstra), routes});
        } else {
            printRouteOptions(source, destination, preference, RouteAlgorithm::Dijkstra, trafficContext, routes);
        }
    }

    if (algorithmChoice == 2 || algorithmChoice == 3) {
     
        const vector<RouteResult> routes = planner.findRoutes(
            source,
            destination,
            preference,
            RouteAlgorithm::AStar,
            trafficContext,
            3);
        if (outputFormat == OutputFormat::Json) {
            routeSets.push_back({algorithmName(RouteAlgorithm::AStar), routes});
        } else {
            printRouteOptions(source, destination, preference, RouteAlgorithm::AStar, trafficContext, routes);
        }
    }

    if (outputFormat == OutputFormat::Json) {
        string selectedAlgorithm = "Compare both";
        if (algorithmChoice == 1) {
            selectedAlgorithm = algorithmName(RouteAlgorithm::Dijkstra);
        } else if (algorithmChoice == 2) {
            selectedAlgorithm = algorithmName(RouteAlgorithm::AStar);
        }

        cout << JsonExporter::exportRoutes(
            source,
            destination,
            preferenceName(preference),
            selectedAlgorithm,
            trafficContext,
            routeSets);
    }

    return 0;
}
