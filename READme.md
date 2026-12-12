# Chladni Patterns

Type a frequency and see the nodal lines (where sand would collect) of the nearest vibration mode.

**Live demo:** https://chladni-patterns-web.vercel.app/

![Pattern at 11 Hz](docs/screenshot-11hz.png)

## What it does

- Takes a frequency from 3 to 100 Hz.
- Snaps it to the nearest vibration mode `(n, m)` of an idealized square membrane.
- Draws the zero lines of that mode's pattern: `cos(mπx)·cos(nπy) − cos(nπx)·cos(mπy) = 0`.

Two versions of the same logic:

- `chladni.cpp`: terminal version in C++. Build with `g++ chladni.cpp -o chladni`, then run `./chladni`.
- `web/`: the browser version (plain HTML, CSS and JS). Open `web/index.html`. For the same frequencies it picks the same modes and draws the same lines as the C++ version.

## How it works

1. A mode table holds every pair `(n, m)` with `0 <= n < m <= 25`, and its frequency `K · sqrt(n² + m²)`. That is 325 modes.
2. The input is parsed and range-checked, then the closest mode in frequency is chosen. On an exact tie, the first entry in the table wins.
3. The pattern is computed on a grid. A cell is marked as a line when its sign differs from the cell to its right or below it. This finds the zero lines at any mode, with no threshold to tune.

## Limits (please read)

- This is an **idealized model**, not a simulation of a real plate.
- `K = 3` is a scaling constant I chose so the lowest mode sits at 3 Hz and the highest drawable mode near 100 Hz. The frequency of a pattern depends on `K`, so the frequencies shown are labels in this model, not physical measurements.
- Real plates depend on material, size, thickness and how they are held. Predicting real frequencies would need a real plate and a numerical solver.

## What I learned

I started with a question: at what frequency would a particular intricate, symmetric design (a yantra) appear on a vibrating plate? Building this showed me that this model cannot answer it, because frequency here is set by a free constant, and the pattern family comes from a square. Along the way I learned the mode math, silent integer-to-decimal bugs in C++, input validation, and porting a program between languages and checking the port against the original.

## Status and ideas

Status: v1 finished.

Possible later work: a 3D surface view (three.js), a wider frequency range with a larger drawing grid, real-plate modes with a numerical solver, a faster nearest-mode search.