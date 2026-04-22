/**
 * ============================================================================
 *  game.h - Game Engine Module
 * ============================================================================
 *  Manages the interactive game loop, input handling, scoring, hints, and
 *  game state transitions.
 *
 *  Concepts: State Management, User Input Handling, Scoring System
 * ============================================================================
 */

#ifndef GAME_H
#define GAME_H

#include "graph.h"
#include "solver.h"
#include <vector>
#include <set>
#include <chrono>
#include <string>

// ── Score Structure ─────────────────────────────────────────────────────────

struct Score {
    int    totalMoves;
    int    hintsUsed;
    double timeTakenSeconds;
    int    difficultyBonus;
    int    finalScore;

    void calculate();
    void display() const;
};

// ── Game State ──────────────────────────────────────────────────────────────

enum GameState {
    STATE_MENU,
    STATE_DIFFICULTY_SELECT,
    STATE_PLAYING,
    STATE_WIN,
    STATE_LOSE,
    STATE_QUIT
};

// ── Game Class ──────────────────────────────────────────────────────────────

class Game {
private:
    Graph*              graph;
    HamiltonianSolver*  solver;
    GameState           state;
    Difficulty          difficulty;

    // ── Player State ────────────────────────────────────────────────────
    std::vector<int>    path;          // Nodes visited in order
    std::set<int>       visitedSet;    // Quick lookup for visited nodes
    int                 currentNode;   // Current position
    int                 startNode;     // Starting node
    int                 hintsUsed;
    int                 totalMoves;

    // ── Timing ──────────────────────────────────────────────────────────
    std::chrono::steady_clock::time_point startTime;
    double elapsedSeconds;

    // ── Internal Methods ────────────────────────────────────────────────
    void showMainMenu();
    void showDifficultyMenu();
    void initializeGame();
    void showGameBoard();
    void processPlayerMove();
    void handleWin();
    void handleLose(const std::string& reason);
    void showHint();
    void showSolution();
    void showEducationalInfo();
    void clearScreen();
    void pauseScreen();

    // ── Display Helpers ─────────────────────────────────────────────────
    void printHeader(const std::string& title);
    void printDivider(char ch = '-', int len = 60);
    void printColorStatus();

public:
    Game();
    ~Game();

    /**
     * Main game loop — runs until the user quits.
     */
    void run();
};

#endif // GAME_H
