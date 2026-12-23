// ============================================================
//  campus.h - Campus Navigator backend (C++17)
//  Graph = adjacency list of singly linked lists.
//  BFS (Queue) = fewest stops. Dijkstra (SortedList as priority
//  queue) = shortest distance. Route rebuild via Stack.
//  Directory = BST by building name. Nearest facility =
//  insertion sort on Dijkstra walking distances (phase 2).
//  No STL containers are used in this backend.
// ============================================================
#ifndef CAMPUS_H
#define CAMPUS_H

#include <string>
#include <fstream>
#include <iostream>
#include <cmath>
#include "ds_library.h"

const int MAXN = 64;              // max graph nodes
const double METRES_PER_PIXEL = 0.5;   // calibration factor (see README)
const double WALK_SPEED = 1.4;         // m/s  (~5 km/h)

struct CampusNode {
    int id = 0;
    std::string name;
    int x = 0, y = 0;             // pixel position on 1000x700 canvas
    std::string type;             // gate/junction/building/cafeteria/...
};

struct Building {
    int nodeId = 0;
    std::string name;
    std::string departments;
    std::string facilities;
};

struct AdjEntry {
    int to = 0;
    int length = 0;               // metres
    bool operator==(const AdjEntry& o) const { return to == o.to && length == o.length; }
};

// one Dijkstra priority-queue item, ordered by distance
struct PQItem {
    int dist = 0;
    int node = 0;
    bool operator<(const PQItem& o) const {
        if (dist != o.dist) return dist < o.dist;
        return node < o.node;
    }
    bool operator==(const PQItem& o) const { return dist == o.dist && node == o.node; }
};

struct RouteResult {
    bool found = false;
    int path[MAXN];
    int pathLen = 0;              // number of nodes in path
    int totalMetres = 0;
    int stops = 0;                // edges traversed
    // step log for the DSA Lab panel / console trace
    std::string steps[MAXN * 4];
    int stepCount = 0;
    void addStep(const std::string& s) { if (stepCount < MAXN * 4) steps[stepCount++] = s; }
};

inline std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}
// split "a|b|c" into caller array
inline int splitPipe(const std::string& line, std::string* out, int maxParts) {
    int n = 0; size_t start = 0;
    while (n < maxParts) {
        size_t p = line.find('|', start);
        if (p == std::string::npos) { out[n++] = trim(line.substr(start)); break; }
        out[n++] = trim(line.substr(start, p - start));
        start = p + 1;
    }
    return n;
}
// Safe integer parse for data files (Bug 2 fix): stoi() throws
// std::invalid_argument / std::out_of_range on bad text and would crash
// the whole program. Returns false instead, so the loader can skip the
// bad line with a warning. Rejects trailing junk ("40abc").
inline bool parseIntSafe(const std::string& s, int& out) {
    std::string t = trim(s);
    if (t.empty()) return false;
    try {
        size_t used = 0;
        int v = std::stoi(t, &used);
        if (used != t.size()) return false;
        out = v;
        return true;
    } catch (const std::invalid_argument&) { return false; }
    catch (const std::out_of_range&) { return false; }
}
inline void warnBadLine(const std::string& file, int lineNo, const std::string& line) {
    std::cerr << "Warning: skipping bad line in " << file << " line " << lineNo << ": " << line << "\n";
}
inline std::string toLowerStr(std::string s) {
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = char(s[i] - 'A' + 'a');
    return s;
}
inline bool startsWithCI(const std::string& text, const std::string& pre) {
    return toLowerStr(text).compare(0, pre.size(), toLowerStr(pre)) == 0;
}

class Graph {
private:
    CampusNode nodes[MAXN];
    int nodeCount = 0;
    LinkedList<AdjEntry> adj[MAXN];   // adjacency list, index = slot
    int slotOf(int id) const {
        for (int i = 0; i < nodeCount; i++) if (nodes[i].id == id) return i;
        return -1;
    }
public:
    int count() const { return nodeCount; }
    const CampusNode& nodeAt(int slot) const { return nodes[slot]; }
    int findById(int id) const { return slotOf(id); }
    int findByName(const std::string& name) const {
        for (int i = 0; i < nodeCount; i++) if (nodes[i].name == name) return i;
        return -1;
    }
    bool addNode(const CampusNode& n) {
        if (nodeCount >= MAXN || slotOf(n.id) >= 0) return false;
        nodes[nodeCount++] = n; return true;
    }
    static int autoLength(const CampusNode& a, const CampusNode& b) {
        double dx = double(a.x - b.x), dy = double(a.y - b.y);
        return int(std::sqrt(dx * dx + dy * dy) * METRES_PER_PIXEL + 0.5);
    }
    bool addEdge(int idA, int idB, int length) {
        int a = slotOf(idA), b = slotOf(idB);
        if (a < 0 || b < 0 || a == b) return false;
        if (length <= 0) length = autoLength(nodes[a], nodes[b]);
        AdjEntry e1; e1.to = b; e1.length = length;
        AdjEntry e2; e2.to = a; e2.length = length;
        adj[a].pushBack(e1); adj[b].pushBack(e2);
        return true;
    }
    const LinkedList<AdjEntry>& neighbours(int slot) const { return adj[slot]; }

