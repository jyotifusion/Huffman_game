/* ============================================================================
   Hamiltonian Path & Cycle Puzzle Game — JavaScript Engine
   ============================================================================ */

// ── Game State ──
const state = {
    nodes: [], edges: [], adjList: {},
    path: [], visited: new Set(),
    currentNode: null, startNode: null,
    difficulty: 'easy', phase: 'select_start',
    moves: 0, hints: 0, startTime: null, timerInterval: null,
    hintNode: null, solutionPath: null
};

const NODE_COLORS = ['#a78bfa','#60a5fa','#34d399','#f472b6','#fbbf24',
    '#f87171','#818cf8','#2dd4bf','#fb923c','#e879f9','#38bdf8','#a3e635'];
const DIFF_SIZES = { easy: 5, medium: 8, hard: 12 };

// ── Screen Management ──
function showScreen(id) {
    document.querySelectorAll('.screen').forEach(s => s.classList.remove('active'));
    document.getElementById(id).classList.add('active');
}

// ── Graph Generation (mirrors C++ logic) ──
function generateGraph(numNodes) {
    const nodes = [];
    for (let i = 0; i < numNodes; i++) {
        nodes.push({ id: i, label: String.fromCharCode(65 + i), x: 0, y: 0 });
    }

    const edges = [];
    const adjList = {};
    nodes.forEach(n => adjList[n.id] = new Set());

    function addEdge(u, v) {
        if (u !== v && !adjList[u].has(v)) {
            adjList[u].add(v); adjList[v].add(u);
            edges.push([u, v]);
        }
    }

    // Random permutation → guaranteed Hamiltonian path
    const perm = [...Array(numNodes).keys()];
    for (let i = perm.length - 1; i > 0; i--) {
        const j = Math.floor(Math.random() * (i + 1));
        [perm[i], perm[j]] = [perm[j], perm[i]];
    }
    for (let i = 0; i < numNodes - 1; i++) addEdge(perm[i], perm[i + 1]);

    // 50% chance to close cycle
    if (Math.random() > 0.5) addEdge(perm[0], perm[numNodes - 1]);

    // Extra edges based on difficulty
    const extra = { easy: Math.floor(numNodes / 2), medium: numNodes, hard: Math.floor(numNodes * 1.5) };
    let remaining = extra[state.difficulty] || numNodes;
    let attempts = 0;
    while (remaining > 0 && attempts < numNodes * numNodes) {
        const u = Math.floor(Math.random() * numNodes);
        const v = Math.floor(Math.random() * numNodes);
        if (u !== v && !adjList[u].has(v)) { addEdge(u, v); remaining--; }
        attempts++;
    }

    // Position nodes in a circle
    const canvas = document.getElementById('graphCanvas');
    const cx = canvas.width / 2, cy = canvas.height / 2;
    const radius = Math.min(cx, cy) * 0.65;
    nodes.forEach((n, i) => {
        const angle = (2 * Math.PI * i / numNodes) - Math.PI / 2;
        n.x = cx + radius * Math.cos(angle);
        n.y = cy + radius * Math.sin(angle);
    });

    return { nodes, edges, adjList };
}

// ── Backtracking Solver ──
function solveHamiltonian(adjList, startNode, numNodes) {
    const visited = new Set([startNode]);
    const path = [startNode];

    function backtrack() {
        if (path.length === numNodes) return true;
        const neighbors = [...adjList[path[path.length - 1]]].sort(() => Math.random() - 0.5);
        for (const next of neighbors) {
            if (!visited.has(next)) {
                visited.add(next); path.push(next);
                if (backtrack()) return true;
                path.pop(); visited.delete(next);
            }
        }
        return false;
    }

    return backtrack() ? [...path] : null;
}

function solveFromPartial(adjList, partialPath, numNodes) {
    const visited = new Set(partialPath);
    const path = [...partialPath];

    function backtrack() {
        if (path.length === numNodes) return true;
        const neighbors = [...adjList[path[path.length - 1]]];
        for (const next of neighbors) {
            if (!visited.has(next)) {
                visited.add(next); path.push(next);
                if (backtrack()) return true;
                path.pop(); visited.delete(next);
            }
        }
        return false;
    }

    return backtrack() ? [...path] : null;
}

