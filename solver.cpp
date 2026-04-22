

#include "solver.h"

// ── Constructor ─────────────────────────────────────────────────────────────

HamiltonianSolver::HamiltonianSolver(const Graph& g)
    : graph(g), numNodes(g.getNumNodes()) {}

// ── Backtracking Core ───────────────────────────────────────────────────────

bool HamiltonianSolver::backtrack(int current, std::vector<bool>& visited,
                                   std::vector<int>& path, int count,
                                   int& explored) {
    ++explored;

    // Base case: all nodes have been visited
    if (count == numNodes) {
        return true;
    }

    // Try each neighbor of the current node
    std::vector<int> neighbors = graph.getNeighbors(current);
    for (int next : neighbors) {
        if (!visited[next]) {
            // Choose: visit this neighbor
            visited[next] = true;
            path.push_back(next);

            // Explore: recursively try to extend the path
            if (backtrack(next, visited, path, count + 1, explored)) {
                return true;
            }

            // Backtrack: undo the choice
            path.pop_back();
            visited[next] = false;
        }
    }

    return false;  // No valid path from this state
}

// ── Solve from Start Node ───────────────────────────────────────────────────

SolverResult HamiltonianSolver::solve(int startNode) {
    SolverResult result;
    result.type = NONE;
    result.nodesExplored = 0;

    if (startNode < 0 || startNode >= numNodes) {
        return result;
    }

    std::vector<bool> visited(numNodes, false);
    std::vector<int>  path;

    visited[startNode] = true;
    path.push_back(startNode);

    if (backtrack(startNode, visited, path, 1, result.nodesExplored)) {
        result.path = path;
        result.type = classifyPath(graph, path);
    }

    return result;
}

// ── Solve from Partial Path ─────────────────────────────────────────────────

SolverResult HamiltonianSolver::solveFromPartial(
    int startNode, const std::vector<int>& partialPath) {

    SolverResult result;
    result.type = NONE;
    result.nodesExplored = 0;

    if (partialPath.empty()) {
        return solve(startNode);
    }

    std::vector<bool> visited(numNodes, false);
    std::vector<int>  path = partialPath;

    // Mark all nodes in the partial path as visited
    for (int node : partialPath) {
        if (node < 0 || node >= numNodes) return result;
        visited[node] = true;
    }

    int current = partialPath.back();
    int count = static_cast<int>(partialPath.size());

    // If the partial path already covers all nodes
    if (count == numNodes) {
        result.path = path;
        result.type = classifyPath(graph, path);
        return result;
    }

    if (backtrack(current, visited, path, count, result.nodesExplored)) {
        result.path = path;
        result.type = classifyPath(graph, path);
    }

    return result;
}

// ── Hint System ─────────────────────────────────────────────────────────────

int HamiltonianSolver::getHint(const std::vector<int>& currentPath) {
    if (currentPath.empty()) return -1;

    int startNode = currentPath.front();

    // Try to solve from the current partial path
    SolverResult result = solveFromPartial(startNode, currentPath);

    if (result.type != NONE && result.path.size() > currentPath.size()) {
        // Return the next node in the solution path
        return result.path[currentPath.size()];
    }

    return -1;  // No valid continuation found
}

// ── Path Classification ─────────────────────────────────────────────────────

PathType HamiltonianSolver::classifyPath(const Graph& g,
                                          const std::vector<int>& path) {
    int n = g.getNumNodes();

    // Must visit all nodes exactly once
    if (static_cast<int>(path.size()) != n) {
        return NONE;
    }

    // Check for duplicates
    std::set<int> unique(path.begin(), path.end());
    if (static_cast<int>(unique.size()) != n) {
        return NONE;
    }

    // Check if it forms a cycle (last node connects back to first)
    if (g.isEdge(path.back(), path.front())) {
        return HAMILTONIAN_CYCLE;
    }

    return HAMILTONIAN_PATH;
}
