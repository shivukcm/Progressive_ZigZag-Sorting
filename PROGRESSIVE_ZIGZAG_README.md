# Progressive Gap ZigZag Sort (PGZS)

A hybrid sorting algorithm that combines **Comb Sort–style gap reduction** with a **bidirectional Cocktail Shaker** refinement pass, achieving near-sorted order quickly through diminishing gaps before polishing with a full zigzag sweep.

## How It Works

The algorithm operates in two distinct phases:

### Phase 1 — Gap Reduction

Starts with a gap equal to the array size and halves it each iteration, comparing and swapping elements that are `gap` positions apart. This rapidly eliminates large-scale disorder (inspired by Comb Sort / Shell Sort).

```
gap = n
while gap > 1:
    gap = gap / 2
    for each pair (i, i+gap):
        if a[i] > a[i+gap] → swap
```

### Phase 2 — ZigZag Refinement

Once the gap shrinks to 1, a full bidirectional pass (forward + backward) runs repeatedly until no swaps occur, handling any remaining local inversions.

```
do:
    Forward  → bubble large values right
    Backward ← bubble small values left
while (swaps occurred)
```

### Visualized Flow

```
[23123, 43, 4, 24, 345, ...]
         │
    ┌────┴────┐
    │  Gap /2  │  ← coarse ordering (gap = n, n/2, n/4, ...)
    └────┬────┘
         │
    ┌────┴────┐
    │ ZigZag  │  ← fine-grained refinement (bidirectional bubble)
    └────┬────┘
         │
[1, 1, 2, 4, 5, 23, 23, ...]   ✓ sorted
```

## Build & Run

```bash
g++ Progressive_ZigZag.cpp -o Progressive_ZigZag
./Progressive_ZigZag
```

### Example Output

```
1 1 2 4 5 23 23 24 34 41 43 44 52 54 63 75 235 254 345 345 345 353 436 563 566 3463 5465 6356 23123
```

## Complexity

| Metric | Value |
|--------|-------|
| **Time (worst case)** | O(n²) — dominated by the zigzag refinement |
| **Time (average)** | ~O(n log n) — gap phase eliminates most disorder |
| **Space** | O(1) — in-place (uses `std::vector` but no extra allocation) |
| **Stable** | No |

## Comparison with Other Sorts in This Repo

| Algorithm | Approach | Best-Case Time |
|-----------|----------|----------------|
| Agal Bagal Sort | Peak/Valley/Mixed triplet correction | O(n²) |
| ZigZag Sort | Recursive bidirectional bubble | O(n²) |
| **PGZS** | **Gap reduction + bidirectional refinement** | **~O(n log n)** |

## File Structure

```
sorting/
├── Progressive_ZigZag.cpp   # PGZS implementation + driver
└── PROGRESSIVE_ZIGZAG_README.md
```

## License

Free to use for educational purposes.
