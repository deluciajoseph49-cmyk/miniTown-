#include "raylib.h"
#include <string>
#include <vector>
#include <cmath>

using namespace std;

struct Player {
    float speed;
    int health;
    int hunger;
    int level;
    int currency;
    Rectangle rect;
};

struct NPC {
    string NPCID;
    Rectangle rect;
    vector<string> voiceLines;
    int currentLine = 0;
    bool isTalking = false;
};

Color currentBGColor = SKYBLUE;
const int screenWidth = 800;
const int screenHeight = 450;

int main() {

    Player player = {120.0f, 20, 20, 0, 0, {400.0f, 225.0f, 32.0f, 32.0f}};

    vector<NPC> npcs = {
        {
            "James",
            {500.0f, 225.0f, 32.0f, 32.0f},
            {
                "Hey!, Welcome to our town",
                "Let me tell you the basics of it.",
                "Starting off in order to interact with things you have to tap E,",
                "This includes NPCs or shopkeepers,",
                "Thats about all you can get from me, carry on to the next guy"
            }
        },
        {
            "Shopkeeper",
            {200.0f, 225.0f, 32.0f, 32.0f},
            {
                "Hey! I'm the shopkeeper",
                "You can buy and sell tools to run your land on from me",
                "get more currency by doing tasks"
            }
        }
    };
    InitWindow(screenWidth, screenHeight, " ");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        float dt = GetFrameTime();

        for (NPC& npc : npcs) {
            Rectangle interactionZone = {
                npc.rect.x - 20,
                npc.rect.y - 20,
                npc.rect.width + 40,
                npc.rect.height + 40
            };

            bool canInteract = CheckCollisionRecs(player.rect, interactionZone);

            if (canInteract && IsKeyPressed(KEY_E)) {
                if (!npc.isTalking) {
                    npc.isTalking = true;
                    npc.currentLine = 0;
                } else {
                    npc.currentLine++;

                    if (npc.currentLine >= (int)npc.voiceLines.size()) {
                        npc.isTalking = false;
                        npc.currentLine = 0;
                    }
                }
            }

            if (!canInteract) {
                npc.isTalking = false;
                npc.currentLine = 0;
            }
        }

        if (IsKeyDown(KEY_RIGHT)) {
            player.rect.x += player.speed * dt;
        }
        if (IsKeyDown(KEY_LEFT)) {
            player.rect.x -= player.speed * dt;
        }
        if (IsKeyDown(KEY_UP)) {
            player.rect.y -= player.speed * dt;
        }
        if (IsKeyDown(KEY_DOWN)) {
            player.rect.y += player.speed * dt;
        }

        BeginDrawing();
        ClearBackground(currentBGColor);

        for (const NPC& npc : npcs) {
            Color npcColor = (npc.NPCID == "James") ? RED : YELLOW;
            DrawRectangleRec(npc.rect, npcColor);

            if (npc.isTalking) {
                DrawRectangle(50, 330, 700, 90, Fade(BLACK, 0.8f));
                DrawRectangleLines(50, 330, 700, 90, WHITE);
                DrawTriangle({725.0f, 390.0f}, {725.0f, 406.0f}, {738.0f, 398.0f}, YELLOW);
                DrawText(npc.NPCID.c_str(), 70, 340, 20, YELLOW);
                DrawText(npc.voiceLines[npc.currentLine].c_str(), 70, 370, 18, WHITE);
            }
        }

        DrawRectangleRec(player.rect, BLUE);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
