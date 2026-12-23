// ============================================================
//  gui_main.cpp - Campus Navigator raylib GUI (OPTIONAL / alternative)
//  Per the proposal tech stack: raylib frontend draws the backend
//  results (markers, edges, animated route) and passes clicks in.
//  The backend (campus.h) never calls raylib, so it stays testable
//  in the console (see main_console.cpp).
//
//  NOTE (honest): raylib is NOT installed on the build VM, so this
//  file was NOT compiled there. It compiles as a harmless stub when
//  raylib is absent. With raylib installed it builds the real GUI:
//     g++ -std=c++17 -Icpp/include cpp/src/gui_main.cpp -o campus_gui -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
//  The easy demo GUI for Windows is the HTML one in gui/index.html
//  (open START.bat) - it implements the same BFS/Dijkstra logic.
// ============================================================
#include <iostream>
#include <string>
#include "campus.h"

#if __has_include("raylib.h")
#include "raylib.h"

int main(int argc, char** argv) {
    std::string dir = (argc > 1) ? argv[1] : "data";
    Graph g;
    Directory directory;
    if (!g.load(dir) || !directory.load(dir)) {
        std::cout << "Could not load data from " << dir << "\n";
        return 1;
    }
    const int W = 1000, H = 700;
    InitWindow(W + 320, H, "Campus Navigator - NUST Balochistan Campus (raylib)");
    SetTargetFPS(60);
    int startId = 1, destId = 7;
    RouteResult route = g.dijkstra(startId, destId);
    while (!WindowShouldClose()) {
        // click a marker: first click = start, second click = destination
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 m = GetMousePosition();
            for (int i = 0; i < g.count(); i++) {
                const CampusNode& n = g.nodeAt(i);
                if (CheckCollisionPointCircle(m, {(float)n.x, (float)n.y}, 14)) {
                    startId = destId; destId = n.id;
                    route = g.dijkstra(startId, destId);
                    break;
                }
            }
        }
        BeginDrawing();
        ClearBackground(Color{8, 10, 16, 255});
        for (int i = 0; i < g.count(); i++) {           // walkways
            for (LLNode<AdjEntry>* c = g.neighbours(i).getHead(); c; c = c->next) {
                const CampusNode& a = g.nodeAt(i);
                const CampusNode& b = g.nodeAt(c->data.to);
                DrawLine(a.x, a.y, b.x, b.y, Color{60, 70, 95, 255});
            }
        }
        for (int i = 0; i + 1 < route.pathLen; i++) {  // route
            const CampusNode& a = g.nodeAt(route.path[i]);
            const CampusNode& b = g.nodeAt(route.path[i + 1]);
            DrawLineEx({(float)a.x, (float)a.y}, {(float)b.x, (float)b.y}, 5, GOLD);
        }
        for (int i = 0; i < g.count(); i++) {           // markers + labels
            const CampusNode& n = g.nodeAt(i);
            DrawCircle(n.x, n.y, 10, SKYBLUE);
            DrawText(n.name.c_str(), n.x + 14, n.y - 8, 16, RAYWHITE);
        }
        DrawText("Campus Navigator - click two places to route (Dijkstra)", W + 20, 20, 18, GOLD);
        if (route.found) {
            DrawText(TextFormat("Distance: %d m", route.totalMetres), W + 20, 60, 20, RAYWHITE);
            DrawText(TextFormat("Stops: %d", route.stops), W + 20, 90, 20, RAYWHITE);
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
#else
int main() {
    std::cout << "raylib is not installed on this machine, so the raylib GUI cannot run here.\n";
    std::cout << "Use the console demo (main_console.cpp) or open gui/index.html via START.bat.\n";
    return 0;
}
#endif
