<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">

<title>Escape the Maze</title>

<style>
* {
    box-sizing: border-box;
}

body {
    margin: 0;
    font-family: Arial, sans-serif;
    background: #101827;
    color: white;
    text-align: center;
}

header {
    padding: 20px;
}

h1 {
    color: #38e8c6;
    margin-bottom: 8px;
}

.stats {
    display: flex;
    justify-content: center;
    gap: 25px;
    margin: 15px;
    flex-wrap: wrap;
}

.stats span {
    background: #202d42;
    padding: 10px 15px;
    border-radius: 10px;
}

#maze {
    display: grid;
    grid-template-columns: repeat(15, 28px);
    grid-template-rows: repeat(11, 28px);
    gap: 2px;
    justify-content: center;
    margin: 20px auto;
}

.cell {
    width: 28px;
    height: 28px;
    background: #26364d;
    border-radius: 4px;
}

.wall {
    background: #52647f;
}

.player {
    background: #38e8c6;
    border-radius: 50%;
    box-shadow: 0 0 10px #38e8c6;
}

.key {
    background: #26364d;
    color: #ffd43b;
    font-size: 22px;
}

.exit {
    background: #26364d;
    color: #ff6b6b;
    font-size: 22px;
}

button {
    background: #38e8c6;
    color: #101827;
    border: none;
    padding: 12px 25px;
    border-radius: 10px;
    font-size: 16px;
    font-weight: bold;
    cursor: pointer;
    margin: 8px;
}

#message {
    color: #ffd43b;
    font-size: 18px;
    min-height: 25px;
}

.controls {
    margin: 20px auto;
}

.controls button {
    width: 55px;
    height: 45px;
    padding: 5px;
    font-size: 20px;
}

@media (max-width: 500px) {
    #maze {
        grid-template-columns: repeat(15, 20px);
        grid-template-rows: repeat(11, 20px);
        gap: 1px;
    }

    .cell {
        width: 20px;
        height: 20px;
    }
}
</style>
</head>

<body>

<header>
    <h1>🧩 Escape the Maze</h1>
    <p>Find the key and escape before time runs out!</p>
</header>

<div class="stats">
    <span>⏱ Time: <b id="timer">60</b></span>
    <span>⭐ Score: <b id="score">0</b></span>
    <span>🔑 Key: <b id="keyStatus">No</b></span>
</div>

<div id="maze"></div>

<p id="message">Use arrow keys or WASD to move.</p>

<button onclick="restartGame()">Restart Game</button>

<div class="controls">
    <div>
        <button onclick="move(0,-1)">⬆</button>
    </div>
    <div>
        <button onclick="move(-1,0)">⬅</button>
        <button onclick="move(0,1)">⬇</button>
        <button onclick="move(1,0)">➡</button>
    </div>
</div>

<script>

// 0 = Path
// 1 = Wall
// 2 = Key
// 3 = Exit

const originalMaze = [
[0,1,1,1,1,1,1,1,1,1,1,1,1,1,1],
[0,0,0,0,1,0,0,0,0,0,1,0,0,0,1],
[1,1,1,0,1,0,1,1,1,0,1,0,1,0,1],
[1,0,0,0,0,0,1,0,0,0,0,0,1,0,1],
[1,0,1,1,1,1,1,0,1,1,1,1,1,0,1],
[1,0,0,0,0,0,0,0,1,0,0,0,0,0,1],
[1,1,1,1,1,0,1,1,1,0,1,1,1,0,1],
[1,0,0,0,1,0,0,0,0,0,1,0,0,0,1],
[1,0,1,0,1,1,1,1,1,1,1,0,1,1,1],
[1,0,1,0,0,0,0,0,0,0,0,0,1,0,3],
[1,1,1,1,1,1,1,1,1,1,1,1,1,1,1]
];

let maze;
let playerX = 0;
let playerY = 0;
let hasKey = false;
let score = 0;
let timeLeft = 60;
let gameOver = false;
let timerInterval;

const mazeElement = document.getElementById("maze");

function createMaze() {
    mazeElement.innerHTML = "";

    for (let y = 0; y < maze.length; y++) {
        for (let x = 0; x < maze[y].length; x++) {

            const cell = document.createElement("div");
            cell.className = "cell";

            if (maze[y][x] === 1) {
                cell.classList.add("wall");
            }

            if (maze[y][x] === 2) {
                cell.classList.add("key");
                cell.textContent = "🔑";
            }

            if (maze[y][x] === 3) {
                cell.classList.add("exit");
                cell.textContent = "🚪";
            }

            if (x === playerX && y === playerY) {
                cell.classList.add("player");
                cell.textContent = "🟢";
            }

            mazeElement.appendChild(cell);
        }
    }
}

function move(dx, dy) {
    if (gameOver) return;

    const newX = playerX + dx;
    const newY = playerY + dy;

    // Prevent moving outside the maze
    if (
        newX < 0 ||
        newY < 0 ||
        newY >= maze.length ||
        newX >= maze[0].length
    ) {
        return;
    }

    // Prevent walking through walls
    if (maze[newY][newX] === 1) {
        return;
    }

    // Collect key
    if (maze[newY][newX] === 2) {
        hasKey = true;
        maze[newY][newX] = 0;
        score += 50;

        document.getElementById("keyStatus").textContent = "Yes";
        document.getElementById("message").textContent =
            "Great! Now find the exit!";
    }

    // Reach exit
    if (maze[newY][newX] === 3) {

        if (hasKey) {
            score += timeLeft * 10;
            winGame();
            return;
        } else {
            document.getElementById("message").textContent =
                "Collect the key first!";
            return;
        }
    }

    playerX = newX;
    playerY = newY;

    score += 1;

    updateScore();
    createMaze();
}

function updateScore() {
    document.getElementById("score").textContent = score;
}

function winGame() {
    gameOver = true;

    clearInterval(timerInterval);

    document.getElementById("message").textContent =
        "🎉 You escaped! Final score: " + score;

    createMaze();
}

function startTimer() {
    clearInterval(timerInterval);

    timerInterval = setInterval(function() {

        if (gameOver) return;

        timeLeft--;

        document.getElementById("timer").textContent = timeLeft;

        if (timeLeft <= 0) {
            gameOver = true;
            clearInterval(timerInterval);

            document.getElementById("message").textContent =
                "⏰ Time's up! Try again.";
        }

    }, 1000);
}

function restartGame() {
    maze = originalMaze.map(row => [...row]);

    // Place the key in the maze
    maze[3][5] = 2;

    playerX = 0;
    playerY = 0;
    hasKey = false;
    score = 0;
    timeLeft = 60;
    gameOver = false;

    document.getElementById("timer").textContent = timeLeft;
    document.getElementById("keyStatus").textContent = "No";
    document.getElementById("message").textContent =
        "Use arrow keys or WASD to move.";

    updateScore();
    createMaze();
    startTimer();
}

// Keyboard controls
document.addEventListener("keydown", function(event) {

    const key = event.key.toLowerCase();

    if (key === "arrowup" || key === "w") {
        event.preventDefault();
        move(0, -1);
    }

    if (key === "arrowdown" || key === "s") {
        event.preventDefault();
        move(0, 1);
    }

    if (key === "arrowleft" || key === "a") {
        event.preventDefault();
        move(-1, 0);
    }

    if (key === "arrowright" || key === "d") {
        event.preventDefault();
        move(1, 0);
    }
});

// Start the game
restartGame();

</script>

</body>
</html>