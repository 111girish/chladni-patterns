// Settings: same as the C++ version, change them in one place only.
const K = 3;              // Hz per unit of sqrt(n^2 + m^2)
const MAX_MODE = 25;
const MIN_FREQ = K;       // lowest mode (n=0, m=1) sits at exactly K Hz
const MAX_FREQ = 100;

function createModeTable(maxMode, k) {
  const table = [];
  for (let m = 1; m <= maxMode; m++) {
    for (let n = 0; n < m; n++) {
      table.push({ frequency: k * Math.sqrt(n * n + m * m), n, m });
    }
  }
  return table;
}

function parseFrequency(text) {
  const trimmed = text.trim();
  const value = trimmed === "" ? NaN : Number(trimmed);
  if (Number.isNaN(value)) throw new Error("Please enter a number, for example 11 or 42.5");
  return value;
}

function validateFrequency(freq) {
  if (freq < MIN_FREQ) throw new Error(`Frequency is too low. The minimum is ${MIN_FREQ} Hz.`);
  if (freq > MAX_FREQ) throw new Error(`Frequency is too high. The maximum is ${MAX_FREQ} Hz.`);
}

// Nearest mode by frequency. On an exact tie, the first entry in the table wins.
function findNearestMode(table, freq) {
  let best = null;
  let bestDistance = Infinity;
  for (const entry of table) {
    const distance = Math.abs(freq - entry.frequency);
    if (distance < bestDistance) {
      bestDistance = distance;
      best = entry;
    }
  }
  return best;
}

function chladniValue(x, y, n, m) {
  return Math.cos(m * Math.PI * x) * Math.cos(n * Math.PI * y) -
         Math.cos(n * Math.PI * x) * Math.cos(m * Math.PI * y);
}

// Flat grid of +1 / -1, indexed row * width + col.
function getSigns(width, height, n, m) {
  const signs = new Int8Array(width * height);
  for (let i = 0; i < height; i++) {
    for (let j = 0; j < width; j++) {
      const value = chladniValue(j / (width - 1), i / (height - 1), n, m);
      signs[i * width + j] = value >= 0 ? 1 : -1;
    }
  }
  return signs;
}

// A cell is on a line if its sign differs from the cell to its right or below it.
function isLine(signs, width, height, i, j) {
  const here = signs[i * width + j];
  return (i + 1 < height && signs[(i + 1) * width + j] !== here) ||
         (j + 1 < width && signs[i * width + j + 1] !== here);
}

function drawPattern(canvas, n, m) {
  const size = canvas.width;
  const signs = getSigns(size, size, n, m);
  const ctx = canvas.getContext("2d");
  const image = ctx.createImageData(size, size);
  for (let i = 0; i < size; i++) {
    for (let j = 0; j < size; j++) {
      const shade = isLine(signs, size, size, i, j) ? 26 : 255;
      const p = (i * size + j) * 4;
      image.data[p] = shade;
      image.data[p + 1] = shade;
      image.data[p + 2] = shade;
      image.data[p + 3] = 255;
    }
  }
  ctx.putImageData(image, 0, 0);
}

function setup() {
  const form = document.getElementById("form");
  const input = document.getElementById("freq");
  const message = document.getElementById("message");
  const canvas = document.getElementById("plot");
  const table = createModeTable(MAX_MODE, K);

  function run() {
    try {
      const freq = parseFrequency(input.value);
      validateFrequency(freq);
      const mode = findNearestMode(table, freq);
      drawPattern(canvas, mode.n, mode.m);
      message.className = "";
      message.textContent = `Nearest mode: n=${mode.n}, m=${mode.m} at ${mode.frequency.toFixed(2)} Hz`;
    } catch (e) {
      message.className = "error";
      message.textContent = e.message;
    }
  }

  form.addEventListener("submit", (e) => { e.preventDefault(); run(); });
  run();
}

if (typeof document !== "undefined") setup();
