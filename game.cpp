

#include "game.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <cctype>
#include <limits>

#ifdef _WIN32
#include <cstdlib>
#define CLEAR_CMD "cls"
#else
#define CLEAR_CMD "clear"
#endif

// ── Score ───────────────────────────────────────────────────────────────────

void Score::calculate() {
    // Base score: 100 points per move on the correct path
    finalScore = totalMoves * 100;

    // Difficulty bonus
    finalScore += difficultyBonus;

    // Hint penalty: -50 per hint used
    finalScore -= hintsUsed * 50;

    // Time bonus: faster completion = more points
    if (timeTakenSeconds < 30.0)       finalScore += 500;
    else if (timeTakenSeconds < 60.0)  finalScore += 300;
    else if (timeTakenSeconds < 120.0) finalScore += 100;

    if (finalScore < 0) finalScore = 0;
}

void Score::display() const {
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════╗\n";
    std::cout << "  ║            SCORE BREAKDOWN               ║\n";
    std::cout << "  ╠══════════════════════════════════════════╣\n";
    std::cout << "  ║  Moves Made      : " << std::setw(5) << totalMoves
              << "                ║\n";
    std::cout << "  ║  Hints Used      : " << std::setw(5) << hintsUsed
              << "                ║\n";
    std::cout << "  ║  Time Taken      : " << std::setw(5)
              << std::fixed << std::setprecision(1) << timeTakenSeconds
              << "s               ║\n";
    std::cout << "  ║  Difficulty Bonus: " << std::setw(5) << difficultyBonus
              << "                ║\n";
    std::cout << "  ╠══════════════════════════════════════════╣\n";
    std::cout << "  ║  FINAL SCORE     : " << std::setw(5) << finalScore
              << "                ║\n";
    std::cout << "  ╚══════════════════════════════════════════╝\n";
}

// ── Game Constructor / Destructor ───────────────────────────────────────────

Game::Game()
    : graph(nullptr), solver(nullptr), state(STATE_MENU),
      difficulty(EASY), currentNode(-1), startNode(-1),
      hintsUsed(0), totalMoves(0), elapsedSeconds(0.0) {}

Game::~Game() {
    delete graph;
    delete solver;
}

// ── Utility ─────────────────────────────────────────────────────────────────

void Game::clearScreen() {
    std::system(CLEAR_CMD);
}

void Game::pauseScreen() {
    std::cout << "\n  Press Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void Game::printHeader(const std::string& title) {
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════════════════╗\n";
    std::cout << "  ║";
    int pad = 54 - static_cast<int>(title.size());
    int left = pad / 2;
    int right = pad - left;
    for (int i = 0; i < left; ++i) std::cout << ' ';
    std::cout << title;
    for (int i = 0; i < right; ++i) std::cout << ' ';
    std::cout << "║\n";
    std::cout << "  ╚══════════════════════════════════════════════════════╝\n";
}

void Game::printDivider(char ch, int len) {
    std::cout << "  ";
    for (int i = 0; i < len; ++i) std::cout << ch;
    std::cout << "\n";
}

// ── Main Menu ───────────────────────────────────────────────────────────────

void Game::showMainMenu() {
    clearScreen();
    std::cout << R"(
   ╔═══════════════════════════════════════════════════════════╗
   ║                                                           ║
   ║     ██╗  ██╗ █████╗ ███╗   ███╗██╗██╗  ████████╗         ║
   ║     ██║  ██║██╔══██╗████╗ ████║██║██║  ╚══██╔══╝         ║
   ║     ███████║███████║██╔████╔██║██║██║     ██║             ║
   ║     ██╔══██║██╔══██║██║╚██╔╝██║██║██║     ██║             ║
   ║     ██║  ██║██║  ██║██║ ╚═╝ ██║██║███████╗██║             ║
   ║     ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝     ╚═╝╚═╝╚══════╝╚═╝             ║
   ║                                                           ║
   ║          PATH  &  CYCLE  PUZZLE  GAME                     ║
   ║                                                           ║
   ║   Visit every node exactly once to find a                 ║
   ║   Hamiltonian Path — or complete the cycle!               ║
   ║                                                           ║
   ╠═══════════════════════════════════════════════════════════╣
   ║                                                           ║
   ║   [1]  Start New Game                                     ║
   ║   [2]  Learn About Hamiltonian Paths                      ║
   ║   [3]  Quit                                               ║
   ║                                                           ║
   ╚═══════════════════════════════════════════════════════════╝
)";
    std::cout << "  Enter your choice: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    switch (choice) {
        case 1: state = STATE_DIFFICULTY_SELECT; break;
        case 2: showEducationalInfo(); break;
        case 3: state = STATE_QUIT; break;
        default:
            std::cout << "  Invalid choice. Try again.\n";
            pauseScreen();
            break;
    }
}

