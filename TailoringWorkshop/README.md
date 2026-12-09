# Tailoring Order Workshop — CS212 Project 94

## Run on Windows (Visual Studio 2022)
1. Extract the entire ZIP to one folder. Keep all `.h`, `.cpp`, `.sln` and `.vcxproj` files together.
2. Install Visual Studio's **Desktop development with C++** workload (MSVC v143 and Windows SDK).
3. Open `TailoringWorkshop.sln`, select Debug | x64, and press Ctrl+F5.
4. Main menu 5 loads demo data; menu 6 opens the native Windows graphical interface. The console and GUI share the same Workshop object. Closing the GUI returns to the console without losing data. Exit the console to end the session.
5. In GUI, click the desired action. Input dialogs display prompts one at a time; read the output pane for numbered choices and validation. Click Cancel to abandon an input operation. Buttons invoke the actual C++ functions, not a separate simulated database.

The GUI uses only Win32 (user32/gdi32) with no Qt or external framework. It is a separate optional layer. Windows GUI build/runtime has not been verified in the Linux test environment. Verify it locally in Visual Studio before submitting.

## Portable console build (Linux / macOS with g++)
```
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp GUI.cpp -o tailoring
./tailoring
```
The Windows-only GUI is excluded automatically on other systems. Use Reports > 8 for the B+ Tree range search.

## Course mapping
| Module | Role | Basis |
| --- | --- | --- |
| main.cpp | functions, loops, switch, console menu | Lab 1 |
| Stack.h | manually linked LIFO, completed alterations awaiting pickup | Labs 2, 5 |
| Queue.h | manually linked FIFO, 20 waiting garments | Labs 3, 5 |
| CustomerList.h | manually linked records and measurements | Lab 5 |
| OrderBST.h | recursive insert, search, delete, three traversals | Lab 6 |
| Sorting.h | manual insertion sort on arrays of orders | Lab 7 Part I |
| BPlusTree.h | order-4 secondary index of order IDs | course description; no B+ Tree lab implementation was supplied |
| GUI.cpp / GUI.h | Windows buttons, input dialogs, output pane | optional extension, outside supplied labs |
| InputUtils.h / Models.h | validation and formatted records | supporting C++ utilities; not all exact syntax appears in supplied labs |

The source retains normal C++ classes, constructors, destructors, references, string utilities, and validation. The core algorithms follow the lab concepts rather than copying examples verbatim. GUI adapter and B+ Tree are explicitly additional implementations. No standard library container replaces any assessed structure.

## B+ Tree
Order 4 (at most three keys and four children in a stable node). Temporary fourth key is allowed during a split. Internal keys guide search, all IDs live in linked leaves. Search descends to the appropriate leaf; insertion splits full nodes recursively. Range search descends once then follows leaf links in sorted order. The BST remains the only full order-record store. Insertion updates both indexes; deletion rebuilds the B+ index from remaining BST records for simplicity rather than implementing borrow/merge deletion. B+ Tree lookup/insert O(log n) for fixed fanout, range ID scan O(log n + k); fetching each full record from BST adds O(kh), where h is BST height. Index rebuild O(n log n) time and O(n) temporary space.

## Other complexity and limitations
Stack and queue individual operations O(1); linked-list insert O(n) because duplicate check, search/delete O(n). BST search/insert/delete O(h), worst O(n); traversals O(n). Insertion sort best O(n), worst O(n^2), extra algorithm space O(1) excluding the copied array. Delivering an order removes it from the finished stack using two stacks, O(s). Customers with any existing order records cannot be deleted, protecting historical ownership; closed orders must be removed first. Finished alterations must be undone before changing their description. The stack represents completed alterations awaiting pickup, not permanent history. All data is in memory; no persistence. Revenue collected includes delivered records removed during the current session; pending revenue reflects current active orders. IDs are never reused within a session. Demo data can only be loaded before any records have been created. GUI text uses the Windows ANSI code page; English UI and ASCII data are required by the text validators; Arabic/Unicode names are not supported by this version. This is a single-user educational application.

## Tests
```
g++ -std=c++11 -Wall -Wextra -pedantic -fsanitize=address,undefined -g Tests/core_tests.cpp -o core_tests
./core_tests
```
`Tests/results.txt` contains the actual passing test result; `Tests/console_demo.txt` contains an actual console transcript. Test source is separate from the Visual Studio app project to avoid a second main function. These tests cover core structures, invalid menu input, invalid names/phones/descriptions/dates, retired IDs, revenue, full queue, and integrated workflows, not native GUI execution. `Tests/manual_gui_checklist.md` lists remaining Windows checks.

## Submission reminder
The official course guide also requires a team report, annotated screenshots, testing table, team contributions, shared GitHub/OneDrive link and individual TXT submission. Those team-specific deliverables are not included because student names, university IDs and section were not provided. Acknowledge AI-assisted material according to university rules and make sure each team member can explain the implementation.

## Validation rules
Customer names must contain at least two English letters, with spaces, hyphens or apostrophes allowed; digits are rejected. Garment and alteration descriptions require at least one English letter and may contain measurements. Egyptian mobile numbers must be 11 digits with prefix 010, 011, 012 or 015 (or +20 format); other international numbers are checked for syntax only, not actual assignment. Numeric fields accept ordinary decimal notation and enforce the existing bounds. Dates must be valid calendar dates, no earlier than the computer's local date and no later than 2100; demo dates are relative to today's date. The same input functions are used by console and GUI.
