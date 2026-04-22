/**
 * ============================================================================
 *  graph.h - Graph Data Structure Module
 * ============================================================================
 *  Provides graph representation using both adjacency matrix and adjacency
 *  list. Supports graph generation for multiple difficulty levels.
 *
 *  Concepts: Adjacency Matrix, Adjacency List, Graph Representation
 * ============================================================================
 */

#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <set>
#include <random>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <ctime>

// ── Difficulty Levels ───────────────────────────────────────────────────────

enum Difficulty {
    EASY   = 0,  // 5 nodes  — small graph
    MEDIUM = 1,  // 8 nodes  — medium graph
    HARD   = 2   // 12 nodes — large graph
};

// ── Graph Class ─────────────────────────────────────────────────────────────

class Graph {
private:
    int numNodes;
    std::vector<std::vector<int>> adjMatrix;     // Adjacency Matrix
    std::vector<std::set<int>>    adjList;        // Adjacency List
    std::vector<std::string>      nodeLabels;     // Human-readable labels
    Difficulty difficulty;

    /**
     * Generates a random graph that is guaranteed to contain at least one
     * Hamiltonian path. It does this by first creating a random Hamiltonian
     * path, then adding extra edges to make the puzzle non-trivial.
     */
    void generateGraph();

public:
    Graph();
    explicit Graph(Difficulty diff);

    // ── Accessors ───────────────────────────────────────────────────────
    int                                    getNumNodes()   const;
    Difficulty                             getDifficulty() const;
    const std::vector<std::vector<int>>&   getAdjMatrix()  const;
    const std::vector<std::set<int>>&      getAdjList()    const;
    const std::vector<std::string>&        getNodeLabels() const;

    // ── Query ───────────────────────────────────────────────────────────
    bool isEdge(int u, int v)    const;
    int  getDegree(int node)     const;
    std::vector<int> getNeighbors(int node) const;

    // ── Display ─────────────────────────────────────────────────────────
    void displayAdjMatrix()  const;
    void displayAdjList()    const;
    void displayGraphVisual() const;

    // ── Difficulty Helpers ──────────────────────────────────────────────
    static std::string difficultyToString(Difficulty d);
    static int         difficultyToNodeCount(Difficulty d);
};

#endif // GRAPH_H