// ── Difficulty Selection ────────────────────────────────────────────────────

void Game::showDifficultyMenu() {
    clearScreen();
    printHeader("SELECT DIFFICULTY");
    std::cout << "\n";
    std::cout << "  [1]  Easy   — 5 nodes   (Beginner)\n";
    std::cout << "  [2]  Medium — 8 nodes   (Intermediate)\n";
    std::cout << "  [3]  Hard   — 12 nodes  (Advanced)\n";
    std::cout << "  [0]  Back to Main Menu\n";
    std::cout << "\n  Enter your choice: ";

    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    switch (choice) {
        case 1: difficulty = EASY;   initializeGame(); break;
        case 2: difficulty = MEDIUM; initializeGame(); break;
        case 3: difficulty = HARD;   initializeGame(); break;
        case 0: state = STATE_MENU; break;
        default:
            std::cout << "  Invalid choice.\n";
            pauseScreen();
            break;
    }
}

// ── Initialize Game ─────────────────────────────────────────────────────────

void Game::initializeGame() {
    // Clean up previous game
    delete graph;
    delete solver;

    // Create new graph and solver
    graph  = new Graph(difficulty);
    solver = new HamiltonianSolver(*graph);

    // Reset player state
    path.clear();
    visitedSet.clear();
    currentNode = -1;
    startNode   = -1;
    hintsUsed   = 0;
    totalMoves  = 0;

    // Show graph and let user pick starting node
    clearScreen();
    printHeader("NEW GAME - " + Graph::difficultyToString(difficulty));

    graph->displayGraphVisual();
    graph->displayAdjList();

    std::cout << "  Available nodes: ";
    for (int i = 0; i < graph->getNumNodes(); ++i) {
        std::cout << graph->getNodeLabels()[i] << " ";
    }
    std::cout << "\n\n  Choose your starting node: ";

    std::string input;
    std::getline(std::cin, input);

    // Convert input to uppercase
    std::transform(input.begin(), input.end(), input.begin(), ::toupper);

    // Find the node index
    int nodeIdx = -1;
    for (int i = 0; i < graph->getNumNodes(); ++i) {
        if (graph->getNodeLabels()[i] == input) {
            nodeIdx = i;
            break;
        }
    }

    if (nodeIdx == -1) {
        std::cout << "  Invalid node! Returning to menu.\n";
        pauseScreen();
        state = STATE_MENU;
        return;
    }

    // Set starting state
    startNode   = nodeIdx;
    currentNode = nodeIdx;
    path.push_back(nodeIdx);
    visitedSet.insert(nodeIdx);
    totalMoves = 0;

    // Start timer
    startTime = std::chrono::steady_clock::now();
    state = STATE_PLAYING;
}

// ── Game Board Display ──────────────────────────────────────────────────────

void Game::printColorStatus() {
    const auto& labels = graph->getNodeLabels();
    int n = graph->getNumNodes();

    std::cout << "  Node Status:\n  ";
    for (int i = 0; i < n; ++i) {
        if (i == currentNode) {
            std::cout << "[>" << labels[i] << "<]";  // Current node
        } else if (visitedSet.count(i)) {
            std::cout << "[" << labels[i] << " x]";  // Visited
        } else {
            std::cout << "[ " << labels[i] << " ]";  // Unvisited
        }
        std::cout << " ";
    }
    std::cout << "\n\n";
    std::cout << "  Legend:  [>X<] = Current   [X x] = Visited   [ X ] = Unvisited\n";
}

