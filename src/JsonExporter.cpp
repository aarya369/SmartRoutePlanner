#include "JsonExporter.h"

#include <iomanip>
#include <sstream>

using namespace std;

string JsonExporter::escapeString(const string& value) {
    string escaped;

    for (char character : value) {
        switch (character) {
        case '"':
            escaped += "\\\"";
            break;
        case '\\':
            escaped += "\\\\";
            break;
        case '\b':
            escaped += "\\b";
            break;
        case '\f':
            escaped += "\\f";
            break;
        case '\n':
            escaped += "\\n";
            break;
        case '\r':
            escaped += "\\r";
            break;
        case '\t':
            escaped += "\\t";
            break;
        default:
            escaped += character;
            break;
        }
    }

    return escaped;
}

string JsonExporter::dayTypeName(const TrafficContext& trafficContext) {
    return trafficContext.isWeekend ? "Weekend" : "Weekday";
}

string JsonExporter::exportRoutes(
    const string& source,
    const string& destination,
    const string& optimizationMode,
    const string& algorithmName,
    const TrafficContext& trafficContext,
    const vector<JsonRouteSet>& routeSets) {
    ostringstream json;
    json << fixed << setprecision(2);

    json << "{\n";
    json << "  \"source\": \"" << escapeString(source) << "\",\n";
    json << "  \"destination\": \"" << escapeString(destination) << "\",\n";
    json << "  \"optimization_mode\": \"" << escapeString(optimizationMode) << "\",\n";
    json << "  \"algorithm_name\": \"" << escapeString(algorithmName) << "\",\n";
    json << "  \"traffic_context\": {\n";
    json << "    \"hour\": " << trafficContext.hour << ",\n";
    json << "    \"day_type\": \"" << dayTypeName(trafficContext) << "\",\n";
    json << "    \"model_name\": \"rule_based\"\n";
    json << "  },\n";
    json << "  \"routes\": [\n";

    bool isFirstRoute = true;
    int rank = 1;
    const bool includeRouteAlgorithm = routeSets.size() > 1;

    for (const JsonRouteSet& routeSet : routeSets) {
        for (const RouteResult& route : routeSet.routes) {
            if (!isFirstRoute) {
                json << ",\n";
            }

            json << "    {\n";
            json << "      \"rank\": " << rank << ",\n";
            if (includeRouteAlgorithm) {
                json << "      \"algorithm_name\": \"" << escapeString(routeSet.algorithmName) << "\",\n";
            }
            json << "      \"path\": [";
            for (size_t i = 0; i < route.path.size(); ++i) {
                if (i > 0) {
                    json << ", ";
                }
                json << "\"" << escapeString(route.path[i]) << "\"";
            }
            json << "],\n";
            json << "      \"distance_km\": " << route.totalDistanceKm << ",\n";
            json << "      \"predicted_time_min\": " << route.totalTimeMinutes << ",\n";
            json << "      \"predicted_traffic_score\": " << route.totalTrafficScore << ",\n";
            json << "      \"average_traffic_score\": "<< route.averageTrafficScore << ",\n";

            json << "      \"stop_count\": " << route.stopCount  << ",\n";
            json << "      \"route_score\": " << route.score << ",\n";
            json << "      \"nodes_expanded\": " << route.nodesExpanded << "\n";
            json << "    }";

            isFirstRoute = false;
            ++rank;
        }
    }

    json << "\n";
    json << "  ]\n";
    json << "}\n";

    return json.str();
}