// ── Start Game ──
function startGame(diff) {
    state.difficulty = diff;
    state.phase = 'select_start';
    state.path = []; state.visited = new Set();
    state.currentNode = null; state.startNode = null;
    state.moves = 0; state.hints = 0;
    state.hintNode = null; state.solutionPath = null;
    if (state.timerInterval) clearInterval(state.timerInterval);

    showScreen('gameScreen');
    const canvas = document.getElementById('graphCanvas');
    resizeCanvas(canvas);

    const numNodes = DIFF_SIZES[diff];
    const { nodes, edges, adjList } = generateGraph(numNodes);
    state.nodes = nodes; state.edges = edges; state.adjList = adjList;

    document.getElementById('gameTitle').textContent =
        `${diff.charAt(0).toUpperCase() + diff.slice(1)} — ${numNodes} Nodes`;
    document.getElementById('graphInstructions').textContent = 'Click a node to select your starting position';
    document.getElementById('moveCount').textContent = '0';
    document.getElementById('hintCount').textContent = '0';
    document.getElementById('timeDisplay').textContent = '0:00';
    document.getElementById('btnHint').disabled = true;
    document.getElementById('btnSolution').disabled = true;

    updatePathDisplay();
    updateProgressBar();
    updateAdjList();
    drawGraph();
}

function resizeCanvas(canvas) {
    const rect = canvas.parentElement.getBoundingClientRect();
    canvas.width = rect.width - 40;
    canvas.height = rect.height - 120;
}

// ── Drawing ──
function drawGraph() {
    const canvas = document.getElementById('graphCanvas');
    const ctx = canvas.getContext('2d');
    ctx.clearRect(0, 0, canvas.width, canvas.height);

    const nodeRadius = state.nodes.length <= 5 ? 26 : state.nodes.length <= 8 ? 22 : 18;

    // Draw edges
    state.edges.forEach(([u, v]) => {
        const a = state.nodes[u], b = state.nodes[v];
        const inPath = isEdgeInPath(u, v);
        ctx.beginPath();
        ctx.moveTo(a.x, a.y); ctx.lineTo(b.x, b.y);
        if (inPath) {
            ctx.strokeStyle = '#34d399'; ctx.lineWidth = 3.5;
            ctx.shadowColor = '#34d399'; ctx.shadowBlur = 10;
        } else {
            ctx.strokeStyle = 'rgba(255,255,255,0.1)'; ctx.lineWidth = 1.5;
            ctx.shadowBlur = 0;
        }
        ctx.stroke(); ctx.shadowBlur = 0;
    });

    // Draw path arrows (animated direction)
    for (let i = 0; i < state.path.length - 1; i++) {
        const a = state.nodes[state.path[i]], b = state.nodes[state.path[i + 1]];
        drawArrow(ctx, a, b, nodeRadius);
    }

    // Draw nodes
    state.nodes.forEach((node, i) => {
        ctx.beginPath();
        ctx.arc(node.x, node.y, nodeRadius, 0, Math.PI * 2);

        if (node.id === state.currentNode) {
            // Current node — glowing
            ctx.fillStyle = '#a78bfa';
            ctx.shadowColor = '#a78bfa'; ctx.shadowBlur = 20;
        } else if (state.visited.has(node.id)) {
            ctx.fillStyle = 'rgba(52,211,153,0.3)';
            ctx.shadowBlur = 0;
        } else if (node.id === state.hintNode) {
            ctx.fillStyle = 'rgba(251,191,36,0.35)';
            ctx.shadowColor = '#fbbf24'; ctx.shadowBlur = 15;
        } else {
            ctx.fillStyle = 'rgba(255,255,255,0.06)';
            ctx.shadowBlur = 0;
        }
        ctx.fill();
        ctx.shadowBlur = 0;

        // Border
        ctx.beginPath();
        ctx.arc(node.x, node.y, nodeRadius, 0, Math.PI * 2);
        if (node.id === state.currentNode) {
            ctx.strokeStyle = '#a78bfa'; ctx.lineWidth = 3;
        } else if (state.visited.has(node.id)) {
            ctx.strokeStyle = '#34d399'; ctx.lineWidth = 2;
        } else if (node.id === state.hintNode) {
            ctx.strokeStyle = '#fbbf24'; ctx.lineWidth = 2.5;
        } else {
            ctx.strokeStyle = 'rgba(255,255,255,0.15)'; ctx.lineWidth = 1.5;
        }
        ctx.stroke();

        // Label
        ctx.fillStyle = node.id === state.currentNode ? '#fff' :
            state.visited.has(node.id) ? '#34d399' : '#9ca3af';
        ctx.font = `${nodeRadius > 20 ? 14 : 12}px 'Inter', sans-serif`;
        ctx.fontWeight = '700';
        ctx.textAlign = 'center'; ctx.textBaseline = 'middle';
        ctx.fillText(node.label, node.x, node.y);

        // Visited check
        if (state.visited.has(node.id) && node.id !== state.currentNode) {
            ctx.fillStyle = '#34d399'; ctx.font = '10px sans-serif';
            ctx.fillText('✓', node.x + nodeRadius - 4, node.y - nodeRadius + 6);
        }
    });
}

