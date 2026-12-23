# Campus Navigator — Shortest-Route Finder for NUST Balochistan Campus

**Course:** CS-250 Data Structures and Algorithms, BSAI 3rd Semester, Fall 2026
**Group:** Dawood Ahmed Khan (CMS 560402) & M. Muzammil (CMS 512767)
**Submitted to:** Safder Ali
**Version stamp:** CAMPUS NAVIGATOR v5 — ENGLISH — 2026-12-07

A desktop app that shows the campus as a graph on a map and finds the walking
route between any two places, with total distance and walking time. All core
data structures are implemented by hand in C++ (no STL containers), exactly as
proposed in the project proposal.

## Which of the three runnable things do I use?

| Thing | Use it for |
|---|---|
| **START.bat / `gui/index.html`** (HTML GUI) | **The demo.** This is the one to run. |
| **C++ console program** (`cpp/src/main_console.cpp`) | Showing the teacher the code: data structures, BFS/Dijkstra steps and tests printed in the terminal. |
| **raylib source** (`cpp/src/gui_main.cpp`) | Only the proposal tech-stack GUI source code. Not needed for the demo. |

## How to run the GUI (easiest — for demo)

1. Double-click **START.bat** (Windows) — it opens `gui/index.html` in your browser.
   No server, no install. Or just double-click `gui/index.html` directly.
2. Pick a Start and a Destination (or click two places on the map).
3. Choose **BFS (Fewest Stops)** or **Dijkstra (Shortest Distance)** and press **FIND ROUTE**.
4. Watch the route animate segment by segment while the **DSA Lab** panel shows the
   Queue / Priority Queue, the `dist[]` table, the reconstruction Stack and the step log.
5. Try **Main Gate → Library**: BFS and Dijkstra give different routes there —
   BFS: 3 stops / 526 m; Dijkstra: 4 stops / 268 m.

The GUI also has: search box (type "Lib" → Library) + A–Z directory +
building info, nearest facility (cafeteria / washroom / mosque / ATM /
parking), route history with a Back button, and Edit Mode with short numbered
steps inside its panel (1: turn edit mode on, 2: click empty map space to add
a place, 3: click two places to join them with a walkway, 4: EXPORT the
updated `nodes.txt` / `edges.txt`).

## What changed in v3 (2026-12-07) — bug fixes

1. **Bug 1 — unknown start id in nearest facility (uninitialised `dist[]`):**
   `dijkstraAll()` and `dijkstra()` now fill `distOut` with INF before any early
   return when the start/destination id does not exist, so `nearestFacilities()`
   can never read uninitialised memory. With start id 999 it now returns
   0 hits instead of the garbage "Washroom Block 32764 m". Regression test
   TEST 6 in `cpp/src/main_console.cpp` proves it (PASS).
2. **Bug 2 — badly formatted data lines crashed the loaders:** every `std::stoi`
   call in the three loaders (`Graph::load` nodes/edges, `Directory::load`) is
   now wrapped in a safe-parse helper (`parseIntSafe` in `cpp/include/campus.h`)
   that catches `std::invalid_argument` / `std::out_of_range` and skips the bad
   line with a warning on `std::cerr` (file name + line number + the bad line).
   Tested with a copy of the data containing `3 x 40` in `edges.txt` and bad
   lines in `nodes.txt` / `buildings.txt`: no crash, warnings printed, all good
   data still loads (18 nodes, 14 buildings) and all tests complete.
   See `verification/TEST_OUTPUT.txt` (bad-data run at the end).
3. **Bug 3 — overlapping walkway on the map:** the North Junction → Library
   walkway (252 m) was drawn as one straight line passing only 2.8 px from
   Central Junction, looking like two walkways meeting there although the data
   had no such walkway. It was split at Central Junction: edge `7 15 252`
   removed, edge `15 10 181` added (181 m = pixel distance × 0.5).
   Edge `10 7 72` already existed. Result from the real C++ run: BFS
   Main Gate → Library is now **3 stops / 526 m** (273 + 181 + 72, via Central
   Junction), Dijkstra stays **4 stops / 268 m** — the BFS-vs-Dijkstra
   difference is preserved. All other tested pairs are unchanged
   (Main Gate → Hostels BFS 574 m / Dijkstra 441 m; nearest facilities and
   BST results identical). The old BFS numbers (2 stops / 525 m) have been
   updated everywhere in this zip and in the separate Simple Guide. Note: the
   separate work-division PDF (not part of this zip) still quotes the old
   2 stops / 525 m example and would need the same number update.
   Honest note: fresh GUI screenshots could not be captured on the build
   machine (headless Chromium failed there), so the stale v2 screenshots
   were removed from this zip instead of being shipped as v3 evidence;
   the GUI's own JavaScript was verified in Node instead (see
   `verification/TEST_OUTPUT.txt`). Please screenshot-check the GUI on
   the student's laptop with START.bat.

## What changed in v4 (2026-12-07) — GUI-only dashboard redesign

**C++ backend, data files, algorithms and all results are unchanged from v3**
(all three v3 bug fixes intact). Only `gui/index.html` and this README changed.