    // ---------- file handling ----------
    bool load(const std::string& dir) {
        std::ifstream fn(dir + "/nodes.txt");
        if (!fn) return false;
        std::string line;
        int lineNo = 0;
        while (std::getline(fn, line)) {
            lineNo++;
            line = trim(line);
            if (line.empty() || line[0] == '#') continue;
            std::string p[5];
            if (splitPipe(line, p, 5) < 5) { warnBadLine("nodes.txt", lineNo, line); continue; }
            CampusNode n;
            // Bug 2 fix: bad numbers (e.g. "x" for a coordinate) are skipped
            // with a warning instead of crashing the program in std::stoi.
            if (!parseIntSafe(p[0], n.id) || !parseIntSafe(p[2], n.x) || !parseIntSafe(p[3], n.y)) {
                warnBadLine("nodes.txt", lineNo, line);
                continue;
            }
            n.name = p[1]; n.type = p[4];
            addNode(n);
        }
        std::ifstream fe(dir + "/edges.txt");
        if (!fe) return false;
        lineNo = 0;
        while (std::getline(fe, line)) {
            lineNo++;
            line = trim(line);
            if (line.empty() || line[0] == '#') continue;
            int a = 0, b = 0, len = 0;
            size_t s1 = line.find(' ');
            if (s1 == std::string::npos) { warnBadLine("edges.txt", lineNo, line); continue; }
            size_t s2 = line.find(' ', s1 + 1);
            // Bug 2 fix: every number is parsed safely; a bad line such as
            // "3 x 40" is skipped with a warning instead of crashing.
            bool ok = parseIntSafe(line.substr(0, s1), a);
            if (s2 == std::string::npos) {
                ok = ok && parseIntSafe(line.substr(s1 + 1), b);
                len = 0;
            } else {
                ok = ok && parseIntSafe(line.substr(s1 + 1, s2 - s1 - 1), b)
                        && parseIntSafe(line.substr(s2 + 1), len);
            }
            if (!ok) { warnBadLine("edges.txt", lineNo, line); continue; }
            addEdge(a, b, len);
        }
        return true;
    }
    bool save(const std::string& dir) const {
        std::ofstream fn(dir + "/nodes.txt");
        if (!fn) return false;
        fn << "# Campus Navigator - nodes.txt\n# Format: id|name|pixelX|pixelY|type\n";
        for (int i = 0; i < nodeCount; i++)
            fn << nodes[i].id << '|' << nodes[i].name << '|' << nodes[i].x << '|' << nodes[i].y << '|' << nodes[i].type << "\n";
        std::ofstream fe(dir + "/edges.txt");
        if (!fe) return false;
        fe << "# Campus Navigator - edges.txt\n# Format: nodeIdA nodeIdB lengthMetres\n";
        for (int i = 0; i < nodeCount; i++)
            for (LLNode<AdjEntry>* c = adj[i].getHead(); c; c = c->next)
                if (nodes[i].id < nodes[c->data.to].id)
                    fe << nodes[i].id << ' ' << nodes[c->data.to].id << ' ' << c->data.length << "\n";
        return true;
    }