function drawArrow(ctx, from, to, nodeR) {
    const angle = Math.atan2(to.y - from.y, to.x - from.x);
    const midX = (from.x + to.x) / 2, midY = (from.y + to.y) / 2;
    const size = 6;
    ctx.fillStyle = '#34d399';
    ctx.beginPath();
    ctx.moveTo(midX + size * Math.cos(angle), midY + size * Math.sin(angle));
    ctx.lineTo(midX + size * Math.cos(angle + 2.5), midY + size * Math.sin(angle + 2.5));
    ctx.lineTo(midX + size * Math.cos(angle - 2.5), midY + size * Math.sin(angle - 2.5));
    ctx.closePath(); ctx.fill();
}

function isEdgeInPath(u, v) {
    for (let i = 0; i < state.path.length - 1; i++) {
        if ((state.path[i] === u && state.path[i+1] === v) ||
            (state.path[i] === v && state.path[i+1] === u)) return true;
    }
    return false;
}

// ── Canvas Click Handler ──
document.getElementById('graphCanvas').addEventListener('click', (e) => {
    const canvas = e.target;
    const rect = canvas.getBoundingClientRect();
    const x = e.clientX - rect.left, y = e.clientY - rect.top;
    const nodeR = state.nodes.length <= 5 ? 26 : state.nodes.length <= 8 ? 22 : 18;

    const clicked = state.nodes.find(n =>
        Math.sqrt((n.x - x) ** 2 + (n.y - y) ** 2) <= nodeR + 5
    );
    if (!clicked) return;

    if (state.phase === 'select_start') {
        // Select starting node
        state.startNode = clicked.id;
        state.currentNode = clicked.id;
        state.path = [clicked.id];
        state.visited = new Set([clicked.id]);
        state.phase = 'playing';
        state.hintNode = null;
        state.startTime = Date.now();
        state.timerInterval = setInterval(updateTimer, 1000);
        document.getElementById('graphInstructions').textContent =
            'Click an adjacent unvisited node to move';
        document.getElementById('btnHint').disabled = false;
        document.getElementById('btnSolution').disabled = false;
    } else if (state.phase === 'playing') {
        handleMove(clicked.id);
    }

    updatePathDisplay();
    updateProgressBar();
    drawGraph();
});

// ── Handle Move ──
function handleMove(nodeId) {
    if (!state.adjList[state.currentNode].has(nodeId)) {
        flashInstruction('⚠ Not connected! Must be adjacent to current node.', true);
        return;
    }
    if (state.visited.has(nodeId)) {
        flashInstruction('⚠ Already visited! Each node can only be visited once.', true);
        return;
    }

    state.currentNode = nodeId;
    state.path.push(nodeId);
    state.visited.add(nodeId);
    state.moves++;
    state.hintNode = null;
    document.getElementById('moveCount').textContent = state.moves;

    // Check win
    if (state.visited.size === state.nodes.length) {
        clearInterval(state.timerInterval);
        state.phase = 'done';
        setTimeout(() => showResult(true), 500);
        return;
    }

    // Check if stuck
    const neighbors = [...state.adjList[nodeId]].filter(n => !state.visited.has(n));
    if (neighbors.length === 0) {
        clearInterval(state.timerInterval);
        state.phase = 'done';
        flashInstruction('💀 Stuck! No valid moves from here.', true);
        setTimeout(() => showResult(false), 1200);
    }
}

