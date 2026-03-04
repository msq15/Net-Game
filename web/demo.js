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

function square2str(s, o) {
    return _square2str[s][o];
}

// Game state variables
let gameHandle, nbRows, nbCols;
let customRows = 5, customCols = 5;
let isWrapping = true;
const canvas = document.getElementById('gameCanvas');
const ctx = canvas.getContext('2d');
let canvasClickHandler; // Store the handler to properly remove it when needed

// Load texture images
const textures = {};
const textureFiles = {
    'background': 'res/background.png',
    'empty': 'res/empty.png',
    'endpoint': 'res/endpoint.png',
    'segment': 'res/segment.png',
    'corner': 'res/corner.png',
    'tee': 'res/tee.png',
    'cross': 'res/cross.png'
};

// Counter to track image loading
let loadedImages = 0;
const totalImages = Object.keys(textureFiles).length;

function start() {
    loadTextures();
}

// Function to load all textures
function loadTextures() {
    for (const [name, file] of Object.entries(textureFiles)) {
        textures[name] = new Image();
        textures[name].onload = () => {
            loadedImages++;
            if (loadedImages === totalImages) {
                console.log("All textures loaded");
                // Initialize the game once all textures are loaded
                initModule();
            }
        };
        textures[name].onerror = (err) => {
            console.error(`Error loading texture ${file}:`, err);
        };
        textures[name].src = file;
    }
}

// WebAssembly module initialization function
function initModule() {
    if (Module.calledRun) {
        initGame();
        setupEventListeners();
        onResize();
        draw();
    } else {
        Module.onRuntimeInitialized = () => {
            console.log("Game initialized");
            initGame();
            setupEventListeners();
            onResize();
            draw();
        };
    }
}

function updateGameInfo() {
    // refresh dimensions
    nbRows = Module._nb_rows(gameHandle);
    nbCols = Module._nb_cols(gameHandle);

    // ask the wasm if wrapping is on
    isWrapping = Module._is_wrapping(gameHandle) === 1;
    const wrapText = isWrapping ? 'ON' : 'OFF';

    // write into the info div
    document.getElementById('gameInfo').textContent =
        `Size: ${nbRows}×${nbCols} | Wrapping: ${wrapText}`;
}

function initGame() {
    gameHandle = Module._new_default();
    nbRows = Module._nb_rows(gameHandle);
    nbCols = Module._nb_cols(gameHandle);
    updateGameInfo();
}

function printGame(g) {
    var text = "";
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    for (var row = 0; row < nb_rows; row++) {
        for (var col = 0; col < nb_cols; col++) {
            var s = Module._get_piece_shape(g, row, col);
            var o = Module._get_piece_orientation(g, row, col);
            text += square2str(s, o);
        }
        text += "\n";
    }

    // put this text in <div> element with ID 'result'
    var elm = document.getElementById('result');
    elm.innerHTML = text;
}

// Clean up event listeners to prevent duplication
function cleanupEventListeners() {
    // Remove canvas click handler if it exists
    if (canvasClickHandler) {
        canvas.removeEventListener('click', canvasClickHandler);
    }

    // Remove context menu prevention
    canvas.removeEventListener('contextmenu', preventContextMenu);

    // Remove keyboard listeners
    document.removeEventListener('keydown', keyboardHandler);

    // Remove resize listener
    window.removeEventListener('resize', onResize);

    // remove result text
    const resultElement = document.getElementById('result');
    if (resultElement) {
        resultElement.textContent = '';
    }
}

function preventContextMenu(e) {
    e.preventDefault();
    return false;
}

function keyboardHandler(e) {
    switch (e.key.toLowerCase()) {
        case 'n': // New game with size selector
            showSizeSelector();
            break;
        case 'r': // Shuffle
            Module._restart(gameHandle);
            draw();
            break;
        case 'g': // Random game with same size
            generateRandomGame();
            break;
        case 's': // Solve
            Module._solve(gameHandle);
            document.getElementById('result').textContent = 'Game solved.';
            draw();
            break;
        case 'z': // Undo
            Module._undo(gameHandle);
            draw();
            break;
        case 'y': // Redo
            Module._redo(gameHandle);
            draw();
            break;
        default:
            return;
    }
}

function generateRandomGame() {
    // Don't call setupEventListeners() here - this was causing the double-click issue
    if (gameHandle) Module._delete(gameHandle);

    const nbEmpty = Math.floor(Math.random() * 3); // 0, 1, or 2
    const nbExtra = Math.floor(Math.random() * 2);  // 0 or 1
    const randomWrapping = Math.random() < 0.5;

    gameHandle = Module._new_random(nbRows, nbCols, randomWrapping, nbEmpty, nbExtra);
    updateGameInfo();
    draw();
}

