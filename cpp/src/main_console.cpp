// ============================================================
//  main_console.cpp - Campus Navigator console demo + tests
//  CS-250 DSA - M. Muzammil (512767) & Dawood Ahmed Khan (560402)
//  Loads data/*.txt, runs BFS, Dijkstra, BST search/directory,
//  nearest facility, DS unit checks and edge cases.
//  Build: g++ -std=c++17 -Wall -Wextra -Icpp/include cpp/src/main_console.cpp -o campus_console
//  Run:   ./campus_console [data-dir]     (default: data)
// ============================================================
#include <iostream>
#include <string>
#include "campus.h"

static void printRoute(Graph& g, const std::string& label, const RouteResult& r) {
    std::cout << label << "\n";
    if (!r.found) { std::cout << "  No route found.\n"; return; }
    std::cout << "  Route: ";
    for (int i = 0; i < r.pathLen; i++) {
        if (i) std::cout << " -> ";
        std::cout << g.nodeAt(r.path[i]).name;
    }
    std::cout << "\n  Stops (edges): " << r.stops
              << " | Total distance: " << r.totalMetres << " m"
              << " | Walking time: " << walkingMinutes(r.totalMetres) << " min\n";
}

int main(int argc, char** argv) {
    std::string dir = (argc > 1) ? argv[1] : "data";
    std::cout << "============================================================\n";
    std::cout << " CAMPUS NAVIGATOR - Console Demo & Tests (CS-250 DSA)\n";
    std::cout << " M. Muzammil (512767) & Dawood Ahmed Khan (560402)\n";
    std::cout << "============================================================\n\n";

    // ---- 0. DS library unit checks ----
    std::cout << "--- DS library unit checks ---\n";
    Queue<int> q; q.enqueue(10); q.enqueue(20); q.enqueue(30);
    int fv = 0; q.front(fv);
    std::cout << "Queue FIFO: front after enqueue 10,20,30 = " << fv << " (expect 10)\n";
    Stack<int> st; st.push(1); st.push(2); st.push(3);
    int tv = 0; st.pop(tv);
    std::cout << "Stack LIFO: pop after push 1,2,3 = " << tv << " (expect 3)\n";
    SortedList<PQItem> pq;
    PQItem a{50, 1}, b{20, 2}, c{80, 3};
    pq.insertSorted(a); pq.insertSorted(b); pq.insertSorted(c);
    PQItem mn; pq.removeMin(mn);
    std::cout << "SortedList PQ: removeMin of {50,20,80} = " << mn.dist << " (expect 20)\n";
    LinkedList<int> ll; ll.pushBack(5); ll.pushBack(7);
    std::cout << "LinkedList: size after 2 pushBack = " << ll.size() << " (expect 2)\n\n";

    // ---- 1. Load data ----
    Graph g;
    Directory directory;
    if (!g.load(dir)) { std::cout << "ERROR: could not load graph from " << dir << "\n"; return 1; }
    if (!directory.load(dir)) { std::cout << "ERROR: could not load buildings from " << dir << "\n"; return 1; }
    std::cout << "--- Data loaded ---\n";
    std::cout << "Nodes loaded: " << g.count() << "\n";
    std::cout << "Buildings in directory (BST): " << directory.count() << "\n\n";

    std::cout << "Adjacency list of Library (node 7):\n  ";
    int lib = g.findById(7);
    for (LLNode<AdjEntry>* cur = g.neighbours(lib).getHead(); cur; cur = cur->next)
        std::cout << g.nodeAt(cur->data.to).name << " (" << cur->data.length << " m)  ";
    std::cout << "\n\n";

    // ---- 2. BFS vs Dijkstra: Main Gate -> Library (they DIFFER by design) ----
    std::cout << "--- TEST 1: Main Gate -> Library ---\n";
    RouteResult bfsR = g.bfs(1, 7);
    RouteResult dijR = g.dijkstra(1, 7);
    printRoute(g, "BFS (fewest stops):", bfsR);
    printRoute(g, "Dijkstra (shortest distance):", dijR);
    std::cout << "  >> Comparison: BFS uses " << bfsR.stops << " stops but " << bfsR.totalMetres
              << " m; Dijkstra uses " << dijR.stops << " stops and only " << dijR.totalMetres
              << " m. DIFFERENT routes - BFS counts stops, Dijkstra counts metres.\n\n";

    std::cout << "BFS step trace (Queue):\n";
    for (int i = 0; i < bfsR.stepCount; i++) std::cout << "  " << bfsR.steps[i] << "\n";
    std::cout << "Dijkstra step trace (Priority Queue):\n";
    for (int i = 0; i < dijR.stepCount && i < 12; i++) std::cout << "  " << dijR.steps[i] << "\n";
    std::cout << "\n";

    // ---- 3. Another pair: Main Gate -> Hostels ----
    std::cout << "--- TEST 2: Main Gate -> Hostels ---\n";
    printRoute(g, "BFS:", g.bfs(1, 13));
    printRoute(g, "Dijkstra:", g.dijkstra(1, 13));
    std::cout << "\n";

    // ---- 4. BST search + prefix search + directory ----
    std::cout << "--- TEST 3: BST building search ---\n";
    Building found;
    if (directory.search("Library", found))
        std::cout << "Search 'Library': FOUND - " << found.departments << " | Facilities: " << found.facilities << "\n";
    else std::cout << "Search 'Library': NOT FOUND\n";
    Building hits[MAXN];
    int hn = directory.prefixSearch("Lib", hits, MAXN);
    std::cout << "Prefix search 'Lib': " << hn << " match(es):";
    for (int i = 0; i < hn; i++) std::cout << " " << hits[i].name;
    std::cout << "\n";
    int hn2 = directory.prefixSearch("Com", hits, MAXN);
    std::cout << "Prefix search 'Com': " << hn2 << " match(es):";
    for (int i = 0; i < hn2; i++) std::cout << " " << hits[i].name;
    std::cout << "\n";
    Building all[MAXN];
    int an = directory.alphabetical(all, MAXN);
    std::cout << "Directory (BST in-order traversal, A-Z):\n";
    for (int i = 0; i < an; i++) std::cout << "  " << (i + 1) << ". " << all[i].name << "\n";
    std::cout << "\n";

    // ---- 5. Nearest facility (insertion sort, Dijkstra distances) ----
    std::cout << "--- TEST 4: Nearest facility from Main Gate (Dijkstra walking distance) ---\n";
    const char* types[5] = {"cafeteria", "mosque", "atm", "parking", "washroom"};
    for (int t = 0; t < 5; t++) {
        FacilityHit fh[MAXN];
        int n = nearestFacilities(g, 1, types[t], fh, MAXN);
        std::cout << "Type '" << types[t] << "': " << n << " found, sorted by distance:";
        for (int i = 0; i < n; i++)
            std::cout << "  [" << g.nodeAt(fh[i].slot).name << " - " << fh[i].dist << " m]";
        std::cout << "\n";
    }
    std::cout << "\n";

    // ---- 6. Edge cases ----
    std::cout << "--- TEST 5: Edge cases ---\n";
    RouteResult same = g.dijkstra(7, 7);
    std::cout << "Start == Destination (Library -> Library): found=" << (same.found ? "yes" : "no")
              << ", stops=" << same.stops << ", distance=" << same.totalMetres << " m\n";
    CampusNode iso; iso.id = 99; iso.name = "Old Observatory"; iso.x = 950; iso.y = 60; iso.type = "building";
    g.addNode(iso);   // isolated node, no edges
    RouteResult un = g.bfs(1, 99);
    std::cout << "Unreachable node (Main Gate -> Old Observatory, isolated): found=" << (un.found ? "yes" : "no")
              << " (expect no)\n";
    Building miss;
    bool okMiss = directory.search("Swimming Pool", miss);
    std::cout << "Unknown building search ('Swimming Pool'): found=" << (okMiss ? "yes" : "no") << " (expect no)\n";
    RouteResult badId = g.dijkstra(1, 12345);
    std::cout << "Unknown node id route (id 12345): found=" << (badId.found ? "yes" : "no") << " (expect no)\n";

    // ---- 7. Bug 1 regression: nearest facility from an unknown start id ----
    std::cout << "\n--- TEST 6 (Bug 1 regression): Nearest facility from unknown start id 999 ---\n";
    {
        FacilityHit fh[MAXN];
        int nW = nearestFacilities(g, 999, "washroom", fh, MAXN);
        std::cout << "nearestFacilities(g, 999, \"washroom\"): " << nW << " hit(s) (expect 0 — was garbage \"Washroom Block 32764 m\" before the fix)\n";
        int nC = nearestFacilities(g, 999, "cafeteria", fh, MAXN);
        std::cout << "nearestFacilities(g, 999, \"cafeteria\"): " << nC << " hit(s) (expect 0)\n";
        if (nW == 0 && nC == 0) std::cout << "Bug 1 regression test: PASS\n";
        else std::cout << "Bug 1 regression test: FAIL\n";
    }

    std::cout << "\nAll console tests completed.\n";
    return 0;
}