// ── UI Updates ──
function updatePathDisplay() {
    const container = document.getElementById('pathDisplay');
    if (state.path.length === 0) {
        container.innerHTML = '<span class="path-empty">Select a starting node...</span>';
        return;
    }
    let html = '';
    state.path.forEach((id, i) => {
        const color = NODE_COLORS[id % NODE_COLORS.length];
        if (i > 0) html += '<span class="path-arrow">→</span>';
        html += `<span class="path-node" style="background:${color}22;color:${color};border:1.5px solid ${color}">${state.nodes[id].label}</span>`;
    });
    container.innerHTML = html;
}

function updateProgressBar() {
    const total = state.nodes.length || 1;
    const done = state.visited.size;
    document.getElementById('progressFill').style.width = `${(done / total) * 100}%`;
    document.getElementById('progressText').textContent = `${done} / ${total} nodes`;
}

function updateAdjList() {
    const container = document.getElementById('adjListDisplay');
    let html = '';
    state.nodes.forEach(n => {
        const neighbors = [...(state.adjList[n.id] || [])].map(id => state.nodes[id].label).sort().join(', ');
        html += `<div class="adj-row"><span class="adj-node">${n.label}</span> → <span class="adj-neighbors">${neighbors}</span></div>`;
    });
    container.innerHTML = html;
}

function updateTimer() {
    const elapsed = Math.floor((Date.now() - state.startTime) / 1000);
    const m = Math.floor(elapsed / 60), s = elapsed % 60;
    document.getElementById('timeDisplay').textContent = `${m}:${s.toString().padStart(2, '0')}`;
}

function flashInstruction(msg, isError) {
    const el = document.getElementById('graphInstructions');
    el.textContent = msg;
    el.style.color = isError ? '#f87171' : '#34d399';
    setTimeout(() => {
        el.style.color = '';
        if (state.phase === 'playing')
            el.textContent = 'Click an adjacent unvisited node to move';
    }, 2500);
}

// ── Hint ──
function getHint() {
    if (state.phase !== 'playing') return;
    state.hints++;
    document.getElementById('hintCount').textContent = state.hints;

    const solution = solveFromPartial(state.adjList, state.path, state.nodes.length);
    if (solution && solution.length > state.path.length) {
        state.hintNode = solution[state.path.length];
        flashInstruction(`💡 Hint: Try node ${state.nodes[state.hintNode].label}`, false);
    } else {
        state.hintNode = null;
        flashInstruction('💡 No valid path from here — you may be stuck!', true);
    }
    drawGraph();
}

// ── Show Solution ──
function showSolution() {
    if (state.startNode === null) return;
    const solution = solveHamiltonian(state.adjList, state.startNode, state.nodes.length);
    if (!solution) { flashInstruction('No solution found!', true); return; }

    clearInterval(state.timerInterval);
    state.phase = 'done';

    // Animate solution
    state.path = [solution[0]];
    state.visited = new Set([solution[0]]);
    state.currentNode = solution[0];

    let i = 1;
    const interval = setInterval(() => {
        if (i >= solution.length) {
            clearInterval(interval);
            const isCycle = state.adjList[solution[solution.length - 1]].has(solution[0]);
            flashInstruction(isCycle ? '🔄 Hamiltonian Cycle found!' : '🛤️ Hamiltonian Path found!', false);
            return;
        }
        state.path.push(solution[i]);
        state.visited.add(solution[i]);
        state.currentNode = solution[i];
        updatePathDisplay(); updateProgressBar(); drawGraph();
        i++;
    }, 400);
}