function showSizeSelector() {
    cleanupEventListeners(); // Clean up existing listeners

    const controls = document.getElementById('controls');
    controls.innerHTML = `
        <div class="size-selector">
            <div class="size-input-group">
                <label for="rowsInput">Rows:</label>
                <input type="number" id="rowsInput" min="3" max="10" value="${customRows}">
            </div>
            <div class="size-input-group">
                <label for="colsInput">Columns:</label>
                <input type="number" id="colsInput" min="3" max="10" value="${customCols}">
            </div>
            <div class="size-input-group">
                <label>
                    <input type="checkbox" id="wrappingCheckbox" ${isWrapping ? 'checked' : ''}>
                    Wrapping
                </label>
            </div>
            <button id="confirmSize" class="btn-control">
                <i class="fas fa-dice"></i> Generate
            </button>
            <button id="cancelSize" class="btn-control">
                <i class="fas fa-times"></i> Cancel
            </button>
        </div>
    `;

    document.getElementById('confirmSize').addEventListener('click', applyNewSize);
    document.getElementById('cancelSize').addEventListener('click', restoreControls);
}

function applyNewSize() {
    const rowsInput = parseInt(document.getElementById('rowsInput').value);
    const colsInput = parseInt(document.getElementById('colsInput').value);
    isWrapping = document.getElementById('wrappingCheckbox').checked;

    if (rowsInput >= 3 && rowsInput <= 10 && colsInput >= 3 && colsInput <= 10) {
        customRows = rowsInput;
        customCols = colsInput;

        if (gameHandle) Module._delete(gameHandle);

        // Generate game with custom parameters
        const nbEmpty = Math.floor(Math.random() * 3); // 0, 1, or 2
        const nbExtra = Math.floor(Math.random() * 2);  // 0 or 1

        gameHandle = Module._new_random(customRows, customCols, isWrapping ? 1 : 0, nbEmpty, nbExtra);

        updateGameInfo();
        restoreControls();
        onResize();
        draw();
    } else {
        alert("Please enter values between 3 and 10");
    }
}

function restoreControls() {
    cleanupEventListeners(); // Clean up existing listeners

    const controls = document.getElementById('controls');
    controls.innerHTML = `
                <button id="btnRestart" class="btn-control">
                    <i class="fas fa-sync-alt"></i> <span class="btn-text">Shuffle</span>
                </button>
                <button id="btnUndo" class="btn-control">
                    <i class="fas fa-undo"></i> <span class="btn-text">Undo</span>
                </button>
                <button id="btnRedo" class="btn-control">
                    <i class="fas fa-redo"></i> <span class="btn-text">Redo</span>
                </button>
                <button id="btnRandom" class="btn-control">
                    <i class="fas fa-dice"></i> <span class="btn-text">Random</span>
                </button>
                <button id="btnNew" class="btn-control">
                    <i class="fas fa-plus"></i> <span class="btn-text">New</span>
                </button>
                <button id="btnSolve" class="btn-control">
                    <i class="fas fa-lightbulb"></i> <span class="btn-text">Solve</span>
                </button>
    `;

    setupEventListeners(); // Re-attach all event listeners
}

function setupEventListeners() {
    cleanupEventListeners(); // Ensure we start clean

    // Create and store the canvas click handler
    canvasClickHandler = (e) => {
        const rect = canvas.getBoundingClientRect();
        const x = e.clientX - rect.left;
        const y = e.clientY - rect.top;
        const cellW = canvas.width / nbCols;
        const cellH = canvas.height / nbRows;
        const col = Math.floor(x / cellW);
        const row = Math.floor(y / cellH);

        // check if click was right or left button
        if (e.button === 2) { // right click
            Module._play_move(gameHandle, row, col, 3); // counter-clockwise
        } else { // left click or other
            Module._play_move(gameHandle, row, col, 1); // clockwise
        }

        draw();

        // check if game is won after move
        if (won()) {
            showWinMessage();
        }
    };

    // Add the canvas click handler
    canvas.addEventListener('click', canvasClickHandler);

    // Prevent context menu on right click
    canvas.addEventListener('contextmenu', preventContextMenu);

    // Add keyboard event listener
    document.addEventListener('keydown', keyboardHandler);

    // Add window resize listener
    window.addEventListener('resize', onResize);

    // Button event listeners
    document.getElementById('btnNew')?.addEventListener('click', showSizeSelector);

    document.getElementById('btnRestart')?.addEventListener('click', () => {
        Module._restart(gameHandle);
        draw();
    });

    document.getElementById('btnUndo')?.addEventListener('click', () => {
        Module._undo(gameHandle);
        draw();
    });

    document.getElementById('btnRedo')?.addEventListener('click', () => {
        Module._redo(gameHandle);
        draw();
    });

    document.getElementById('btnSolve')?.addEventListener('click', () => {
        Module._solve(gameHandle);
        document.getElementById('result').textContent = 'Game solved.';
        draw();
    });

    document.getElementById('btnRandom')?.addEventListener('click', generateRandomGame);
}