    // ---------- route reconstruction with a Stack ----------
    RouteResult buildRoute(int start, int dest, const int* parent, const int* distArr, bool useDist) {
        RouteResult r;
        if (parent[dest] == -1 && dest != start) { r.found = false; return r; }
        Stack<int> st;                       // walk parent[] back, pushing
        int cur = dest;
        while (cur != -1) { st.push(cur); if (cur == start) break; cur = parent[cur]; }
        int top = 0;
        int v;
        while (st.pop(v)) r.path[r.pathLen++] = v;   // popping gives route in order
        (void)top;
        r.found = r.pathLen > 0 && r.path[0] == start;
        r.stops = r.pathLen - 1;
        if (useDist) r.totalMetres = distArr[dest];
        else {  // BFS: sum edge lengths along the path
            int sum = 0;
            for (int i = 0; i + 1 < r.pathLen; i++) {
                for (LLNode<AdjEntry>* c = adj[r.path[i]].getHead(); c; c = c->next)
                    if (c->data.to == r.path[i + 1]) { sum += c->data.length; break; }
            }
            r.totalMetres = sum;
        }
        return r;
    }

    // ---------- BFS: fewest stops (Queue) ----------
    RouteResult bfs(int startId, int destId) {
        RouteResult r;
        int s = slotOf(startId), d = slotOf(destId);
        if (s < 0 || d < 0) return r;
        bool visited[MAXN] = {false};
        int parent[MAXN]; int distDummy[MAXN];
        for (int i = 0; i < nodeCount; i++) { parent[i] = -1; distDummy[i] = 0; }
        Queue<int> q;
        visited[s] = true; q.enqueue(s);
        r.addStep("BFS start: enqueue " + nodes[s].name);
        while (!q.empty()) {
            int u; q.front(u); q.dequeue();
            int buf[MAXN]; int qn = q.toArray(buf, MAXN);
            std::string qs = "Visit " + nodes[u].name + " | Queue now: [";
            for (int i = 0; i < qn; i++) { if (i) qs += ", "; qs += nodes[buf[i]].name; }
            qs += "]";
            r.addStep(qs);
            if (u == d) break;
            for (LLNode<AdjEntry>* c = adj[u].getHead(); c; c = c->next) {
                int v = c->data.to;
                if (!visited[v]) { visited[v] = true; parent[v] = u; q.enqueue(v); }
            }
        }
        if (!visited[d]) return r;
        RouteResult out = buildRoute(s, d, parent, distDummy, false);
        for (int i = 0; i < r.stepCount; i++) out.addStep(r.steps[i]);
        out.addStep("Rebuild route: walk parent[] back from destination with a Stack, pop = route in order");
        return out;
    }

    // ---------- Dijkstra: shortest distance (SortedList = priority queue) ----------
    RouteResult dijkstra(int startId, int destId, int* distOut = nullptr) {
        RouteResult r;
        const int INF = 1 << 29;
        int s = slotOf(startId), d = slotOf(destId);
        if (s < 0 || d < 0) {
            // Bug 1 fix: never leave distOut unwritten. An unknown start or
            // destination means every place is unreachable (INF), so callers
            // such as nearestFacilities() never read uninitialised memory.
            if (distOut) for (int i = 0; i < nodeCount; i++) distOut[i] = INF;
            return r;
        }
        int dist[MAXN]; int parent[MAXN]; bool done[MAXN];
        for (int i = 0; i < nodeCount; i++) { dist[i] = INF; parent[i] = -1; done[i] = false; }
        dist[s] = 0;
        SortedList<PQItem> pq;                 // priority queue
        PQItem first; first.dist = 0; first.node = s; pq.insertSorted(first);
        r.addStep("Dijkstra start: dist[" + nodes[s].name + "] = 0, PQ = [" + nodes[s].name + " 0]");
        while (!pq.empty()) {
            PQItem cur; pq.removeMin(cur);
            int u = cur.node;
            if (done[u]) continue;
            done[u] = true;
            r.addStep("Take smallest from PQ: " + nodes[u].name + " (dist " + std::to_string(dist[u]) + " m)");
            if (u == d) break;
            for (LLNode<AdjEntry>* c = adj[u].getHead(); c; c = c->next) {
                int v = c->data.to;
                int nd = dist[u] + c->data.length;
                if (!done[v] && nd < dist[v]) {
                    dist[v] = nd; parent[v] = u;
                    PQItem it; it.dist = nd; it.node = v; pq.insertSorted(it);
                    r.addStep("  relax " + nodes[u].name + " -> " + nodes[v].name + " : dist = " + std::to_string(nd) + " m");
                }
            }
        }
        if (distOut) for (int i = 0; i < nodeCount; i++) distOut[i] = dist[i];
        if (dist[d] >= INF) return r;
        RouteResult out = buildRoute(s, d, parent, dist, true);
        for (int i = 0; i < r.stepCount; i++) out.addStep(r.steps[i]);
        out.addStep("Rebuild route: walk parent[] back from destination with a Stack, pop = route in order");
        return out;
    }

