#include "raylib.h"
#include <vector>
#include <cstdlib>
#include <algorithm>

struct Rock {
    Rectangle rect;
    float speed;
};

int main() {
    const int W = 480;
    const int H = 640;

    InitWindow(W, H, "Dodge Rocks (C++ raylib)");
    SetTargetFPS(60);

    Rectangle player = { (float)W/2 - 25, (float)H - 60, 50, 18 };
    float playerSpeed = 360.0f;

    std::vector<Rock> rocks;
    float spawnTimer = 0.0f;
    float spawnInterval = 0.65f; // seconds

    float timeAlive = 0.0f;
    bool gameOver = false;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        if (!gameOver) {
            timeAlive += dt;

            // move
            if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) player.x -= playerSpeed * dt;
            if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) player.x += playerSpeed * dt;
            if (player.x < 0) player.x = 0;
            if (player.x + player.width > W) player.x = W - player.width;

            // difficulty ramp
            float fallSpeed = 180.0f + (int)timeAlive * 8.0f;
            spawnInterval = 0.65f - (int)timeAlive * 0.012f;
            if (spawnInterval < 0.22f) spawnInterval = 0.22f;

            // spawn
            spawnTimer += dt;
            if (spawnTimer >= spawnInterval) {
                spawnTimer = 0.0f;
                int size = 18 + (rand() % 43); // 18..60
                int x = rand() % (W - size);
                Rock r;
                r.rect = { (float)x, (float)-size, (float)size, (float)size };
                r.speed = fallSpeed;
                rocks.push_back(r);
            }

            // update rocks
            for (auto &r : rocks) {
                r.rect.y += r.speed * dt;
                if (CheckCollisionRecs(player, r.rect)) {
                    gameOver = true;
                }
            }

            // optional cleanup (remove rocks that passed)
            rocks.erase(
                std::remove_if(rocks.begin(), rocks.end(),
                               [&](const Rock& r){ return r.rect.y > H + 80; }),
                rocks.end()
            );
        } else {
            if (IsKeyPressed(KEY_SPACE)) {
                // restart
                rocks.clear();
                player = { (float)W/2 - 25, (float)H - 60, 50, 18 };
                spawnTimer = 0.0f;
                spawnInterval = 0.65f;
                timeAlive = 0.0f;
                gameOver = false;
            }
        }

        BeginDrawing();
        ClearBackground(Color{12,14,18,255});

        DrawText(TextFormat("Score: %d", (int)timeAlive), 16, 12, 20, RAYWHITE);

        DrawRectangleRounded(player, 0.25f, 6, Color{80,200,255,255});
        for (auto &r : rocks) {
            DrawRectangleRounded(r.rect, 0.25f, 6, Color{255,120,80,255});
        }

        if (gameOver) {
            DrawRectangle(0, 0, W, H, Color{0,0,0,160});
            DrawText("GAME OVER", W/2 - 110, H/2 - 30, 32, RAYWHITE);
            DrawText("Press SPACE to restart", W/2 - 150, H/2 + 15, 20, RAYWHITE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
