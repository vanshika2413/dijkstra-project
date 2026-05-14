import './style.css'

// ============================================================================
// DATA STRUCTURES
// ============================================================================

class Node {
  constructor(id, x, y, label) {
    this.id = id;
    this.x = x;
    this.y = y;
    this.label = label || id.toString();
  }
}

class Edge {
  constructor(u, v, weight) {
    this.u = u; // ID
    this.v = v; // ID
    this.weight = weight;
  }
}

// ============================================================================
// GRAPH MANAGER
// ============================================================================

class GraphManager {
  constructor() {
    this.nodes = [];
    this.edges = [];
    this.nodeCount = 0;
    this.sourceNodeId = null;
    this.targetNodeId = null;
  }

  addNode(x, y) {
    const node = new Node(this.nodeCount++, x, y);
    this.nodes.push(node);
    return node;
  }

  addEdge(uId, vId, weight = 1) {
    // Avoid duplicates
    if (this.edges.find(e => (e.u === uId && e.v === vId) || (e.u === vId && e.v === uId))) {
      return null;
    }
    const edge = new Edge(uId, vId, weight);
    this.edges.push(edge);
    return edge;
  }

  clear() {
    this.nodes = [];
    this.edges = [];
    this.nodeCount = 0;
    this.sourceNodeId = null;
    this.targetNodeId = null;
  }

  loadCityMap() {
    this.clear();
    // Replicate C++ Sample: 6 nodes
    const w = window.innerWidth - 640;
    const h = window.innerHeight;
    const center = { x: w / 2, y: h / 2 };
    
    // Circular layout for sample
    const positions = [
      { x: center.x - 200, y: center.y },
      { x: center.x - 100, y: center.y - 150 },
      { x: center.x - 100, y: center.y + 150 },
      { x: center.x + 100, y: center.y - 150 },
      { x: center.x + 100, y: center.y + 150 },
      { x: center.x + 200, y: center.y }
    ];

    positions.forEach(pos => this.addNode(pos.x, pos.y));
    
    this.addEdge(0, 1, 4);
    this.addEdge(0, 2, 2);
    this.addEdge(1, 2, 1);
    this.addEdge(1, 3, 5);
    this.addEdge(2, 3, 8);
    this.addEdge(2, 4, 10);
    this.addEdge(3, 4, 2);
    this.addEdge(3, 5, 6);
    this.addEdge(4, 5, 3);
  }
}

// ============================================================================
// DIJKSTRA ALGORITHM
// ============================================================================

function dijkstra(nodes, edges, startNodeId) {
  const dist = {};
  const prev = {};
  const pq = new Set();

  nodes.forEach(node => {
    dist[node.id] = Infinity;
    prev[node.id] = null;
    pq.add(node.id);
  });

  dist[startNodeId] = 0;

  while (pq.size > 0) {
    // Extract Min
    let uId = null;
    let minDist = Infinity;
    pq.forEach(id => {
      if (dist[id] < minDist) {
        minDist = dist[id];
        uId = id;
      }
    });

    if (uId === null) break; 

    pq.delete(uId);

    // Get neighbors
    const neighbors = [];
    edges.forEach(edge => {
      if (edge.u === uId) neighbors.push({ id: edge.v, weight: edge.weight });
      else if (edge.v === uId) neighbors.push({ id: edge.u, weight: edge.weight }); // Undirected
    });

    neighbors.forEach(neighbor => {
      if (!pq.has(neighbor.id)) return;
      const alt = dist[uId] + neighbor.weight;
      if (alt < dist[neighbor.id]) {
        dist[neighbor.id] = alt;
        prev[neighbor.id] = uId;
      }
    });
  }

  return { dist, prev };
}

// ============================================================================
// UI & RENDERING
// ============================================================================

const graph = new GraphManager();
const svg = document.getElementById('graph-svg');
const statusText = document.getElementById('status-text');
const distanceText = document.getElementById('distance-text');
const resultCard = document.getElementById('result-card');
const pathDisplay = document.getElementById('path-display');

let isDragging = false;
let dragSourceNode = null;
let tempLine = null;

function render() {
  svg.innerHTML = '';
  
  // Render Temp Line if dragging
  if (tempLine) {
    svg.appendChild(tempLine);
  }

  // Render Edges
  graph.edges.forEach(edge => {
    const u = graph.nodes.find(n => n.id === edge.u);
    const v = graph.nodes.find(n => n.id === edge.v);
    const line = document.createElementNS('http://www.w3.org/2000/svg', 'line');
    line.setAttribute('x1', u.x);
    line.setAttribute('y1', u.y);
    line.setAttribute('x2', v.x);
    line.setAttribute('y2', v.y);
    line.setAttribute('class', 'edge');
    line.dataset.u = edge.u;
    line.dataset.v = edge.v;
    svg.appendChild(line);

    // Weight label
    const text = document.createElementNS('http://www.w3.org/2000/svg', 'text');
    text.setAttribute('x', (u.x + v.x) / 2);
    text.setAttribute('y', (u.y + v.y) / 2 - 10);
    text.setAttribute('class', 'edge-weight');
    text.textContent = edge.weight;
    svg.appendChild(text);
  });

  // Render Nodes
  graph.nodes.forEach(node => {
    const g = document.createElementNS('http://www.w3.org/2000/svg', 'g');
    g.setAttribute('class', `node ${graph.sourceNodeId === node.id ? 'source' : ''} ${graph.targetNodeId === node.id ? 'target' : ''}`);
    g.dataset.id = node.id;

    const circle = document.createElementNS('http://www.w3.org/2000/svg', 'circle');
    circle.setAttribute('cx', node.x);
    circle.setAttribute('cy', node.y);
    circle.setAttribute('r', '20');
    g.appendChild(circle);

    const text = document.createElementNS('http://www.w3.org/2000/svg', 'text');
    text.setAttribute('x', node.x);
    text.setAttribute('y', node.y + 5);
    text.setAttribute('text-anchor', 'middle');
    text.textContent = node.label;
    g.appendChild(text);

    g.addEventListener('mousedown', (e) => {
      e.stopPropagation();
      isDragging = true;
      dragSourceNode = node;
      tempLine = document.createElementNS('http://www.w3.org/2000/svg', 'line');
      tempLine.setAttribute('x1', node.x);
      tempLine.setAttribute('y1', node.y);
      tempLine.setAttribute('x2', node.x);
      tempLine.setAttribute('y2', node.y);
      tempLine.setAttribute('class', 'edge');
      tempLine.setAttribute('stroke-dasharray', '5,5');
      svg.appendChild(tempLine);
    });

    g.addEventListener('click', (e) => {
      e.stopPropagation();
      if (graph.sourceNodeId === null) {
        graph.sourceNodeId = node.id;
        statusText.textContent = "Source set. Click another node for Target.";
      } else if (graph.targetNodeId === null && graph.sourceNodeId !== node.id) {
        graph.targetNodeId = node.id;
        statusText.textContent = "Ready to calculate path!";
      } else {
        graph.sourceNodeId = node.id;
        graph.targetNodeId = null;
        statusText.textContent = "Source changed. Click for Target.";
      }
      render();
    });

    svg.appendChild(g);
  });
}

