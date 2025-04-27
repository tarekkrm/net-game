const EMPTY = 0, ENDPOINT = 1, SEGMENT = 2, CORNER = 3, TEE = 4, CROSS = 5;
const NORTH = 0, EAST = 1, SOUTH = 2, WEST = 3;

let _square2str = [
    [" ", " ", " ", " "],
    ["^", ">", "v", "<"],
    ["|", "-", "|", "-"],
    ["└", "┌", "┐", "┘"],
    ["┴", "├", "┬", "┤"],
    ["+", "+", "+", "+"],
];

let currentGame = null;
let copyGame = null;
let solveFailed = false;
var gamecanvas = document.getElementById("gamecanvas");

function square2str(s, o) {
    return _square2str[s][o];
}

function getCell(event) {
    let rect = gamecanvas.getBoundingClientRect();
    let x = event.clientX - rect.left;
    let y = event.clientY - rect.top;
    let cols = Module._nb_cols(currentGame);
    let cellSize = gamecanvas.width / cols;
    return { row: Math.floor(y / cellSize), col: Math.floor(x / cellSize) };
}

function drawGame(g) {
    let ctx = gamecanvas.getContext("2d");
    let rows = Module._nb_rows(g);
    let cols = Module._nb_cols(g);
    let cellSize = gamecanvas.width / cols;

    ctx.clearRect(0, 0, gamecanvas.width, gamecanvas.height);
    ctx.font = "20px Arial";
    ctx.textAlign = "center";
    ctx.textBaseline = "middle";

    for (let i = 0; i < rows; i++) {
        for (let j = 0; j < cols; j++) {
            ctx.fillStyle = (i + j) % 2 === 0 ? "#f0f0f0" : "#ffffff";
            ctx.fillRect(j * cellSize, i * cellSize, cellSize, cellSize);

            let s = Module._get_piece_shape(g, i, j);
            let o = Module._get_piece_orientation(g, i, j);
            let symbol = square2str(s, o);

            ctx.strokeStyle = "black";
            ctx.strokeRect(j * cellSize, i * cellSize, cellSize, cellSize);

            ctx.fillStyle = "#333333";
            ctx.fillText(symbol, j * cellSize + cellSize / 2, i * cellSize + cellSize / 2);
        }
    }

    ctx.save();
    if (Module._won(g)) {
        let minSide = Math.min(gamecanvas.width, gamecanvas.height);
        ctx.font = `bold ${Math.floor(minSide / 10)}px Arial`;
        ctx.fillStyle = "green";
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";

        let now = Date.now();
        let scale = 1 + 0.05 * Math.sin(now / 200);
        ctx.translate(gamecanvas.width / 2, gamecanvas.height / 2);
        ctx.scale(scale, scale);
        ctx.fillText("Congratulations!", 0, 0);
    } else if (solveFailed) {
        let minSide = Math.min(gamecanvas.width, gamecanvas.height);
        ctx.font = `bold ${Math.floor(minSide / 12)}px Arial`; 
        ctx.fillStyle = "red";
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";

        let now = Date.now();
        let scale = 1 + 0.05 * Math.sin(now / 200);
        ctx.translate(gamecanvas.width / 2, gamecanvas.height / 2);
        ctx.scale(scale, scale);
        ctx.fillText(" Aucun chemin trouvé", 0, 0);
    }
    ctx.restore();
}


function resizeCanvas(rows, cols) {
    const cellSize = 40;
    gamecanvas.width = cols * cellSize;
    gamecanvas.height = rows * cellSize;
}

function onRestart() {
    if (!currentGame) return;
    Module._delete(currentGame);
    currentGame = Module._copy(copyGame);
    solveFailed = false;
    drawGame(currentGame);
}

function onUndo() {
    if (!currentGame) return;
    Module._undo(currentGame);
    solveFailed = false;
    drawGame(currentGame);
}

function onRedo() {
    if (!currentGame) return;
    Module._redo(currentGame);
    solveFailed = false;
    drawGame(currentGame);
}

function onSolve() {
    if (!currentGame) return;
    console.log("SOLVE");
    const success = Module._solve(currentGame);
    if (success) {
        console.log("Solution found !");
        solveFailed = false;
    } else {
        console.log("No solution found.");
        solveFailed = true;
    }
    drawGame(currentGame);
}

function onRandom() {
    if (currentGame) Module._delete(currentGame);

    const rows = +document.getElementById("input-rows").value;
    const cols = +document.getElementById("input-cols").value;
    const wrap = document.getElementById("input-wrap").value === "true";
    const nb_empty = +document.getElementById("input-empty").value;
    const nb_extra = +document.getElementById("input-extra").value;

    resizeCanvas(rows, cols);
    currentGame = Module._new_random(rows, cols, wrap ? 1 : 0, nb_empty, nb_extra);
    Module._shuffle(currentGame);
    copyGame = Module._copy(currentGame);
    solveFailed = false;
    drawGame(currentGame);
}

function canvasLeftClick(event) {
    if (!currentGame) return;
    event.preventDefault();
    let { row, col } = getCell(event);
    Module._play_move(currentGame, row, col, +1);
    solveFailed = false;
    drawGame(currentGame);
}

function canvasRightClick(event) {
    if (!currentGame) return;
    event.preventDefault();
    let { row, col } = getCell(event);
    Module._play_move(currentGame, row, col, -1);
    solveFailed = false;
    drawGame(currentGame);
}

gamecanvas.addEventListener("click", canvasLeftClick);
gamecanvas.addEventListener("contextmenu", canvasRightClick);

function saveGameToFile() {
    if (!currentGame) return;
    Module._set_current_game(currentGame);
    const ptr = Module._game_export_to_string_noarg();
    const str = UTF8ToString(ptr);
    const blob = new Blob([str], { type: "text/plain" });
    const a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = "save.txt";
    a.click();
    // ptr is never explicitly freed since _free is not exported, but harmless in this case
}

function loadGameFromFile(file) {
    const reader = new FileReader();
    reader.onload = function () {
        const content = reader.result;
        const buf = allocateUTF8(content);
        if (currentGame) Module._delete(currentGame);
        currentGame = Module._game_import_from_string(buf);
        Module._free(buf);
        resizeCanvas(Module._nb_rows(currentGame), Module._nb_cols(currentGame));
        solveFailed = false;
        drawGame(currentGame);
    };
    reader.readAsText(file);
}

function handleFileSelect(event) {
    const file = event.target.files[0];
    if (file) {
        loadGameFromFile(file);
    }
}

function start() {
    currentGame = Module._new_default();
    resizeCanvas(Module._nb_rows(currentGame), Module._nb_cols(currentGame));
    copyGame = Module._copy(currentGame);
    drawGame(currentGame);
}

Module.onRuntimeInitialized = () => {
    start();
};
