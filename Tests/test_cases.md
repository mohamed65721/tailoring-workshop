# Test cases and results

The test executable ran against the source in `Source_Code/`. All assertions passed; the actual run output is in `results.txt`, and the integrated console output captured by the test is in `integrated_workflow.txt`.

| Type | Input | Expected | Actual | Outcome |
| --- | --- | --- | --- | --- |
| Normal | Insert B+ tree keys `((i * 37) % 100) + 1` for `i = 0..99`; search 1–100 | All 100 unique keys insert and can be found | All insert/search assertions passed | PASS |
| Edge | Insert each B+ tree key a second time; search 101; clear then search | Duplicates rejected, 101 absent, clear empties the tree | Duplicate, missing-key, and clear assertions passed | PASS |
| Normal | B+ tree range 15–85 with capacity 200 | 71 sorted IDs from 15 through 85, inclusive | Count and every returned ID assertion passed | PASS |
| Edge | B+ tree range 15–85 with output capacity 3 | Exactly 3 IDs returned | Capacity assertion passed | PASS |
| Normal | Stack pushes 1, then 2; peek and pop twice | Top/pop order is 2, then 1 | LIFO and peek assertions passed | PASS |
| Edge | Pop an empty stack | Pop is rejected; stack stays empty | Empty-stack assertion passed | PASS |
| Normal | Queue capacity 2; enqueue 1, 2; dequeue; enqueue 3; dequeue twice | FIFO output is 1, 2, 3 | FIFO assertions passed | PASS |
| Edge | Dequeue empty queue; enqueue 3 while full | Empty dequeue and over-capacity enqueue are rejected | Both boundary assertions passed | PASS |
| Normal | Customer list inserts ID 1, searches, removes, then reinserts it | Record is found, removed, and list remains reusable | Insert/search/remove/reinsert assertions passed | PASS |
| Edge | Insert duplicate customer ID 1 | Duplicate is rejected | Duplicate assertion passed | PASS |
| Normal | BST inserts order IDs 5, 3, 7, then searches 3 and 7 | Records are found after insertion | Search assertions passed | PASS |
| Edge | Insert duplicate ID 7; remove root ID 5 | Duplicate rejected; root removal retains 3 and 7 | Duplicate, removal, search, and size assertions passed | PASS |
| Normal | Insertion sort prices 100, 5, 50 | Sorted prices are 5, 50, 100 | Sorted-order assertion passed | PASS |
| Normal | Load sample orders, sew 1005 and 1002, undo, then deliver 1005 | Undo restores the latest finished order; delivered order leaves no finished-stack entry | Integrated workflow assertions passed | PASS |
| Edge | Delete customer 1 while orders exist; reuse retired order ID 1005 | Customer deletion is rejected; retired ID cannot be reused | Both integration assertions passed | PASS |
| Normal | Delete order 1005, range-search 1001–1008, then add order 1010 and search 1010 | Index reflects deletion and new order | Range counts of 6, 0, and 1 were asserted | PASS |
| Edge | Submit name `2`, `Ahmed123`, phone `4`, malformed date `2026-02-30`, past date, and numeric-only descriptions | Invalid inputs rejected until valid replacements are entered | Validation messages and final accepted records were asserted | PASS |
| Edge | Fill sewing queue to 20, then undo a finished alteration | Undo is rejected while full and succeeds after one order is sewn | Full-queue and subsequent-undo assertions passed | PASS |
| Normal | Console input `5, 4, 8, 1001, 1008, 0, 0, y` | Demo loads; B+ tree shows seven matching IDs; program exits | `console_demo.txt` records 7 matches and normal exit | PASS |
| Edge | Main-menu input `x, 0, y` | Invalid input is reported, program recovers, then exits | `console_edge.txt` records recovery and normal exit | PASS |