void Game::showGameBoard() {
    clearScreen();
    printHeader("HAMILTONIAN PATH PUZZLE");

    const auto& labels = graph->getNodeLabels();

    // Show difficulty and moves
    std::cout << "\n  Difficulty: " << Graph::difficultyToString(difficulty)
              << "    Moves: " << totalMoves
              << "    Hints: " << hintsUsed << "\n";
    printDivider('-', 56);

    // Show the graph connections
    graph->displayAdjList();

    // Show node status
    printColorStatus();

    printDivider('-', 56);

    // Show path so far
    std::cout << "  Your path: ";
    for (size_t i = 0; i < path.size(); ++i) {
        if (i > 0) std::cout << " -> ";
        std::cout << labels[path[i]];
    }
    std::cout << "\n";

    // Show progress
    int visited = static_cast<int>(visitedSet.size());
    int total   = graph->getNumNodes();
    std::cout << "  Progress:  " << visited << "/" << total << " nodes visited";

    // Progress bar
    std::cout << "  [";
    int barLen = 20;
    int filled = (visited * barLen) / total;
    for (int i = 0; i < barLen; ++i) {
        std::cout << (i < filled ? "#" : ".");
    }
    std::cout << "]\n";

    printDivider('-', 56);

    // Show available moves
    std::cout << "\n  Available moves from " << labels[currentNode] << ": ";
    std::vector<int> neighbors = graph->getNeighbors(currentNode);
    bool hasValidMove = false;
    for (int nb : neighbors) {
        if (!visitedSet.count(nb)) {
            std::cout << labels[nb] << " ";
            hasValidMove = true;
        }
    }

    if (!hasValidMove && static_cast<int>(visitedSet.size()) < graph->getNumNodes()) {
        std::cout << "(none — you're stuck!)";
        handleLose("No valid moves remaining! You're stuck.");
        return;
    }
    std::cout << "\n\n";
}

// ── Process Player Move ─────────────────────────────────────────────────────

void Game::processPlayerMove() {
    const auto& labels = graph->getNodeLabels();

    std::cout << "  Commands:  [node letter] = Move   [H] = Hint   [S] = Show Solution   [Q] = Quit\n";
    std::cout << "  Enter your move: ";

    std::string input;
    std::getline(std::cin, input);

    // Trim and uppercase
    while (!input.empty() && input.back() == ' ') input.pop_back();
    while (!input.empty() && input.front() == ' ') input.erase(input.begin());
    std::transform(input.begin(), input.end(), input.begin(), ::toupper);

    if (input.empty()) return;

    // Handle commands
    if (input == "Q" || input == "QUIT") {
        state = STATE_MENU;
        return;
    }
    if (input == "H" || input == "HINT") {
        showHint();
        pauseScreen();
        return;
    }
    if (input == "S" || input == "SOLUTION") {
        showSolution();
        pauseScreen();
        state = STATE_MENU;
        return;
    }

    // Find the target node
    int targetNode = -1;
    for (int i = 0; i < graph->getNumNodes(); ++i) {
        if (labels[i] == input) {
            targetNode = i;
            break;
        }
    }

    // Validate: node exists
    if (targetNode == -1) {
        std::cout << "\n  [!] Invalid node '" << input << "'. Node does not exist.\n";
        handleLose("Invalid node entered! Game over.");
        return;
    }

    // Validate: edge exists
    if (!graph->isEdge(currentNode, targetNode)) {
        std::cout << "\n  [!] No edge between " << labels[currentNode]
                  << " and " << labels[targetNode] << "!\n";
        handleLose("Moved to a non-adjacent node! Game over.");
        return;
    }

    // Validate: not visited
    if (visitedSet.count(targetNode)) {
        std::cout << "\n  [!] Node " << labels[targetNode]
                  << " has already been visited!\n";
        handleLose("Revisited an already-visited node! Game over.");
        return;
    }

    // Valid move!
    currentNode = targetNode;
    path.push_back(targetNode);
    visitedSet.insert(targetNode);
    ++totalMoves;

    // Check win condition
    if (static_cast<int>(visitedSet.size()) == graph->getNumNodes()) {
        // Calculate elapsed time
        auto endTime = std::chrono::steady_clock::now();
        elapsedSeconds = std::chrono::duration<double>(endTime - startTime).count();
        state = STATE_WIN;
    }
}

