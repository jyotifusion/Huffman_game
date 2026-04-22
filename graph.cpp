/**
 * ============================================================================
 *  graph.cpp - Graph Data Structure Implementation
 * ============================================================================
 *  Implements graph generation, display, and query operations.
 *
 *  The graph generation algorithm:
 *  1. Creates a random permutation of nodes (guaranteed Hamiltonian path).
 *  2. Adds edges along this path.
 *  3. Adds extra random edges to make the puzzle more interesting.
 *  4. This ensures every generated graph has at least one Hamiltonian path.
 * ============================================================================
 */

#include "graph.h"

// ── Constructors ────────────────────────────────────────────────────────────

Graph::Graph() : Graph(EASY) {}

Graph::Graph(Difficulty diff) : difficulty(diff) {
    numNodes = difficultyToNodeCount(diff);
    adjMatrix.assign(numNodes, std::vector<int>(numNodes, 0));
    adjList.resize(numNodes);

    // Generate node labels: A, B, C, ...
    for (int i = 0; i < numNodes; ++i) {
        if (i < 26) {
            nodeLabels.push_back(std::string(1, 'A' + i));
        } else {
            nodeLabels.push_back("N" + std::to_string(i));
        }
    }

    generateGraph();
}

// ── Graph Generation ────────────────────────────────────────────────────────

void Graph::generateGraph() {
    // Seed the random number generator
    std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));

    // Step 1: Create a random permutation of all nodes
    //         This permutation defines a guaranteed Hamiltonian path.
    std::vector<int> perm(numNodes);
    for (int i = 0; i < numNodes; ++i) perm[i] = i;
    std::shuffle(perm.begin(), perm.end(), rng);

    // Step 2: Add edges along the Hamiltonian path
    for (int i = 0; i < numNodes - 1; ++i) {
        int u = perm[i], v = perm[i + 1];
        adjMatrix[u][v] = 1;
        adjMatrix[v][u] = 1;
        adjList[u].insert(v);
        adjList[v].insert(u);
    }

    // Step 3: Optionally close the cycle (50% chance for a Hamiltonian cycle)
    std::uniform_int_distribution<int> coinFlip(0, 1);
    if (coinFlip(rng)) {
        int u = perm[0], v = perm[numNodes - 1];
        adjMatrix[u][v] = 1;
        adjMatrix[v][u] = 1;
        adjList[u].insert(v);
        adjList[v].insert(u);
    }

    // Step 4: Add extra edges to make the puzzle more challenging
    //         More edges = more choices = harder to find the correct path
    int extraEdges;
    switch (difficulty) {
        case EASY:   extraEdges = numNodes / 2;     break;  // Few extra
        case MEDIUM: extraEdges = numNodes;          break;  // Moderate
        case HARD:   extraEdges = numNodes * 3 / 2;  break;  // Many extra
        default:     extraEdges = numNodes / 2;      break;
    }

    std::uniform_int_distribution<int> nodeDist(0, numNodes - 1);
    int attempts = 0;
    while (extraEdges > 0 && attempts < numNodes * numNodes) {
        int u = nodeDist(rng);
        int v = nodeDist(rng);
        if (u != v && adjMatrix[u][v] == 0) {
            adjMatrix[u][v] = 1;
            adjMatrix[v][u] = 1;
            adjList[u].insert(v);
            adjList[v].insert(u);
            --extraEdges;
        }
        ++attempts;
    }
}

// ── Accessors ───────────────────────────────────────────────────────────────

int Graph::getNumNodes() const { return numNodes; }

Difficulty Graph::getDifficulty() const { return difficulty; }

const std::vector<std::vector<int>>& Graph::getAdjMatrix() const {
    return adjMatrix;
}

const std::vector<std::set<int>>& Graph::getAdjList() const {
    return adjList;
}

const std::vector<std::string>& Graph::getNodeLabels() const {
    return nodeLabels;
}

// ── Query ───────────────────────────────────────────────────────────────────

bool Graph::isEdge(int u, int v) const {
    if (u < 0 || u >= numNodes || v < 0 || v >= numNodes) return false;
    return adjMatrix[u][v] == 1;
}

int Graph::getDegree(int node) const {
    if (node < 0 || node >= numNodes) return 0;
    return static_cast<int>(adjList[node].size());
}

std::vector<int> Graph::getNeighbors(int node) const {
    std::vector<int> neighbors;
    if (node >= 0 && node < numNodes) {
        neighbors.assign(adjList[node].begin(), adjList[node].end());
    }
    return neighbors;
}

// ── Display ─────────────────────────────────────────────────────────────────

void Graph::displayAdjMatrix() const {
    std::cout << "\n  ╔══════════════════════════════════════════╗\n";
    std::cout << "  ║         ADJACENCY MATRIX                 ║\n";
    std::cout << "  ╚══════════════════════════════════════════╝\n\n";

    // Header row
    std::cout << "     ";
    for (int i = 0; i < numNodes; ++i) {
        std::cout << std::setw(3) << nodeLabels[i];
    }
    std::cout << "\n     ";
    for (int i = 0; i < numNodes; ++i) {
        std::cout << "---";
    }
    std::cout << "\n";

    // Matrix rows
    for (int i = 0; i < numNodes; ++i) {
        std::cout << "  " << std::setw(2) << nodeLabels[i] << " |";
        for (int j = 0; j < numNodes; ++j) {
            if (adjMatrix[i][j]) {
                std::cout << "  1";
            } else {
                std::cout << "  .";
            }
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

void Graph::displayAdjList() const {
    std::cout << "\n  ╔══════════════════════════════════════════╗\n";
    std::cout << "  ║         ADJACENCY LIST                   ║\n";
    std::cout << "  ╚══════════════════════════════════════════╝\n\n";

    for (int i = 0; i < numNodes; ++i) {
        std::cout << "  " << nodeLabels[i] << " --> { ";
        bool first = true;
        for (int neighbor : adjList[i]) {
            if (!first) std::cout << ", ";
            std::cout << nodeLabels[neighbor];
            first = false;
        }
        std::cout << " }\n";
    }
    std::cout << "\n";
}

void Graph::displayGraphVisual() const {
    std::cout << "\n  ╔══════════════════════════════════════════╗\n";
    std::cout << "  ║         GRAPH CONNECTIONS                ║\n";
    std::cout << "  ╚══════════════════════════════════════════╝\n\n";

    std::cout << "  Nodes: { ";
    for (int i = 0; i < numNodes; ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << nodeLabels[i];
    }
    std::cout << " }\n\n  Edges:\n";

    int edgeCount = 0;
    for (int i = 0; i < numNodes; ++i) {
        for (int j = i + 1; j < numNodes; ++j) {
            if (adjMatrix[i][j]) {
                std::cout << "    " << nodeLabels[i]
                          << " -------- " << nodeLabels[j] << "\n";
                ++edgeCount;
            }
        }
    }
    std::cout << "\n  Total Edges: " << edgeCount << "\n\n";
}

// ── Difficulty Helpers ──────────────────────────────────────────────────────

std::string Graph::difficultyToString(Difficulty d) {
    switch (d) {
        case EASY:   return "Easy (5 nodes)";
        case MEDIUM: return "Medium (8 nodes)";
        case HARD:   return "Hard (12 nodes)";
        default:     return "Unknown";
    }
}

int Graph::difficultyToNodeCount(Difficulty d) {
    switch (d) {
        case EASY:   return 5;
        case MEDIUM: return 8;
        case HARD:   return 12;
        default:     return 5;
    }
}
