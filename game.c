#include <math.h>
#include <raylib.h>

// character info
// character state
typedef enum { Moving = 0, Idle = 1 } CharacterState;
typedef struct {
  // Vector2 position;
  int speed;
  Texture2D asset;
  CharacterState state;
  Vector2 Velocity;
  Rectangle sourceRec;
  Rectangle destinationRec;
  Vector2 origin;
} Character;

// game logic
// character frame rotation
void frameRotation(Character *character, int frameCount, int framewidth,
                   int frameHeight, float *frameSpeed, int *currentFrame,
                   int *effectiveScreenFrame) {
  // currentFrame and position change
  float newSpeed = (*frameSpeed) * (*effectiveScreenFrame);
  *currentFrame = (int)floor(newSpeed);
  character->sourceRec.x = (*currentFrame) * framewidth;
  (*effectiveScreenFrame)++;

  // reset frame animation
  if (newSpeed > frameCount) {
    *effectiveScreenFrame = 1;
    character->sourceRec.x = 0;
  }
}

int main() {

  // init window
  int windowWidth = 840;
  int WindowHeight = 520;
  char windowTitle[] = "Monster Jumper";
  InitWindow(windowWidth, WindowHeight, windowTitle);

  // setting frame rate
  SetTargetFPS(60);

  // Character : Ninja Frog
  Character ninjaFrog;
  // 1. assets vars
  Image ninjaFrogImage = LoadImage("./assets/second-assets/Free/Main "
                                   "Characters/Ninja Frog/Idle (32x32).png");
  Texture2D ninjaFrogTexture = LoadTextureFromImage(ninjaFrogImage);
  int frameCount = 11;
  int framewidth = ninjaFrogTexture.width / frameCount;
  int frameHeight = ninjaFrogTexture.height;
  int currentFrame = 0.0f;
  float frameSpeed = (float)frameCount / 60;
  int effectiveScreenFrame = 1;
  // 2. character vars
  // ninjaFrog.position = (Vector2){((float)windowWidth / 2) -
  // ((float)framewidth / 2), ((float)WindowHeight / 2) - ((float)frameHeight /
  // 2)};
  ninjaFrog.sourceRec = (Rectangle){0, 0, framewidth, frameHeight};
  ninjaFrog.destinationRec =
      (Rectangle){((float)windowWidth / 2) - ((float)framewidth / 2),
                  ((float)WindowHeight / 2) - ((float)frameHeight / 2),
                  framewidth * 2, frameHeight * 2};
  ninjaFrog.asset = ninjaFrogTexture;
  ninjaFrog.speed = 0;
  ninjaFrog.Velocity = (Vector2){0, 0};
  ninjaFrog.state = Idle;
  ninjaFrog.origin = (Vector2){0, 0};

  // game loop
  while (!WindowShouldClose()) {
    // logic execution
    // 1.frame rotation
    frameRotation(&ninjaFrog, frameCount, framewidth, frameHeight, &frameSpeed,
                  &currentFrame, &effectiveScreenFrame);

    // drawing section
    BeginDrawing();
    ClearBackground(WHITE);
    // 1. ninja frog
    DrawTexturePro(ninjaFrog.asset, ninjaFrog.sourceRec,
                   ninjaFrog.destinationRec, ninjaFrog.origin, 0, WHITE);

    EndDrawing();
  }

  UnloadTexture(ninjaFrogTexture);
  UnloadImage(ninjaFrogImage);

  return 0;
}