The GUI was rebuilt to look like a monitoring dashboard (dark navy theme, left
sidebar menu, top bar with live clock, central topology map, stats and
"Top 5" panels on the sides) — the reference layout the user asked for.

1. **Node types are now visible at a glance (the main fix):** before, every
   node was the same dark circle and only Start (cyan) / Destination (gold)
   differed. Now every type has its own **shape + colour + code letter on the
   map, and its TYPE written under its name**: Library = big gold square
   (LIB), Building = cyan square (B), Junction = small diamond (J),
   Gate = gold diamond (GT), Cafeteria = orange circle (C), Mosque = green
   circle (M), ATM = purple circle ($), Parking = blue square (P),
   Washroom = grey circle (W). A full map legend lists every type.
   No emoji are used — markers are shapes with text codes.
2. **Node detail card:** clicking **any** place on the map now always opens a
   detail card (right side) showing its name, its **TYPE in big letters**
   (e.g. `TYPE: LIBRARY` / `TYPE: BUILDING`), its departments/facilities
   (from `buildings.txt`, when it has one), its neighbours with distances
   (adjacency list), and **Set as Start / Set as Destination** buttons.
   The old alternating-click behaviour (first click = Start, second =
   Destination) is kept, and the detail card opens on every click.
   Clicking a building in the Directory also opens its detail card.
3. **Type filter chips above the map:** All / Buildings / Library / Junctions /
   Facilities — the chosen type stays highlighted, the rest dims.
4. **Dashboard panels:** left sidebar (Map, Route Finder, Node Detail,
   Search & Directory, Nearest Facility, DSA Lab, Edit Mode, Simple Guide —
   every item scrolls to and highlights its panel, no dead menu items);
   top bar with live clock/date and the v4 stamp; left **CAMPUS STATUS**
   panel with the big number **18** places and real counts (14 buildings,
   31 walkways, 4 junctions, 5 facility types); **NEAREST FACILITY — TOP 5**
   with horizontal bars scaled by walking distance; **ROUTE COMPARISON**
   bars (BFS metres vs Dijkstra metres for the current pair).
5. **Everything from v2/v3 is kept, just restyled:** BFS vs Dijkstra
   side-by-side (BFS 3 stops / 526 m via Central Junction, Dijkstra 4 stops /
   268 m — numbers unchanged), DSA Lab, Edit Mode numbered steps, search box
   with the "Lib" hint, route history / Back button. (The explanation box,
   Simple Guide panel and word-meanings glossary were removed later in v5 —
   see below.)
6. **Honest note:** fresh GUI screenshots could not be captured on the build
   machine (headless Chromium failed there with a fontconfig error, as in
   v3), so no screenshots are shipped as v4 evidence. Instead the GUI's own
   JavaScript was executed verbatim in Node and matched the C++ run exactly
   (BFS Main Gate → Library 3 stops / 526 m via Central Junction,
   Dijkstra 4 stops / 268 m; Hostels BFS 574 m / Dijkstra 441 m;
   nearest washroom 355 m / 399 m; 31 edges, old 7–15 edge absent,
   new 15–10 edge present), the GUI data was checked to match
   `data/*.txt` exactly (18 nodes, 31 edges, 14 buildings), the HTML parses
   cleanly, and all JS-referenced element IDs exist. Please screenshot-check
   the GUI on the student's laptop with START.bat — and click a Library node
   and a building node to see the detail card.

## What changed in v5 (2026-12-07) — English only, theory removed

**Layout, dashboard design, C++ backend, data files, algorithms and all
results are unchanged from v4.** Two things changed:

**1. English only.** Every user-facing Roman Urdu string inside the project
is now plain, simple English: the GUI (`gui/index.html`), this README, and
the guide. All numbers are exactly the same (BFS 3 stops / 526 m, Dijkstra
4 stops / 268 m, 0.5 m/px, 1.4 m/s, 18 places / 14 buildings / 31 walkways /
4 junctions).