function showWinMessage() {
    document.getElementById('result').textContent = 'You won!';
}

function onResize() {
    const margin = 20;
    const maxSize = Math.min(window.innerWidth, window.innerHeight) * 0.7 - margin;

    const cellRatio = nbCols / nbRows;

    if (cellRatio > 1) {
        canvas.width = maxSize;
        canvas.height = maxSize / cellRatio;
    } else {
        canvas.width = maxSize * cellRatio;
        canvas.height = maxSize;
    }

    draw();
}

function draw() {
    if (loadedImages < totalImages) {
        return; // Don't draw if images aren't loaded yet
    }

    // Draw the background first
    ctx.drawImage(textures['background'], 0, 0, canvas.width, canvas.height);

    const cellW = canvas.width / nbCols;
    const cellH = canvas.height / nbRows;

    // Draw pieces
    for (let r = 0; r < nbRows; r++) {
        for (let c = 0; c < nbCols; c++) {
            const shape = Module._get_piece_shape(gameHandle, r, c);
            const orient = Module._get_piece_orientation(gameHandle, r, c);
            drawCell(r, c, shape, orient, cellW, cellH);
        }
    }

    // Draw grid lines
    drawGridLines(cellW, cellH);
}

// Function to draw grid lines
function drawGridLines(cellWidth, cellHeight) {
    ctx.strokeStyle = 'rgb(67, 251, 255)'; // cyan
    ctx.lineWidth = 2;

    // draw vertical lines
    for (let c = 0; c <= nbCols; c++) {
        ctx.beginPath();
        ctx.moveTo(c * cellWidth, 0);
        ctx.lineTo(c * cellWidth, canvas.height);
        ctx.stroke();
    }

    // draw horizontal lines
    for (let r = 0; r <= nbRows; r++) {
        ctx.beginPath();
        ctx.moveTo(0, r * cellHeight);
        ctx.lineTo(canvas.width, r * cellHeight);
        ctx.stroke();
    }
}

function won() {
    return Module._won(gameHandle) === 1;
}

function drawCell(r, c, shape, orient, cellW, cellH) {
    const x = c * cellW;
    const y = r * cellH;

    // select the appropriate texture based on shape
    let textureName;
    switch (shape) {
        case EMPTY:
            textureName = 'empty';
            break;
        case ENDPOINT:
            textureName = 'endpoint';
            break;
        case SEGMENT:
            textureName = 'segment';
            break;
        case CORNER:
            textureName = 'corner';
            break;
        case TEE:
            textureName = 'tee';
            break;
        case CROSS:
            textureName = 'cross';
            break;
        default:
            return; // don't draw if shape is unknown
    }

    // draw the piece with rotation
    ctx.save();
    ctx.translate(x + cellW / 2, y + cellH / 2);
    ctx.rotate(orient * Math.PI / 2);

    // draw the centered texture
    if (textures[textureName]) {
        ctx.drawImage(textures[textureName], -cellW / 2, -cellH / 2, cellW, cellH);
    }

    ctx.restore();
}

document.getElementById('btnHowToPlay').addEventListener('click', function () {
    const description = document.getElementById('description');
    description.classList.toggle('hidden');

    // Change button text based on state
    if (description.classList.contains('hidden')) {
        this.innerHTML = '<i class="fas fa-question-circle"></i> How to Play';
    } else {
        this.innerHTML = '<i class="fas fa-times-circle"></i> Hide Instructions';
    }
});

// Theme toggle functionality
document.getElementById('toggleTheme').addEventListener('click', function () {
    document.body.classList.toggle('forced-dark-theme');
    document.body.classList.toggle('forced-light-theme');

    const icon = this.querySelector('i');
    if (icon.classList.contains('fa-moon')) {
        icon.classList.remove('fa-moon');
        icon.classList.add('fa-sun');
    } else {
        icon.classList.remove('fa-sun');
        icon.classList.add('fa-moon');
    }
});

// Check for winning condition periodically
setInterval(() => {
    if (typeof won === 'function' && gameHandle && won()) {
        showWinModal();
    }
}, 1000);