// ── Win Handler ─────────────────────────────────────────────────────────────

void Game::handleWin() {
    clearScreen();

    // Classify the path
    PathType type = HamiltonianSolver::classifyPath(*graph, path);
    const auto& labels = graph->getNodeLabels();

    if (type == HAMILTONIAN_CYCLE) {
        printHeader("HAMILTONIAN CYCLE FOUND!");
        std::cout << R"(
     **    CONGRATULATIONS!   **
     You found a HAMILTONIAN CYCLE!
     All nodes visited exactly once AND
     the last node connects back to the start!
)";
    } else {
        printHeader("HAMILTONIAN PATH FOUND!");
        std::cout << R"(
     **    CONGRATULATIONS!   **
     You found a HAMILTONIAN PATH!
     All nodes visited exactly once!
)";
    }

    // Show the complete path
    std::cout << "\n  Your winning path:\n  ";
    for (size_t i = 0; i < path.size(); ++i) {
        if (i > 0) std::cout << " -> ";
        std::cout << labels[path[i]];
    }
    if (type == HAMILTONIAN_CYCLE) {
        std::cout << " -> " << labels[path[0]] << " (cycle!)";
    }
    std::cout << "\n";

    // Score
    Score score;
    score.totalMoves      = totalMoves;
    score.hintsUsed       = hintsUsed;
    score.timeTakenSeconds = elapsedSeconds;
    switch (difficulty) {
        case EASY:   score.difficultyBonus = 100;  break;
        case MEDIUM: score.difficultyBonus = 300;  break;
        case HARD:   score.difficultyBonus = 600;  break;
    }
    if (type == HAMILTONIAN_CYCLE) score.difficultyBonus += 200;  // Cycle bonus
    score.calculate();
    score.display();

    pauseScreen();
    state = STATE_MENU;
}

// ── Lose Handler ────────────────────────────────────────────────────────────

void Game::handleLose(const std::string& reason) {
    auto endTime = std::chrono::steady_clock::now();
    elapsedSeconds = std::chrono::duration<double>(endTime - startTime).count();

    std::cout << "\n";
    printDivider('=', 56);
    std::cout << "  GAME OVER: " << reason << "\n";
    printDivider('=', 56);

    const auto& labels = graph->getNodeLabels();
    std::cout << "\n  Your path was:\n  ";
    for (size_t i = 0; i < path.size(); ++i) {
        if (i > 0) std::cout << " -> ";
        std::cout << labels[path[i]];
    }
    std::cout << "\n  (" << visitedSet.size() << "/" << graph->getNumNodes()
              << " nodes visited)\n";

    std::cout << "\n  Would you like to see the correct solution? (Y/N): ";
    std::string input;
    std::getline(std::cin, input);
    std::transform(input.begin(), input.end(), input.begin(), ::toupper);

    if (input == "Y" || input == "YES") {
        showSolution();
    }

    pauseScreen();
    state = STATE_MENU;
}

// ── Hint System ─────────────────────────────────────────────────────────────

void Game::showHint() {
    ++hintsUsed;

    int hint = solver->getHint(path);
    const auto& labels = graph->getNodeLabels();

    if (hint != -1) {
        std::cout << "\n  ╔═══════════════════════════════════════╗\n";
        std::cout << "  ║  HINT: Try moving to node " << std::setw(2)
                  << labels[hint] << "           ║\n";
        std::cout << "  ╚═══════════════════════════════════════╝\n";
        std::cout << "  (The backtracking algorithm explored the graph\n";
        std::cout << "   to find a valid continuation of your path.)\n";
    } else {
        std::cout << "\n  ╔═══════════════════════════════════════╗\n";
        std::cout << "  ║  HINT: No valid path from here!       ║\n";
        std::cout << "  ║  Your current path is a dead end.     ║\n";
        std::cout << "  ╚═══════════════════════════════════════╝\n";
    }
}

