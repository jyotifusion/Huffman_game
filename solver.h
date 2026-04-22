/**
 * ============================================================================
 *  solver.h - Hamiltonian Path/Cycle Solver Module
 * ============================================================================
 *  Uses backtracking and DFS to find Hamiltonian paths and cycles in a graph.
 *  Provides hint generation for the interactive game.
 *
 *  Concepts: Depth First Search (DFS), Backtracking Algorithm
 * ============================================================================
 */

#ifndef SOLVER_H
#define SOLVER_H

#include "graph.h"
#include <vector>
#include <functional>

// ── Result Types ────────────────────────────────────────────────────────────

enum PathType {
    NONE,              // No valid path found
    HAMILTONIAN_PATH,  // All nodes visited exactly once
    HAMILTONIAN_CYCLE  // All nodes visited exactly once + return to start
};

struct SolverResult {
    PathType           type;
    std::vector<int>   path;     // The complete Hamiltonian path/cycle
    int                nodesExplored;  // DFS nodes explored (educational)
};

// ── Solver Class ────────────────────────────────────────────────────────────

class HamiltonianSolver {
private:
    const Graph& graph;
    int numNodes;

    /**
     * Recursive backtracking DFS to find a Hamiltonian path from the
     * current node, given the set of already-visited nodes.
     *
     * @param current   The current node in the traversal
     * @param visited   Boolean array tracking visited nodes
     * @param path      The path built so far
     * @param count     Number of nodes visited so far
     * @param explored  Counter for educational display (nodes explored)
     * @return true if a Hamiltonian path was found from this state
     */
    bool backtrack(int current, std::vector<bool>& visited,
                   std::vector<int>& path, int count, int& explored);

public:
    explicit HamiltonianSolver(const Graph& g);

    // ── Solving ─────────────────────────────────────────────────────────

    /**
     * Find a Hamiltonian path starting from the given node.
     * Returns the result including the path type (PATH or CYCLE).
     */
    SolverResult solve(int startNode);

    /**
     * Find a Hamiltonian path starting from the given node, with some
     * nodes already visited (partial path). Used for hint generation.
     */
    SolverResult solveFromPartial(int startNode,
                                  const std::vector<int>& partialPath);

    /**
     * Get a hint: returns the next recommended node to visit, given
     * the current partial path.  Returns -1 if no valid continuation.
     */
    int getHint(const std::vector<int>& currentPath);

    /**
     * Check if a completed path is a Hamiltonian Path or Cycle.
     */
    static PathType classifyPath(const Graph& g,
                                 const std::vector<int>& path);
};

#endif // SOLVER_H
