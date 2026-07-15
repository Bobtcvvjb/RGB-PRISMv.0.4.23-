#include "raylib.h"
#include <cmath>

const int SCREEN_W = 800;
const int SCREEN_H = 450;

struct Player {
    float x = 3.5f;
    float y = 3.5f;
    float dirX = -1.0f;
    float dirY = 0.0f;
    float planeX = 0.0f;
    float planeY = 0.66f; // FOV
};

int worldMap[16][16] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Raylib Doom-like Base");
    SetTargetFPS(60);

    Player player;

    while (!WindowShouldClose()) {
        float delta = GetFrameTime();
        float moveSpeed = 3.0f * delta;
        float rotSpeed = 2.0f * delta;

        // Movement
        if (IsKeyDown(KEY_W)) {
            float nx = player.x + player.dirX * moveSpeed;
            float ny = player.y + player.dirY * moveSpeed;
            if (worldMap[(int)ny][(int)nx] == 0) {
                player.x = nx;
                player.y = ny;
            }
        }
        if (IsKeyDown(KEY_S)) {
            float nx = player.x - player.dirX * moveSpeed;
            float ny = player.y - player.dirY * moveSpeed;
            if (worldMap[(int)ny][(int)nx] == 0) {
                player.x = nx;
                player.y = ny;
            }
        }
        if (IsKeyDown(KEY_A)) {
            float nx = player.x - player.dirY * moveSpeed;
            float ny = player.y + player.dirX * moveSpeed;
            if (worldMap[(int)ny][(int)nx] == 0) {
                player.x = nx;
                player.y = ny;
            }
        }
        if (IsKeyDown(KEY_D)) {
            float nx = player.x + player.dirY * moveSpeed;
            float ny = player.y - player.dirX * moveSpeed;
            if (worldMap[(int)ny][(int)nx] == 0) {
                player.x = nx;
                player.y = ny;
            }
        }

        // Rotation
        if (IsKeyDown(KEY_LEFT)) {
            float oldDirX = player.dirX;
            player.dirX = player.dirX * cos(rotSpeed) - player.dirY * sin(rotSpeed);
            player.dirY = oldDirX * sin(rotSpeed) + player.dirY * cos(rotSpeed);

            float oldPlaneX = player.planeX;
            player.planeX = player.planeX * cos(rotSpeed) - player.planeY * sin(rotSpeed);
            player.planeY = oldPlaneX * sin(rotSpeed) + player.planeY * cos(rotSpeed);
        }
        if (IsKeyDown(KEY_RIGHT)) {
            float oldDirX = player.dirX;
            player.dirX = player.dirX * cos(-rotSpeed) - player.dirY * sin(-rotSpeed);
            player.dirY = oldDirX * sin(-rotSpeed) + player.dirY * cos(-rotSpeed);

            float oldPlaneX = player.planeX;
            player.planeX = player.planeX * cos(-rotSpeed) - player.planeY * sin(-rotSpeed);
            player.planeY = oldPlaneX * sin(-rotSpeed) + player.planeY * cos(-rotSpeed);
        }

        BeginDrawing();
        ClearBackground(BLACK);

        // Sky + floor
        DrawRectangle(0, 0, SCREEN_W, SCREEN_H/2, DARKBLUE);
        DrawRectangle(0, SCREEN_H/2, SCREEN_W, SCREEN_H/2, DARKGRAY);

        // Raycaster
        for (int x = 0; x < SCREEN_W; x++) {
            float cameraX = 2.0f * x / float(SCREEN_W) - 1.0f;
            float rayDirX = player.dirX + player.planeX * cameraX;
            float rayDirY = player.dirY + player.planeY * cameraX;

            int mapX = int(player.x);
            int mapY = int(player.y);

            float sideDistX;
            float sideDistY;

            float deltaDistX = (rayDirX == 0) ? 1e30f : fabs(1.0f / rayDirX);
            float deltaDistY = (rayDirY == 0) ? 1e30f : fabs(1.0f / rayDirY);
            float perpWallDist;

            int stepX;
            int stepY;

            int hit = 0;
            int side;

            if (rayDirX < 0) {
                stepX = -1;
                sideDistX = (player.x - mapX) * deltaDistX;
            } else {
                stepX = 1;
                sideDistX = (mapX + 1.0f - player.x) * deltaDistX;
            }
            if (rayDirY < 0) {
                stepY = -1;
                sideDistY = (player.y - mapY) * deltaDistY;
            } else {
                stepY = 1;
                sideDistY = (mapY + 1.0f - player.y) * deltaDistY;
            }

            while (!hit) {
                if (sideDistX < sideDistY) {
                    sideDistX += deltaDistX;
                    mapX += stepX;
                    side = 0;
                } else {
                    sideDistY += deltaDistY;
                    mapY += stepY;
                    side = 1;
                }
                if (worldMap[mapY][mapX] > 0) hit = 1;
            }

            if (side == 0) perpWallDist = sideDistX - deltaDistX;
            else perpWallDist = sideDistY - deltaDistY;

            int lineHeight = int(SCREEN_H / perpWallDist);
            int drawStart = -lineHeight / 2 + SCREEN_H / 2;
            if (drawStart < 0) drawStart = 0;
            int drawEnd = lineHeight / 2 + SCREEN_H / 2;
            if (drawEnd >= SCREEN_H) drawEnd = SCREEN_H - 1;

            Color wallColor = (side == 1) ? GRAY : LIGHTGRAY;
            DrawLine(x, drawStart, x, drawEnd, wallColor);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
