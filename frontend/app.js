const nodes = [
  { name: "A1", x: 0.0, y: 0.0 },
  { name: "A2", x: 1.4, y: 0.1 },
  { name: "A3", x: 3.2, y: 0.0 },
  { name: "A4", x: 5.1, y: 0.2 },
  { name: "A5", x: 7.6, y: 0.0 },
  { name: "B1", x: 0.2, y: 1.3 },
  { name: "B2", x: 1.7, y: 1.1 },
  { name: "B3", x: 3.6, y: 1.4 },
  { name: "B4", x: 5.3, y: 1.2 },
  { name: "B5", x: 7.4, y: 1.5 },
  { name: "C1", x: 0.0, y: 2.7 },
  { name: "C2", x: 1.5, y: 2.9 },
  { name: "C3", x: 3.4, y: 2.6 },
  { name: "C4", x: 5.6, y: 2.8 },
  { name: "C5", x: 7.8, y: 2.6 },
  { name: "D1", x: 0.3, y: 4.2 },
  { name: "D2", x: 1.9, y: 4.0 },
  { name: "D3", x: 3.8, y: 4.3 },
  { name: "D4", x: 5.7, y: 4.1 },
  { name: "D5", x: 7.5, y: 4.4 },
  { name: "E1", x: 0.0, y: 5.8 },
  { name: "E2", x: 1.6, y: 5.6 },
  { name: "E3", x: 3.7, y: 5.9 },
  { name: "E4", x: 5.5, y: 5.7 },
  { name: "E5", x: 7.9, y: 5.8 }
];

const nodeNames = nodes.map((node) => node.name);
const nodeLookup = new Map(nodes.map((node) => [node.name, node]));
const mapBounds = {
  minX: Math.min(...nodes.map((node) => node.x)),
  maxX: Math.max(...nodes.map((node) => node.x)),
  minY: Math.min(...nodes.map((node) => node.y)),
  maxY: Math.max(...nodes.map((node) => node.y))
};
const mapPaddingPercent = 9;

const sampleJsonResponse = {
  source: "A1",
  destination: "E5",
  optimization_mode: "balanced route",
  algorithm_name: "Dijkstra",
  traffic_context: {
    hour: 9,
    day_type: "Weekday",
    model_name: "rule_based"
  },
  routes: [
    {
      rank: 1,
      path: ["A1", "C1", "C3", "C5", "E5"],
      distance_km: 13.70,
      predicted_time_min: 27.40,
      predicted_traffic_score: 18.00,
      route_score: 78.47,
      nodes_expanded: 23
    },
    {
      rank: 2,
      path: ["A1", "C1", "D1", "E3", "E5"],
      distance_km: 11.90,
      predicted_time_min: 31.42,
      predicted_traffic_score: 19.00,
      route_score: 80.99,
      nodes_expanded: 21
    },
    {
      rank: 3,
      path: ["A1", "B1", "D1", "E3", "E5"],
      distance_km: 11.90,
      predicted_time_min: 34.92,
      predicted_traffic_score: 19.50,
      route_score: 84.79,
      nodes_expanded: 22
    }
  ]
};

let currentResponse = copyResponse(sampleJsonResponse);
let selectedRouteIndex = 0;

const sourceSelect = document.querySelector("#sourceSelect");
const destinationSelect = document.querySelector("#destinationSelect");
const optimizationSelect = document.querySelector("#optimizationSelect");
const algorithmSelect = document.querySelector("#algorithmSelect");
const hourInput = document.querySelector("#hourInput");
const hourValue = document.querySelector("#hourValue");
const routeForm = document.querySelector("#routeForm");
const gridMap = document.querySelector("#gridMap");
const routeCards = document.querySelector("#routeCards");
const routesTable = document.querySelector("#routesTable");
const resultSummary = document.querySelector("#resultSummary");
const selectedRouteLabel = document.querySelector("#selectedRouteLabel");
const modelBadge = document.querySelector("#modelBadge");

function fillNodeSelects() {
  for (const nodeName of nodeNames) {
    sourceSelect.appendChild(new Option(nodeName, nodeName));
    destinationSelect.appendChild(new Option(nodeName, nodeName));
  }

  sourceSelect.value = sampleJsonResponse.source;
  destinationSelect.value = sampleJsonResponse.destination;
}