**2. All theory removed from the GUI.** The user asked to remove all theory,
so these blocks were deleted (not translated): the "MOST CONFUSING PART"
explanation box, all "Simple note" paragraphs under the map legend, the
whole SIMPLE GUIDE panel and its sidebar item, every short "simple meaning"
note next to a DSA label (Queue, Priority Queue, dist[], parent[], Stack,
BST, In-order Traversal, Insertion Sort), the explanation sentences in the
BFS vs Dijkstra comparison cards, the BST example tree box, and the word
meanings glossary. What stays is plain and easy to read: short labels on
every button and panel ("Start place", "Destination", "FIND ROUTE", "BACK",
"FIND NEAREST", "Search building", "Facility type", "Type filter",
"MAP LEGEND", "ROUTE FINDER", "NEAREST FACILITY — TOP 5", "DSA LAB —
LIVE"), results in plain words ("Total distance: 526 m | Stops: 3 |
Walking time: 6.3 min"), the map legend short labels, and one short hint
line in the Route Finder ("Click a place on the map to set Start, then
click another for Destination.").

The separate guide is now a short English HOW-TO instead of a theory guide:
**`campus-navigator-how-to.pdf`** (2 pages, numbered steps in plain English)
— how to run it, find a route, use search, nearest facility and Edit Mode.
The old Roman Urdu guide and the English Simple Guide are superseded.

**Also fixed in v5 (GUI behaviour, from the user's report):**

- **Start == Destination guard:** if Start and Destination are the same
  place, FIND ROUTE no longer runs an empty 0 m animation. It shows
  "Start and Destination are the same place — please choose a different
  destination." The same guard is in the map clicks and in the detail-card
  SET AS START / SET AS DESTINATION buttons, so the second choice can never
  silently become the same as the first.
- **FIND ROUTE now animates WITH the animation:** before, the gold route line
  was only drawn after all algorithm steps finished (about 620 ms per step,
  so the map did not move for roughly 10 seconds). Now the gold route draws
  segment by segment *while* the steps run (one step every 280 ms), and a
  progress line shows "Animating… step X of Y — route segment Z of N", ending
  with "Animation finished — route complete".

**How it was tested:** every visible control was tested one by one in a DOM
simulation (jsdom) — FIND ROUTE with animation, BFS/Dijkstra mode buttons,
BACK, search, FIND NEAREST, Edit Mode, EXPORT buttons, type filter chips,
sidebar items, node clicks, detail-card buttons, the start==dest guard and
the clock — plus a check that no theory block or empty panel is left where
the removed blocks were. See `verification/TEST_OUTPUT.txt` (v5 test note at
the end).

## How to compile and run the C++ console version

```bat
g++ -std=c++17 -Wall -Wextra -Icpp/include cpp/src/main_console.cpp -o campus_console
campus_console data
```

(On Linux/macOS use `./campus_console data`.) The console program loads the same
data files, runs DS unit checks, BFS and Dijkstra on sample pairs with full step
traces, BST search / prefix search / directory, nearest facility, and edge cases
(start = destination, unreachable node, unknown building). Real captured output
is in `verification/TEST_OUTPUT.txt`.

There is also a raylib GUI source (`cpp/src/gui_main.cpp`) per the proposal's
tech stack. **Honest note:** raylib was not installed on the machine that built
this package, so that file was not compiled there — it compiles to a harmless
message stub when raylib is absent, and builds the real raylib window where
raylib is installed:
`g++ -std=c++17 -Icpp/include cpp/src/gui_main.cpp -o campus_gui -lraylib -lGL -lm -lpthread -ldl -lrt -lX11`

## Data file formats (in `data/`)

- `nodes.txt` — `id|name|pixelX|pixelY|type` (canvas 1000×700; types: gate,
  junction, building, cafeteria, mosque, atm, parking, washroom). 18 nodes.
- `edges.txt` — `nodeIdA nodeIdB lengthMetres`. Undirected walkways.
- `buildings.txt` — `nodeId|name|departments|facilities` (directory/BST entries).

## Scale

On the map, **1 pixel = 0.5 metre** — every walkway length is its pixel
distance × 0.5. Walking time uses a normal speed of **1.4 m/s**
(about 5 km/h).

## Data Structure → Feature mapping (from the proposal)

| DSA concept | How it is used | Feature it powers |
|---|---|---|
| Singly linked list (adjacency list) | Each node holds a linked list of neighbours + edge length in metres | Storing the campus graph |
| Queue | Frontier of places to visit, level by level | BFS, fewest-stops route |
| Arrays | `visited[]`, `parent[]`, `dist[]` indexed by node | BFS & Dijkstra bookkeeping |
| Stack | Walk `parent[]` back from destination; popping gives the route in order | Route reconstruction |
| Stack | Previously viewed routes | Route history, Back button |
| Sorted linked list as priority queue | Always remove the unvisited node with smallest distance so far | Dijkstra, shortest-distance route |
| Binary Search Tree | Buildings keyed by name; search + prefix search | Search box |
| In-order traversal | Visits BST nodes in alphabetical order | Building directory |
| Insertion sort | Sort facilities of one type by distance | Nearest-facility list |
| Classes / structs / templates | `Node`, `Edge`, `Building` structs; `Graph`, `BST<...>`, `Queue<int>` classes | Whole project |
| File handling | Read/write `nodes.txt`, `edges.txt`, `buildings.txt` | Loading the map, edit mode |

## Honest limits

- The campus layout in the data files is a **representative layout** of plausible
  campus places on a 1000×700 canvas — it is editable data, **not a surveyed map**,
  and the GUI draws a clean dark vector-style map from that data, **not a real
  satellite photo** (none was available). Correct it any time with edit mode /
  by editing the text files.
- No GPS, no live location, no live map services or APIs, no indoor navigation,
  no vehicle routing — exactly as the proposal scopes out.
- The raylib GUI source is included but was **not compiled** on the build machine
  (raylib not installed) — see above. The HTML GUI and the C++ console program
  are the verified, runnable deliverables; both implement the same BFS/Dijkstra
  logic on the same data.
- The C++ backend uses **no STL containers** for its core structures (own
  LinkedList, Queue, Stack, SortedList, BST in `cpp/include/ds_library.h`).
  `std::string` and file streams are used for text/file handling only.