// ── Result Modal ──
function showResult(won) {
    const modal = document.getElementById('resultModal');
    const elapsed = (Date.now() - state.startTime) / 1000;
    const isCycle = won && state.adjList[state.path[state.path.length - 1]].has(state.path[0]);

    document.getElementById('resultIcon').textContent = won ? (isCycle ? '🏆' : '🎉') : '💀';
    document.getElementById('resultTitle').textContent = won
        ? (isCycle ? 'Hamiltonian Cycle!' : 'Hamiltonian Path!')
        : 'Game Over';
    document.getElementById('resultMessage').textContent = won
        ? (isCycle ? 'All nodes visited and the cycle is complete!' : 'You visited every node exactly once!')
        : `You visited ${state.visited.size}/${state.nodes.length} nodes before getting stuck.`;

    // Path display
    const pathHtml = state.path.map(id => {
        const c = NODE_COLORS[id % NODE_COLORS.length];
        return `<span class="path-node" style="background:${c}22;color:${c};border:1.5px solid ${c}">${state.nodes[id].label}</span>`;
    }).join('<span class="path-arrow">→</span>');
    document.getElementById('resultPath').innerHTML = pathHtml + (isCycle
        ? `<span class="path-arrow">→</span><span class="path-node" style="background:#a78bfa22;color:#a78bfa;border:1.5px solid #a78bfa">${state.nodes[state.path[0]].label}</span>` : '');

    // Score
    if (won) {
        const diffBonus = { easy: 100, medium: 300, hard: 600 }[state.difficulty] + (isCycle ? 200 : 0);
        const timeBonus = elapsed < 30 ? 500 : elapsed < 60 ? 300 : elapsed < 120 ? 100 : 0;
        const total = state.moves * 100 + diffBonus + timeBonus - state.hints * 50;
        document.getElementById('scoreBoard').innerHTML = `
            <div class="score-item"><div class="score-item-label">Moves</div><div class="score-item-value">${state.moves}</div></div>
            <div class="score-item"><div class="score-item-label">Time</div><div class="score-item-value">${elapsed.toFixed(1)}s</div></div>
            <div class="score-item"><div class="score-item-label">Hints Used</div><div class="score-item-value">${state.hints}</div></div>
            <div class="score-item"><div class="score-item-label">Difficulty</div><div class="score-item-value">+${diffBonus}</div></div>
            <div class="score-item total"><div class="score-item-label">Final Score</div><div class="score-item-value">${Math.max(0, total)}</div></div>`;
    } else {
        document.getElementById('scoreBoard').innerHTML = '';
    }

    modal.classList.add('active');
}

function closeModal() { document.getElementById('resultModal').classList.remove('active'); }

function resetGame() { startGame(state.difficulty); }

function quitGame() {
    if (state.timerInterval) clearInterval(state.timerInterval);
    showScreen('menuScreen');
}

// ── Particle Background ──
(function initParticles() {
    const canvas = document.getElementById('particleCanvas');
    const ctx = canvas.getContext('2d');
    let particles = [];

    function resize() { canvas.width = window.innerWidth; canvas.height = window.innerHeight; }
    resize(); window.addEventListener('resize', resize);

    for (let i = 0; i < 50; i++) {
        particles.push({
            x: Math.random() * canvas.width, y: Math.random() * canvas.height,
            vx: (Math.random() - 0.5) * 0.3, vy: (Math.random() - 0.5) * 0.3,
            r: Math.random() * 2 + 0.5,
            color: NODE_COLORS[Math.floor(Math.random() * NODE_COLORS.length)]
        });
    }

    function animate() {
        ctx.clearRect(0, 0, canvas.width, canvas.height);
        particles.forEach(p => {
            p.x += p.vx; p.y += p.vy;
            if (p.x < 0 || p.x > canvas.width) p.vx *= -1;
            if (p.y < 0 || p.y > canvas.height) p.vy *= -1;
            ctx.beginPath(); ctx.arc(p.x, p.y, p.r, 0, Math.PI * 2);
            ctx.fillStyle = p.color + '30'; ctx.fill();
        });
        // Draw faint connections
        for (let i = 0; i < particles.length; i++) {
            for (let j = i + 1; j < particles.length; j++) {
                const d = Math.hypot(particles[i].x - particles[j].x, particles[i].y - particles[j].y);
                if (d < 120) {
                    ctx.beginPath();
                    ctx.moveTo(particles[i].x, particles[i].y);
                    ctx.lineTo(particles[j].x, particles[j].y);
                    ctx.strokeStyle = `rgba(167,139,250,${0.06 * (1 - d / 120)})`;
                    ctx.lineWidth = 0.5; ctx.stroke();
                }
            }
        }
        requestAnimationFrame(animate);
    }
    animate();
})();

// Handle window resize for game canvas
window.addEventListener('resize', () => {
    if (document.getElementById('gameScreen').classList.contains('active') && state.nodes.length) {
        const canvas = document.getElementById('graphCanvas');
        resizeCanvas(canvas);
        const cx = canvas.width / 2, cy = canvas.height / 2;
        const radius = Math.min(cx, cy) * 0.65;
        state.nodes.forEach((n, i) => {
            const angle = (2 * Math.PI * i / state.nodes.length) - Math.PI / 2;
            n.x = cx + radius * Math.cos(angle);
            n.y = cy + radius * Math.sin(angle);
        });
        drawGraph();
    }
});
