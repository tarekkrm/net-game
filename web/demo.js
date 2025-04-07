// demo.js

Module.onRuntimeInitialized = () => { start(); }

const EMPTY = 0;      // empty shape
const ENDPOINT = 1;   // endpoint shape
const SEGMENT = 2;    // segment shape
const CORNER = 3;     // corner shape
const TEE = 4;        // tee shape
const CROSS = 5;      // cross shape
const NB_SHAPES = 6;  // nb of shapes

const NORTH = 0;      // north
const EAST = 1;       // east
const SOUTH = 2;      // south
const WEST = 3;       // west 
const NB_DIRS = 4;    // nb of directions


let _square2str = [
    [" ", " ", " ", " "],  // empty
    ["^", ">", "v", "<"],  // endpoint
    ["|", "-", "|", "-"],  // segment
    ["└", "┌", "┐", "┘"],  // corner
    ["┴", "├", "┬", "┤"],  // tee
    ["+", "+", "+", "+"],  // cross
];

/* ******************** global variables ******************** */

let currentGame = null;
let copyGame = null;
var gamecanvas = document.getElementById("gamecanvas");

/* ******************** auxiliary functions ******************** */

function square2str(s, o) {
    return _square2str[s][o];
}

function getCell(event) {
    var rect = gamecanvas.getBoundingClientRect();
    var x = event.clientX - rect.left;
    var y = event.clientY - rect.top;

    var cols = Module._nb_cols(currentGame);
    var rows = Module._nb_rows(currentGame);
    var cellSize = gamecanvas.width/ cols;

    var col = Math.floor(x / cellSize);
    var row = Math.floor(y/ cellSize);
    return { row, col };
}

/* ******************** game drawing ******************** */

function drawGame(g) {
    var ctx = gamecanvas.getContext("2d");

    var rows = Module._nb_rows(g);
    var cols = Module._nb_cols(g);

    var cellSize = gamecanvas.width / cols;

    ctx.clearRect(0, 0, gamecanvas.width, gamecanvas.height);
    ctx.font = "20px Arial";
    ctx.textAlign = "center";
    ctx.textBaseline = "middle";

    for (let i = 0; i < rows; i++) {
        for (let j = 0; j < cols; j++) {
            var s = Module._get_piece_shape(g, i, j);
            var o = Module._get_piece_orientation(g, i, j);
            var symbol = square2str(s, o);

            // cell border
            ctx.strokeStyle = "black";
            ctx.strokeRect(j * cellSize, i * cellSize, cellSize, cellSize);

            // shape symbol
            ctx.fillStyle = "black";
            ctx.fillText(symbol, j * cellSize + cellSize / 2, i * cellSize + cellSize / 2);
        }
    }
    
    if (Module._won(g)) {
        ctx.save();
        ctx.fillStyle = "green";
        ctx.font = "bold 38px Arial";
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";
        ctx.fillText("Congratulations!", gamecanvas.width / 2, gamecanvas.height / 2);
        ctx.restore();
    }
}

function resizeCanvas(rows, cols) {
    const cellSize = 40; // Taille en pixels par cellule
    gamecanvas.width = cols * cellSize;
    gamecanvas.height = rows * cellSize;
}


/* ******************** register events ******************** */

gamecanvas.addEventListener("click", canvasLeftClick);
gamecanvas.addEventListener("contextmenu", canvasRightClick);

/********************** buttons *************************** */

function onRestart() {
    if (!currentGame) return;
    console.log("RESTART");
    Module._delete(currentGame);
    currentGame = Module._copy(copyGame);
    drawGame(currentGame);
}

function onUndo() {
    if (!currentGame) return;
    console.log("UNDO");
    Module._undo(currentGame);
    drawGame(currentGame);
}

function onRedo() {
    if (!currentGame) return;
    console.log("REDO");
    Module._redo(currentGame);
    drawGame(currentGame);
}

function onSolve() {
    if (!currentGame) return;
    console.log("SOLVE");
    Module._solve(currentGame);
    drawGame(currentGame);
}

function onRandom() {
    if (currentGame) Module._delete(currentGame);

    const rows = parseInt(document.getElementById("input-rows").value, 10);
    const cols = parseInt(document.getElementById("input-cols").value, 10);
    const wrap = document.getElementById("input-wrap").value === "true";
    const nb_empty = parseInt(document.getElementById("input-empty").value, 10);
    const nb_extra = parseInt(document.getElementById("input-extra").value, 10);

    console.log(`Random: ${rows}x${cols} wrap=${wrap}, empty=${nb_empty}, extra=${nb_extra}`);
    
    resizeCanvas(rows,cols);

    currentGame = Module._new_random(rows, cols, wrap ? 1 : 0, nb_empty, nb_extra);
    Module._shuffle(currentGame);
    copyGame = Module._copy(currentGame);
    drawGame(currentGame);
}


/* ******************** event callbacks ******************** */

function canvasLeftClick(event) {
    event.preventDefault(); // prevent default context menu to appear
    if (!currentGame) return;

    var { row, col } = getCell(event);
    console.log(`Left click on (${row}, ${col}) -> rotate clockwise`);
    Module._play_move(currentGame, row, col, +1);
    drawGame(currentGame);
}

function canvasRightClick(event) {
    event.preventDefault(); // prevent default context menu to appear
    if (!currentGame) return;

    var { row, col } = getCell(event);
    console.log(`Right click on (${row}, ${col}) -> rotate counterclockwise`);
    Module._play_move(currentGame, row, col, -1);
    drawGame(currentGame);
}

/* ******************** launch game ******************** */

function start() {
    console.log("call start routine");
    currentGame = Module._new_default();

    const rows = Module._nb_rows(currentGame);
    const cols = Module._nb_cols(currentGame);
    resizeCanvas(rows, cols); 
    copyGame = Module._copy(currentGame); 
    drawGame(currentGame);
}
