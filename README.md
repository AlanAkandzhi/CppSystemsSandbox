# CppSystemsSandbox

A small C++ systems sandbox project built to compare different projectile simulation and collision detection approaches.

## Overview

This project was created to explore practical C++ systems programming concepts often relevant to game and engine development, including:

- object pooling
- basic projectile/entity simulation
- naive collision detection
- spatial grid partitioning
- benchmark-based performance comparison

The sandbox compares multiple approaches and highlights the trade-offs between simpler implementations and more structured optimization strategies.

---

## Features

- **Naive collision detection** using pairwise checks
- **Object pooling** for projectile reuse
- **Spatial grid partitioning** for localized collision queries
- **Benchmark timing output** for different simulation modes
- **Modular C++ structure** with separate simulation and core entity components

---

## Benchmark Modes

The project currently compares three modes:

1. **Without Pooling + Naive**
   - Allocates projectiles normally
   - Uses naive collision checks

2. **With Pooling + Naive**
   - Reuses projectile objects through an object pool
   - Uses naive collision checks

3. **With Pooling + Grid**
   - Reuses projectile objects through an object pool
   - Uses spatial grid partitioning for collision checks

---

## Example Output

```text
=== CppSystemsSandbox ===
Projectile count: 1000
Frames: 20

[WITHOUT POOLING + NAIVE] Time: 84840 us | Collisions: 3108
[WITH POOLING + NAIVE]    Time: 166209 us | Collisions: 3108 | Pool size: 1000
[WITH POOLING + GRID]     Time: 104650 us | Collisions: 3108 | Pool size: 1000 | Cell size: 10

Done.