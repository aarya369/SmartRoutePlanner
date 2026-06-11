#ifndef GRAPH_LOADER_H
#define GRAPH_LOADER_H

#include "Graph.h"
#include <string>

class GraphLoader {
public:
    static bool loadNodesFromCsv(
        Graph& graph,
        const std::string& filename);

    static bool loadEdgesFromCsv(
        Graph& graph,
        const std::string& filename);
};

#endif