function copyResponse(response) {
  return JSON.parse(JSON.stringify(response));
}

function buildGrid() {
  gridMap.innerHTML = "";

  for (const mapNode of nodes) {
    const position = normalizedPosition(mapNode.name);
    const node = document.createElement("div");
    node.className = "node";
    node.dataset.node = mapNode.name;
    node.style.left = `${position.x}%`;
    node.style.top = `${position.y}%`;
    node.textContent = mapNode.name;
    gridMap.appendChild(node);
  }
}

function normalizedPosition(nodeName) {
  const mapNode = nodeLookup.get(nodeName);
  if (!mapNode) {
    return { x: 50, y: 50 };
  }

  const usableWidth = 100 - mapPaddingPercent * 2;
  const usableHeight = 100 - mapPaddingPercent * 2;
  const xRange = mapBounds.maxX - mapBounds.minX || 1;
  const yRange = mapBounds.maxY - mapBounds.minY || 1;

  return {
    x: mapPaddingPercent + ((mapNode.x - mapBounds.minX) / xRange) * usableWidth,
    y: mapPaddingPercent + ((mapNode.y - mapBounds.minY) / yRange) * usableHeight
  };
}

function getDayType() {
  return document.querySelector("input[name='dayType']:checked").value;
}

function formatHour(hour) {
  return `${String(hour).padStart(2, "0")}:00`;
}

function formatNumber(value, digits = 1) {
  return Number(value).toFixed(digits);
}

function routeMetric(route, key, suffix, digits = 1) {
  return `${formatNumber(route[key], digits)}${suffix}`;
}

function makeMockResponseFromControls() {
  const response = copyResponse(sampleJsonResponse);
  response.source = sourceSelect.value;
  response.destination = destinationSelect.value;
  response.optimization_mode = optimizationSelect.value;
  response.algorithm_name = algorithmSelect.value;
  response.traffic_context.hour = Number(hourInput.value);
  response.traffic_context.day_type = getDayType();

  const demoResponse = getDemoTrafficResponse(response);
  if (demoResponse) {
    return demoResponse;
  }

  if (response.source !== sampleJsonResponse.source || response.destination !== sampleJsonResponse.destination) {
    response.routes = buildSimpleMockRoutes(response.source, response.destination, response.algorithm_name);
  } else if (response.algorithm_name === "A* Search") {
    response.routes = response.routes.map((route) => ({
      ...route,
      nodes_expanded: Math.max(1, route.nodes_expanded - 5)
    }));
  } else if (response.algorithm_name === "Compare both") {
    response.routes = response.routes.map((route, index) => ({
      ...route,
      algorithm_name: index === 0 ? "Dijkstra" : "A* Search",
      nodes_expanded: index === 0 ? route.nodes_expanded : Math.max(1, route.nodes_expanded - 5)
    }));
  }

  return response;
}

function getDemoTrafficResponse(response) {
  const isDemoCase = response.source === "A1"
    && response.destination === "A4"
    && response.optimization_mode === "balanced route"
    && response.algorithm_name === "Dijkstra";

  if (!isDemoCase) {
    return null;
  }

  if (response.traffic_context.day_type === "Weekday" && response.traffic_context.hour === 8) {
    return {
      ...response,
      routes: [
        {
          rank: 1,
          path: ["A1", "A2", "A3", "A4"],
          distance_km: 5.10,
          predicted_time_min: 29.57,
          predicted_traffic_score: 26.00,
          route_score: 83.31,
          nodes_expanded: 24
        },
        {
          rank: 2,
          path: ["A1", "C1", "C3", "C4", "B4", "A4"],
          distance_km: 10.90,
          predicted_time_min: 25.94,
          predicted_traffic_score: 26.50,
          route_score: 90.10,
          nodes_expanded: 24
        }
      ]
    };
  }

  if (response.traffic_context.day_type === "Weekday" && response.traffic_context.hour === 14) {
    return {
      ...response,
      routes: [
        {
          rank: 1,
          path: ["A1", "C1", "C3", "C4", "B4", "A4"],
          distance_km: 10.90,
          predicted_time_min: 20.94,
          predicted_traffic_score: 7.00,
          route_score: 45.85,
          nodes_expanded: 24
        },
        {
          rank: 2,
          path: ["A1", "C1", "C2", "C3", "C4", "B4", "A4"],
          distance_km: 10.90,
          predicted_time_min: 20.94,
          predicted_traffic_score: 8.00,
          route_score: 47.85,
          nodes_expanded: 24
        },
        {
          rank: 3,
          path: ["A1", "A2", "A3", "A4"],
          distance_km: 5.10,
          predicted_time_min: 18.73,
          predicted_traffic_score: 11.00,
          route_score: 44.64,
          nodes_expanded: 24
        }
      ]
    };
  }

  if (response.traffic_context.day_type === "Weekend" && response.traffic_context.hour === 18) {
    return {
      ...response,
      routes: [
        {
          rank: 1,
          path: ["A1", "C1", "C3", "C4", "B4", "A4"],
          distance_km: 10.90,
          predicted_time_min: 20.23,
          predicted_traffic_score: 10.00,
          route_score: 52.54,
          nodes_expanded: 24
        },
        {
          rank: 2,
          path: ["A1", "C1", "C2", "C3", "C4", "B4", "A4"],
          distance_km: 10.90,
          predicted_time_min: 20.23,
          predicted_traffic_score: 11.00,
          route_score: 54.54,
          nodes_expanded: 24
        },
        {
          rank: 3,
          path: ["A1", "B1", "B2", "B3", "B4", "A4"],
          distance_km: 7.40,
          predicted_time_min: 21.34,
          predicted_traffic_score: 16.00,
          route_score: 60.18,
          nodes_expanded: 24
        }
      ]
    };
  }

  return null;
}

