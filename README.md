# Smart Route Planner

A C++ route-planning engine that loads a city map from CSV and recommends routes by distance, time, or a balanced score.

## Features

- Dijkstra's Algorithm for guaranteed shortest-cost paths
- A* Search using node latitude/longitude as a straight-line heuristic
- Algorithm comparison with nodes-expanded count
- Top 3 alternative routes by temporarily blocking edges from the best path
- Route preferences for distance, time, and balanced routing
- Road metadata: distance, estimated time, traffic score, and road type
- Rule-based traffic prediction using hour, day type, road type, and base traffic

## Build

```bash
make
```

## Run

### Text Mode

```bash
make run
```

Choose `1. Text` when the program asks for the output format.
Try `A1` as the source and `E5` as the destination.

You can also pass custom CSV files:

```bash
./route_planner data/sample_graph.csv data/sample_nodes.csv
```

### JSON Mode

Run the program the same way:

```bash
make run
```

Choose `2. JSON` when the program asks for the output format. The program still asks for source, destination, route preference, algorithm, hour, and day type, but the final result is printed as valid JSON.

Example choices:

- output format: `2. JSON`
- source: `A1`
- destination: `E5`
- optimization mode: `3. Balanced route`
- algorithm: `1. Dijkstra`
- hour: `9`
- day type: `1. Weekday`

Example JSON output:

```json
{
  "source": "A1",
  "destination": "E5",
  "optimization_mode": "balanced route",
  "algorithm_name": "Dijkstra",
  "traffic_context": {
    "hour": 9,
    "day_type": "Weekday",
    "model_name": "rule_based"
  },
  "routes": [
    {
      "rank": 1,
      "path": ["A1", "C1", "C3", "C5", "E5"],
      "distance_km": 13.70,
      "predicted_time_min": 27.40,
      "predicted_traffic_score": 18.00,
      "route_score": 78.47,
      "nodes_expanded": 23
    },
    {
      "rank": 2,
      "path": ["A1", "C1", "D1", "E3", "E5"],
      "distance_km": 11.90,
      "predicted_time_min": 31.42,
      "predicted_traffic_score": 19.00,
      "route_score": 80.99,
      "nodes_expanded": 21
    },
    {
      "rank": 3,
      "path": ["A1", "B1", "D1", "E3", "E5"],
      "distance_km": 11.90,
      "predicted_time_min": 34.92,
      "predicted_traffic_score": 19.50,
      "route_score": 84.79,
      "nodes_expanded": 22
    }
  ]
}
```

## Frontend Integration

JSON mode is intended as the data contract for a future web UI. A frontend can read the `routes` array to draw route alternatives, show travel metrics, compare algorithms, and display the traffic prediction context without parsing the human-readable text output.

## Frontend Preview

A static dashboard prototype is available in `frontend/index.html`. It uses a copied sample JSON response from the C++ program for now, so it can be opened directly in a browser without running a backend.

## Node CSV Format

```csv
node,lat,lon
A1,28.6100,77.2000
```

For synthetic maps like the bundled sample, you can also use planar grid coordinates:

```csv
node,x,y
A1,1,1
```

`lat,lon` nodes use a haversine A* heuristic. `x,y` nodes use a planar Euclidean heuristic, which keeps A* suitable for grid-style sample maps.

## Edge CSV Format

```csv
from,to,distance_km,time_min,traffic_score,road_type
A1,A2,1.2,4.0,2,main_road
```

`traffic_score` is a simple penalty where higher values mean worse congestion.

## Traffic Prediction

The program asks for:

- hour of day, from `0` to `23`
- day type, weekday or weekend

The traffic predictor adjusts each road's base traffic score using simple rules:

- weekday morning rush hour
- weekday evening rush hour
- market-road evening congestion
- school-zone morning congestion
- highway traffic relief

Predicted travel time is calculated from:

```text
predicted_time = base_time * (1.0 + predicted_traffic / 10.0)
```

## Alternative Routes

The app finds the best route first, then creates alternatives by temporarily blocking one edge from that best route and rerunning the selected algorithm. It keeps distinct routes and prints up to three ranked options.
