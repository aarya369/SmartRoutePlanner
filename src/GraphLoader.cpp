#include "GraphLoader.h"

#include <fstream>
#include <sstream>
#include <limits>
#include <cmath>
#include <cctype>
#include <algorithm>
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


}

bool GraphLoader::loadNodesFromCsv(
    Graph& graph,
    const string& filename) {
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
        graph.setCoordinateMode(CoordinateMode::Planar);
    } else {
        graph.setCoordinateMode(CoordinateMode::Geographic);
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

        graph.addNode(trim(name), firstCoordinate, secondCoordinate);
    }

    return true;
}

bool GraphLoader::loadEdgesFromCsv(
    Graph& graph,
    const string& filename) {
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

        graph.addEdge(trim(from), trim(to), distanceKm, timeMinutes, trafficScore, parsedRoadType);
    }

    return true;
}