function buildSimpleMockRoutes(source, destination, algorithmName) {
  const primary = makeGridPath(source, destination, true);
  const secondary = makeGridPath(source, destination, false);
  const mixed = makeMixedPath(source, destination);
  const paths = uniquePaths([primary, secondary, mixed]).slice(0, 3);

  return paths.map((path, index) => {
    const distance = Math.max(1, path.length - 1) * 1.22 + index * 0.35;
    const traffic = Math.max(3, path.length + index * 2);

    return {
      rank: index + 1,
      algorithm_name: algorithmName === "Compare both" ? (index === 2 ? "A* Search" : "Dijkstra") : undefined,
      path,
      distance_km: distance,
      predicted_time_min: distance * 3.4 + traffic * 0.8,
      predicted_traffic_score: traffic,
      route_score: distance + traffic * 1.5 + index * 2,
      nodes_expanded: 10 + path.length + index * 3
    };
  });
}

function makeGridPath(source, destination, horizontalFirst) {
  const start = nodeToPoint(source);
  const end = nodeToPoint(destination);
  const points = [{ ...start }];
  const current = { ...start };

  const walkX = () => {
    while (current.x !== end.x) {
      current.x += current.x < end.x ? 1 : -1;
      points.push({ ...current });
    }
  };

  const walkY = () => {
    while (current.y !== end.y) {
      current.y += current.y < end.y ? 1 : -1;
      points.push({ ...current });
    }
  };

  if (horizontalFirst) {
    walkX();
    walkY();
  } else {
    walkY();
    walkX();
  }

  return points.map(pointToNode);
}

function makeMixedPath(source, destination) {
  const start = nodeToPoint(source);
  const end = nodeToPoint(destination);
  const middle = {
    x: Math.min(5, Math.max(1, Math.round((start.x + end.x) / 2))),
    y: Math.min(5, Math.max(1, Math.round((start.y + end.y) / 2)))
  };

  const firstLeg = makeGridPath(source, pointToNode(middle), true);
  const secondLeg = makeGridPath(pointToNode(middle), destination, false);
  return [...firstLeg, ...secondLeg.slice(1)];
}

function nodeToPoint(nodeName) {
  return {
    y: nodeName.charCodeAt(0) - "A".charCodeAt(0) + 1,
    x: Number(nodeName.slice(1))
  };
}

function pointToNode(point) {
  return `${String.fromCharCode("A".charCodeAt(0) + point.y - 1)}${point.x}`;
}

function uniquePaths(paths) {
  const seen = new Set();
  const unique = [];

  for (const path of paths) {
    const key = path.join(">");
    if (!seen.has(key)) {
      seen.add(key);
      unique.push(path);
    }
  }

  return unique;
}

