# Sorting Algorithms for Integer Arrays
We implement 21 sorting algorithms for integer arrays in C. Each file is a complete program that sorts a small example array.

## How to run one
```
gcc bubble-sort.c -o bubble-sort
./bubble-sort
```
On Windows, run it with `.\bubble-sort.exe`.

```
Before: 42 -7 13 0 99 13 -25 8 61 5 
After:  -25 -7 0 5 8 13 13 42 61 99 
```
To sort other numbers, change `array` in `main`.

## The algorithms
The speed column shows how the usual amount of work grows with the number of values, `n`. For large arrays, `n log n` is much faster than `n²`.

| File | Idea | Usual speed |
| --- | --- | --- |
| `bubble-sort.c` | Swap neighbours that are in the wrong order | n² |
| `cocktail-shaker-sort.c` | Bubble sort in both directions | n² |
| `odd-even-sort.c` | Bubble sort on odd pairs, then even pairs | n² |
| `gnome-sort.c` | Step back after each swap | n² |
| `comb-sort.c` | Bubble sort with a shrinking gap | about n log n |
| `selection-sort.c` | Pick the smallest remaining value | n² |
| `cycle-sort.c` | Count smaller values to find each position | n² |
| `pancake-sort.c` | Only flip the front of the array | n² |
| `insertion-sort.c` | Slide each value into its place | n² |
| `binary-insertion-sort.c` | Insertion sort with binary search | n² |
| `shell-sort.c` | Insertion sort with a shrinking gap | between n log n and n² |
| `merge-sort.c` | Sort each half, then merge them | n log n |
| `quick-sort.c` | Split around a pivot value | n log n |
| `heap-sort.c` | Keep taking the biggest value from a heap | n log n |
| `tree-sort.c` | Put the values in a binary search tree | n log n |
| `tim-sort.c` | Insertion sort on blocks, then merge (simplified) | n log n |
| `intro-sort.c` | Quick sort with heap sort as a backup | n log n |
| `counting-sort.c` | Count how often each value appears | n + range of values |
| `bucket-sort.c` | Spread the values over buckets | n if evenly spread |
| `radix-sort.c` | Sort one byte at a time | n |
| `stooge-sort.c` | Sort overlapping thirds, just for fun | about n^2.7 |

`counting-sort.c` stops with a message if the smallest and biggest values are more than about 10 million apart.