    // all distances from a start (for nearest facility, phase 2)
    void dijkstraAll(int startId, int* distOut) {
        // Bug 1 fix: fill distOut with INF first, so an unknown start id
        // can never leave the caller's dist[] array uninitialised.
        const int INF = 1 << 29;
        if (distOut) for (int i = 0; i < nodeCount; i++) distOut[i] = INF;
        dijkstra(startId, startId, distOut); // fills distOut via full run below
        // full run: run with an unreachable dummy target so loop completes
        int s = slotOf(startId);
        if (s < 0) return;
        int dist[MAXN]; bool done[MAXN];
        for (int i = 0; i < nodeCount; i++) { dist[i] = INF; done[i] = false; }
        dist[s] = 0;
        SortedList<PQItem> pq;
        PQItem f; f.dist = 0; f.node = s; pq.insertSorted(f);
        while (!pq.empty()) {
            PQItem cur; pq.removeMin(cur);
            int u = cur.node;
            if (done[u]) continue;
            done[u] = true;
            for (LLNode<AdjEntry>* c = adj[u].getHead(); c; c = c->next) {
                int nd = dist[u] + c->data.length;
                if (!done[c->data.to] && nd < dist[c->data.to]) {
                    dist[c->data.to] = nd;
                    PQItem it; it.dist = nd; it.node = c->data.to; pq.insertSorted(it);
                }
            }
        }
        for (int i = 0; i < nodeCount; i++) distOut[i] = dist[i];
    }
};

// ---------------- Building directory (BST) ----------------
class Directory {
private:
    BST<std::string, Building> bst;
    Building items[MAXN];
    int itemCount = 0;
public:
    bool load(const std::string& dir) {
        std::ifstream f(dir + "/buildings.txt");
        if (!f) return false;
        std::string line;
        int lineNo = 0;
        while (std::getline(f, line)) {
            lineNo++;
            line = trim(line);
            if (line.empty() || line[0] == '#') continue;
            std::string p[4];
            if (splitPipe(line, p, 4) < 4) { warnBadLine("buildings.txt", lineNo, line); continue; }
            Building b;
            // Bug 2 fix: bad node id is skipped with a warning, not a crash.
            if (!parseIntSafe(p[0], b.nodeId)) { warnBadLine("buildings.txt", lineNo, line); continue; }
            b.name = p[1];
            b.departments = p[2]; b.facilities = p[3];
            if (itemCount < MAXN) items[itemCount++] = b;
            bst.insert(b.name, b);
        }
        return true;
    }
    bool search(const std::string& name, Building& out) const { return bst.search(name, out); }
    int prefixSearch(const std::string& pre, Building* out, int maxN) const {
        // BST stores exact-case keys; do case-insensitive scan of stored items,
        // returned in alphabetical order (items sorted by insertion sort here).
        int n = 0;
        for (int i = 0; i < itemCount && n < maxN; i++)
            if (startsWithCI(items[i].name, pre)) out[n++] = items[i];
        for (int i = 1; i < n; i++) {           // insertion sort by name
            Building key = out[i]; int j = i - 1;
            while (j >= 0 && key.name < out[j].name) { out[j + 1] = out[j]; j--; }
            out[j + 1] = key;
        }
        return n;
    }
    int alphabetical(Building* out, int maxN) const { return bst.inorderTraversal(out, maxN); }
    int count() const { return itemCount; }
};

// ---------------- Nearest facility (insertion sort) ----------------
struct FacilityHit { int slot = 0; int dist = 0; };
inline int nearestFacilities(Graph& g, int fromId, const std::string& type, FacilityHit* out, int maxN) {
    int dist[MAXN];
    g.dijkstraAll(fromId, dist);              // phase 2: true walking distance
    int n = 0;
    for (int i = 0; i < g.count() && n < maxN; i++) {
        if (g.nodeAt(i).type == type && dist[i] < (1 << 28)) {
            out[n].slot = i; out[n].dist = dist[i]; n++;
        }
    }
    for (int i = 1; i < n; i++) {              // insertion sort by distance
        FacilityHit key = out[i]; int j = i - 1;
        while (j >= 0 && key.dist < out[j].dist) { out[j + 1] = out[j]; j--; }
        out[j + 1] = key;
    }
    return n;
}

inline double walkingMinutes(int metres) { return metres / WALK_SPEED / 60.0; }

#endif // CAMPUS_H