function render() {
  const selectedRoute = currentResponse.routes[selectedRouteIndex] || currentResponse.routes[0];
  renderGrid(selectedRoute);
  renderCards();
  renderTable();

  const context = currentResponse.traffic_context;
  resultSummary.textContent = `${currentResponse.source} to ${currentResponse.destination}, ${currentResponse.optimization_mode}, ${formatHour(context.hour)} ${context.day_type}`;
  selectedRouteLabel.textContent = `Route ${selectedRoute.rank} selected`;
  modelBadge.textContent = context.model_name;
}

function renderGrid(selectedRoute) {
  const routePath = selectedRoute.path;
  const routeSet = new Set(routePath);

  document.querySelector(".route-lines")?.remove();

  document.querySelectorAll(".node").forEach((node) => {
    const nodeName = node.dataset.node;
    node.className = "node";
    node.removeAttribute("data-step");

    if (routeSet.has(nodeName)) {
      node.classList.add("route-node", "step-node");
      node.dataset.step = routePath.indexOf(nodeName) + 1;
    }

    if (nodeName === currentResponse.source) {
      node.classList.add("source-node");
    }

    if (nodeName === currentResponse.destination) {
      node.classList.add("destination-node");
    }
  });

  drawRouteLines(routePath);
}

function drawRouteLines(routePath) {
  if (routePath.length < 2) {
    return;
  }

  const points = routePath.map(normalizedPosition);

  const line = document.createElementNS("http://www.w3.org/2000/svg", "svg");
  const path = document.createElementNS("http://www.w3.org/2000/svg", "path");
  const pathData = points
    .map((point, index) => `${index === 0 ? "M" : "L"} ${point.x} ${point.y}`)
    .join(" ");

  line.classList.add("route-lines");
  line.setAttribute("viewBox", "0 0 100 100");
  line.setAttribute("preserveAspectRatio", "none");
  path.setAttribute("d", pathData);
  line.appendChild(path);
  gridMap.prepend(line);
}

function renderCards() {
  routeCards.innerHTML = "";

  currentResponse.routes.forEach((route, index) => {
    const card = document.createElement("button");
    card.type = "button";
    card.className = `route-card${index === selectedRouteIndex ? " active" : ""}`;
    card.addEventListener("click", () => selectRoute(index));

    const algorithmLine = route.algorithm_name ? `<span>${route.algorithm_name}</span>` : "";
    card.innerHTML = `
      <h3>Route ${route.rank} ${algorithmLine}</h3>
      <div class="path">${route.path.join(" -> ")}</div>
      <div class="metric-list">
        <div class="metric"><span>Distance</span><strong>${routeMetric(route, "distance_km", " km")}</strong></div>
        <div class="metric"><span>Time</span><strong>${routeMetric(route, "predicted_time_min", " min")}</strong></div>
        <div class="metric"><span>Traffic</span><strong>${routeMetric(route, "predicted_traffic_score", "", 0)}</strong></div>
        <div class="metric"><span>Score</span><strong>${routeMetric(route, "route_score", "")}</strong></div>
      </div>
    `;

    routeCards.appendChild(card);
  });
}

function renderTable() {
  routesTable.innerHTML = "";

  currentResponse.routes.forEach((route, index) => {
    const row = document.createElement("tr");
    row.className = index === selectedRouteIndex ? "active-row" : "";
    row.addEventListener("click", () => selectRoute(index));
    row.innerHTML = `
      <td>${route.rank}</td>
      <td class="path-cell">${route.path.join(" -> ")}</td>
      <td>${routeMetric(route, "distance_km", " km")}</td>
      <td>${routeMetric(route, "predicted_time_min", " min")}</td>
      <td>${routeMetric(route, "predicted_traffic_score", "", 0)}</td>
      <td>${routeMetric(route, "route_score", "")}</td>
      <td>${route.nodes_expanded}</td>
    `;

    routesTable.appendChild(row);
  });
}

function selectRoute(index) {
  selectedRouteIndex = index;
  render();
}

function syncHourLabel() {
  hourValue.textContent = formatHour(Number(hourInput.value));
}

routeForm.addEventListener("submit", (event) => {
  event.preventDefault();
  currentResponse = makeMockResponseFromControls();
  selectedRouteIndex = 0;
  render();
});

hourInput.addEventListener("input", syncHourLabel);
window.addEventListener("resize", () => renderGrid(currentResponse.routes[selectedRouteIndex]));

fillNodeSelects();
buildGrid();
syncHourLabel();
render();
