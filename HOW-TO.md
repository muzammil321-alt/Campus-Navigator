# Campus Navigator — HOW TO

**Course:** CS-250 Data Structures and Algorithms, BSAI 3rd Semester, Fall 2026
**Group:** Dawood Ahmed Khan (CMS 560402) & M. Muzammil (CMS 512767)
**Submitted to:** Safder Ali
**Version:** CAMPUS NAVIGATOR v5 — ENGLISH — 2026-12-07

## What is this?

A route finder for the NUST Balochistan Campus. Pick a start place and a
destination. The app draws the walking route on the map and shows the
distance, the number of stops and the walking time.

## 1. How to run it

1. Double-click **START.bat**. The GUI opens in your browser.
2. No install, no server. Or double-click `gui/index.html` directly.

## 2. How to find a route

1. In **ROUTE FINDER**, pick a **Start place** (for example Main Gate).
2. Pick a **Destination** (for example Library).
3. Pick a mode: **BFS — Fewest Stops** or **Dijkstra — Shortest Distance**.
4. Press **FIND ROUTE**.
5. Watch the gold route draw on the map, one walkway at a time. A progress
   line says "Animating… step X of Y — route segment Z of N".
6. When it finishes, the line says "Animation finished — route complete".

Tip: you can also click places on the map. Click one place to set Start,
then click another for Destination.

If Start and Destination are the same place, FIND ROUTE shows this message:
"Start and Destination are the same place — please choose a different
destination." Pick a different destination and press FIND ROUTE again.

## 3. How to read the result

The result box shows:

- **Total distance:** the route length in metres.
- **Stops:** the number of walkways you cross on the route.
- **Walking time:** the walk time in minutes.

Example — Main Gate → Library:

- **BFS — 3 stops, 526 m**
- **Dijkstra — 4 stops, 268 m**

The **BFS vs DIJKSTRA — SIDE BY SIDE** panel shows both routes with bars.

## 4. How to see a place in detail

1. Click any place on the map.
2. The **NODE DETAIL** card on the right shows its name, its TYPE in big
   letters, its departments and facilities (if it has any), and its
   neighbours with distances.
3. Press **SET AS START** or **SET AS DESTINATION** to use that place in a
   route.

## 5. How to search a building

1. In **SEARCH & DIRECTORY**, type the first letters in the search box.
   Type **Lib** and Library appears.
2. The directory lists all buildings A–Z. Click a name to see its details.

## 6. How to find the nearest facility

1. In **NEAREST FACILITY — TOP 5**, pick a facility type: Cafeteria,
   Washroom, Mosque, ATM or Parking.
2. Press **FIND NEAREST**.
3. The closest one is marked CLOSEST, with its distance in metres and its
   walking time. The list is sorted by distance, closest first.

## 7. How to use Edit Mode

1. Tick the **Edit Mode** box to turn it ON.
2. Click an empty space on the map to add a place. Type its name and type.
3. Click two places to add a walkway between them.
4. Press **EXPORT nodes.txt** and **EXPORT edges.txt** to save.
5. Put the downloaded files in the `data` folder to keep the changes.

## 8. The numbers

- **18 places** on the map: 14 buildings / places + 4 junctions.
- **31 walkways** between them.
- Map scale: **1 pixel = 0.5 metre**.
- Walking speed: **1.4 m/s** (about 5 km/h).

## 9. The files

- `gui/index.html` — the whole GUI (START.bat opens this).
- `data/nodes.txt` — each place: name, map position, type.
- `data/edges.txt` — which two places are joined, and the walkway length.
- `data/buildings.txt` — building details (departments, facilities).
- `cpp/src/main_console.cpp` — the C++ console program (for the teacher).
- `verification/TEST_OUTPUT.txt` — the real test results.

## What changed in v5

- All text inside the project is now plain, simple English.
- All long theory text was removed from the GUI. Only short labels and
  results stay.
- FIND ROUTE now draws the gold route while the steps run (one step every
  280 ms), with a progress line.
- If Start and Destination are the same place, FIND ROUTE shows a clear
  message instead of an empty animation.
- The Simple Guide panel was removed. This short HOW-TO takes its place.