// ── Show Solution ───────────────────────────────────────────────────────────

void Game::showSolution() {
    const auto& labels = graph->getNodeLabels();

    std::cout << "\n";
    printHeader("SOLUTION (via Backtracking)");

    SolverResult result = solver->solve(startNode);

    if (result.type != NONE) {
        std::cout << "\n  A valid ";
        if (result.type == HAMILTONIAN_CYCLE)
            std::cout << "Hamiltonian CYCLE";
        else
            std::cout << "Hamiltonian PATH";
        std::cout << " from node " << labels[startNode] << ":\n\n  ";

        for (size_t i = 0; i < result.path.size(); ++i) {
            if (i > 0) std::cout << " -> ";
            std::cout << labels[result.path[i]];
        }
        if (result.type == HAMILTONIAN_CYCLE) {
            std::cout << " -> " << labels[result.path[0]];
        }

        std::cout << "\n\n  Algorithm Stats:\n";
        std::cout << "  - Nodes explored by DFS: " << result.nodesExplored << "\n";
        std::cout << "  - Path length: " << result.path.size() << " nodes\n";
    } else {
        std::cout << "\n  No Hamiltonian path exists from node "
                  << labels[startNode] << ".\n";
        std::cout << "  (This shouldn't happen with generated graphs!)\n";
    }
    std::cout << "\n";
}

// ── Educational Information ─────────────────────────────────────────────────

void Game::showEducationalInfo() {
    clearScreen();
    std::cout << R"(
  ╔══════════════════════════════════════════════════════════════╗
  ║           HAMILTONIAN PATH & CYCLE — EXPLAINED              ║
  ╚══════════════════════════════════════════════════════════════╝

  WHAT IS A HAMILTONIAN PATH?
  ────────────────────────────
  A Hamiltonian Path is a path in a graph that visits every
  vertex (node) exactly once. Unlike Eulerian paths (which visit
  every edge), Hamiltonian paths focus on visiting every node.

  Example:   A - B - C - D - E
  If this path visits all nodes exactly once, it's Hamiltonian!

  WHAT IS A HAMILTONIAN CYCLE?
  ────────────────────────────
  A Hamiltonian Cycle is a Hamiltonian Path where the last node
  connects back to the first node, forming a closed loop.

  Example:   A - B - C - D - E - A  (cycle!)

  WHY IS IT HARD?
  ────────────────
  Finding a Hamiltonian Path is an NP-complete problem. There's
  no known efficient algorithm — we use backtracking (trying all
  possibilities and undoing bad choices) to solve it.

  ALGORITHMS USED IN THIS GAME:
  ──────────────────────────────
  1. Graph Representation  — Adjacency Matrix & Adjacency List
  2. Depth First Search    — Systematic graph exploration
  3. Backtracking          — Try, fail, undo, try again
  4. Sets & Vectors        — Tracking visited nodes efficiently

  BACKTRACKING ALGORITHM (Pseudocode):
  ─────────────────────────────────────
  function findHamiltonianPath(node, visited, path):
      if all nodes visited:
          return SUCCESS
      for each neighbor of node:
          if neighbor not visited:
              mark neighbor as visited
              add neighbor to path
              if findHamiltonianPath(neighbor, visited, path):
                  return SUCCESS
              remove neighbor from path      ← BACKTRACK
              unmark neighbor as visited      ← BACKTRACK
      return FAILURE

)";
    pauseScreen();
}

// ── Main Game Loop ──────────────────────────────────────────────────────────

void Game::run() {
    state = STATE_MENU;

    while (state != STATE_QUIT) {
        switch (state) {
            case STATE_MENU:
                showMainMenu();
                break;

            case STATE_DIFFICULTY_SELECT:
                showDifficultyMenu();
                break;

            case STATE_PLAYING:
                showGameBoard();
                if (state == STATE_PLAYING) {  // Board display might change state
                    processPlayerMove();
                }
                break;

            case STATE_WIN:
                handleWin();
                break;

            default:
                state = STATE_MENU;
                break;
        }
    }

    clearScreen();
    std::cout << "\n  Thanks for playing! Goodbye.\n\n";
}
