#ifndef JSON_EXPORTER_H
#define JSON_EXPORTER_H

#include "Graph.h"

#include <string>
#include <vector>

using namespace std;

struct JsonRouteSet {
    string algorithmName;
    vector<RouteResult> routes;
};

class JsonExporter {
public:
    static string exportRoutes(
        const string& source,
        const string& destination,
        const string& optimizationMode,
        const string& algorithmName,
        const TrafficContext& trafficContext,
        const vector<JsonRouteSet>& routeSets);

private:
    static string escapeString(const string& value);
    static string dayTypeName(const TrafficContext& trafficContext);
};

#endif