// Interaction Listeners
svg.addEventListener('mousemove', (e) => {
  if (isDragging && tempLine) {
    const pt = svg.createSVGPoint();
    pt.x = e.clientX;
    pt.y = e.clientY;
    const svgP = pt.matrixTransform(svg.getScreenCTM().inverse());
    tempLine.setAttribute('x2', svgP.x);
    tempLine.setAttribute('y2', svgP.y);
  }
});

window.addEventListener('mouseup', (e) => {
  if (isDragging) {
    const targetTag = e.target.closest('.node');
    let edgeAdded = false;
    
    if (targetTag && dragSourceNode) {
      const targetId = parseInt(targetTag.dataset.id);
      if (targetId !== dragSourceNode.id) {
        const weight = Math.floor(Math.random() * 20) + 1; // Random default weight
        if (graph.addEdge(dragSourceNode.id, targetId, weight)) {
          edgeAdded = true;
        }
      }
    }
    
    // Remove the temp line manually so we don't need a full render 
    // if we just clicked (which allows the click event to complete!)
    if (tempLine) {
      tempLine.remove();
    }
    
    isDragging = false;
    dragSourceNode = null;
    tempLine = null;
    
    if (edgeAdded) {
      render();
    }
  }
});

svg.addEventListener('click', (e) => {
  if (e.target === svg) {
    const pt = svg.createSVGPoint();
    pt.x = e.clientX;
    pt.y = e.clientY;
    const svgP = pt.matrixTransform(svg.getScreenCTM().inverse());
    graph.addNode(svgP.x, svgP.y);
    render();
  }
});

// Button Controls
document.getElementById('btn-load-city').addEventListener('click', () => {
  graph.loadCityMap();
  statusText.textContent = "City Map loaded. Select Source and Target.";
  resultCard.style.display = 'none';
  render();
});

document.getElementById('btn-clear').addEventListener('click', () => {
  graph.clear();
  statusText.textContent = "Graph cleared.";
  resultCard.style.display = 'none';
  render();
});

document.getElementById('btn-reset-path').addEventListener('click', () => {
  graph.sourceNodeId = null;
  graph.targetNodeId = null;
  statusText.textContent = "Path selection reset.";
  resultCard.style.display = 'none';
  render();
});

document.getElementById('btn-run').addEventListener('click', () => {
  if (graph.sourceNodeId === null || graph.targetNodeId === null) {
    statusText.textContent = "Please select Source and Target nodes first.";
    return;
  }

  const { dist, prev } = dijkstra(graph.nodes, graph.edges, graph.sourceNodeId);
  const targetDist = dist[graph.targetNodeId];

  if (targetDist === Infinity) {
    statusText.textContent = "No path exists between nodes!";
    resultCard.style.display = 'none';
    return;
  }

  // Backtrack to find path
  const path = [];
  let curr = graph.targetNodeId;
  while (curr !== null) {
    path.push(curr);
    curr = prev[curr];
  }
  path.reverse();

  // Show Results
  render();
  highlightPath(path);
  
  resultCard.style.display = 'block';
  distanceText.textContent = `Total Distance: ${targetDist} units`;
  pathDisplay.innerHTML = '';
  path.forEach((nodeId, idx) => {
    const item = document.createElement('div');
    item.className = 'path-item';
    item.innerHTML = `<span>Node ${nodeId}</span>${idx < path.size -1 ? '<span class="arrow">→</span>' : ''}`;
    if (idx < path.length - 1) {
      const arrow = document.createElement('span');
      arrow.className = 'arrow';
      arrow.textContent = ' → ';
      item.appendChild(arrow);
    }
    pathDisplay.appendChild(item);
  });
  
  statusText.textContent = "Shortest path found!";
});

function highlightPath(path) {
  for (let i = 0; i < path.length - 1; i++) {
    const u = path[i];
    const v = path[i+1];
    const line = svg.querySelector(`.edge[data-u="${u}"][data-v="${v}"], .edge[data-u="${v}"][data-v="${u}"]`);
    if (line) {
      line.classList.add('active');
    }
  }
}

// Initial Load
graph.loadCityMap();
render();
statusText.textContent = "Welcome! Load city map or click workspace to start.";
