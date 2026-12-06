#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

int main()
{
    const int leftMargin = 60;
    const int titleY = 50;
    const int rowSpacing = 40;
    int middleScreenX = GetScreenWidth() / 2;
    
    // Create the application window.
    InitWindow(1920, 1080, "Game of Games");
    SetTargetFPS(240);

    // This variable survives between frames.
    bool tournamentStarted = false;

    // Keep running until the user closes the window or presses Escape.
    while (!WindowShouldClose())
    {
        BeginDrawing();

        // Erase the previous frame with a dark background.
        ClearBackground(Color{18, 20, 28, 255});

        DrawText("GAME OF GAMES", middleScreenX, titleY, 40, RAYWHITE);
        DrawText("Your first raylib + raygui interface",
                 middleScreenX, titleY + rowSpacing, 20, LIGHTGRAY);

        // Rectangle values: x, y, width, height.
        if (GuiButton(Rectangle{leftMargin, titleY + 2 * rowSpacing, 240, 50}, "Start Tournament"))
        {
            tournamentStarted = true;
        }

        if (tournamentStarted)
        {
            DrawText("Button clicked! The tournament can begin.",
                     middleScreenX, titleY + 4 * rowSpacing, 24, GREEN);
        }
        DrawText(
        TextFormat("Mouse: %i, %i", GetMouseX(), GetMouseY()),
                    10, 10, 20, YELLOW
                    );

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
