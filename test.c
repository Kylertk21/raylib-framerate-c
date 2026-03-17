#include "raylib.h"

int main(void) {
  const int screenWidth = 800;
  const int screenHeight = 450;

  InitWindow(screenWidth, screenHeight, "Test");

  int currentFps = 60;
  SetTargetFPS(currentFps);

  Vector2 deltaCircle = {0, (float)screenHeight / 3.0f};
  Vector2 frameCircle = {0, (float)screenHeight * (2.0f / 3.0f)};

  const float speed = 10.0f;
  const float circleRadius = 32.0f;

  while (!WindowShouldClose()) { // Detect window close button

    float mouseWheel = GetMouseWheelMove(); // Adjust FPS based on mouse wheel
    if (mouseWheel != 0) {
      currentFps += (int)mouseWheel;
      if (currentFps < 0)
        currentFps = 0;
      SetTargetFPS(currentFps);
    }

    // GetFrameTime() returns the time it took to draw the last frame in seconds
    // Uses delta time to make the circle look like its moving at a consistent
    // speed
    //
    // Multiply by arbitrary value to make the speed closer to the other circle
    // (60 fps) for comparison, this gives Delta time which is independent of
    // FPS

    deltaCircle.x +=
        GetFrameTime() * 6.0f * speed; // FrameTime * 6 * 10 (Delta time)

    frameCircle.x +=
        0.1f * speed; // Can move faster or slower visually depending on FPS

    // Reset if either circle is off screen
    if (deltaCircle.x > screenWidth)
      deltaCircle.x = 0;
    if (frameCircle.x > screenWidth)
      frameCircle.x = 0;

    // Reset circle posititions
    if (IsKeyPressed(KEY_R)) {
      deltaCircle.x = 0;
      frameCircle.x = 0;
    }

    BeginDrawing();

    ClearBackground(RAYWHITE);

    DrawCircleV(deltaCircle, circleRadius, RED);
    DrawCircleV(frameCircle, circleRadius, BLUE);

    const char *fpsText = 0;
    if (currentFps <= 0)
      fpsText = TextFormat("FPS: unlimited (%i)", GetFPS());
    else
      fpsText = TextFormat("FPS: %i (target: %i)", GetFPS(), currentFps);

    DrawText(fpsText, 10, 10, 20, DARKGRAY);
    DrawText(TextFormat("Frame time %02.02f ms", GetFrameTime()), 10, 30, 20,
             DARKGRAY);
    DrawText("Scroll wheel to change FPS limit, r to reset", 10, 50, 20,
             DARKBLUE);

    DrawText("FUNC: x += GetFrameTime()*speed", 10, 90, 20, RED);
    DrawText("FUNC: x += speed", 10, 240, 20, BLUE);

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
