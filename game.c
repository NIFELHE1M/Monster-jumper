#include <math.h>
#include <raylib.h>
#include <stdlib.h>

// character info
// character state
typedef enum { Idle, Moving, COUNT } CharacterState;
typedef struct {
  Image image;
  Texture2D assest;
  int frameCount;
  int framewidth;
  int frameHeight;
  float frameSpeed;
} Textures;
typedef struct {
  int speed;
  Textures *textures;
  CharacterState state;
  Vector2 Velocity;
  Rectangle sourceRec;
  Rectangle destinationRec;
  Vector2 origin;
  int currentFrame;
  int effectiveScreenFrame;
} Character;

// game logic
//
// characters init
// 1. ninja frog
void ninjaFrogInit(Character *ninjaFrog, int windowWidth, int WindowHeight) {
  // 1. assets vars
  ninjaFrog->textures = (Textures *)malloc(COUNT * sizeof(Textures));
  // idle texture
  ninjaFrog->textures[Idle].image =
      LoadImage("./assets/second-assets/Free/Main "
                "Characters/Ninja Frog/Idle (32x32).png");
  ninjaFrog->textures[Idle].assest =
      LoadTextureFromImage(ninjaFrog->textures[Idle].image);

  ninjaFrog->textures[Idle].frameCount = 11;
  ninjaFrog->textures[Idle].framewidth =
      ninjaFrog->textures[Idle].assest.width / ninjaFrog->textures->frameCount;
  ninjaFrog->textures[Idle].frameHeight =
      ninjaFrog->textures[Idle].assest.height;

  ninjaFrog->textures[Idle].frameSpeed = 0;

  // Moving texture
  ninjaFrog->textures[Moving].image = LoadImage(
      "./assets/second-assets/Free/Main Characters/Ninja Frog/Run (32x32).png");
  ninjaFrog->textures[Moving].assest =
      LoadTextureFromImage(ninjaFrog->textures[Moving].image);

  ninjaFrog->textures[Moving].frameCount = 12;
  ninjaFrog->textures[Moving].framewidth =
      ninjaFrog->textures[Moving].assest.width /
      ninjaFrog->textures[Moving].frameCount;
  ninjaFrog->textures[Moving].frameHeight =
      ninjaFrog->textures[Moving].assest.height;

  ninjaFrog->textures[Moving].frameSpeed = 0;

  // 2. character vars
  ninjaFrog->state = Idle;
  ninjaFrog->sourceRec =
      (Rectangle){0, 0, ninjaFrog->textures[ninjaFrog->state].framewidth,
                  ninjaFrog->textures[ninjaFrog->state].frameHeight};
  ninjaFrog->destinationRec = (Rectangle){
      ((float)windowWidth / 2) -
          ((float)ninjaFrog->textures[ninjaFrog->state].framewidth),
      ((float)WindowHeight / 2) -
          ((float)ninjaFrog->textures[ninjaFrog->state].frameHeight),
      ninjaFrog->textures[ninjaFrog->state].framewidth * 2,
      ninjaFrog->textures[ninjaFrog->state].frameHeight * 2};
  ninjaFrog->speed = 100;
  ninjaFrog->Velocity = (Vector2){0, 0};
  ninjaFrog->origin = (Vector2){0, 0};

  ninjaFrog->currentFrame = 0;
  ninjaFrog->effectiveScreenFrame = 1;
}
// main character controls
void updateControlNinjaFrog(Character *ninjaFrog) {
  if (IsKeyDown(KEY_D)) {
    ninjaFrog->state = Moving;
    if (ninjaFrog->sourceRec.width < 0) {
      ninjaFrog->sourceRec.width *= -1;
    }
    ninjaFrog->destinationRec.x += ninjaFrog->speed * GetFrameTime();
  } else {
    if (IsKeyDown(KEY_A)) {
      ninjaFrog->state = Moving;
      if (ninjaFrog->sourceRec.width > 0) {
        ninjaFrog->sourceRec.width *= -1;
      }
      ninjaFrog->destinationRec.x -= ninjaFrog->speed * GetFrameTime();
    } else {
      ninjaFrog->state = Idle;
    }
  }
}

// character frame rotation
void frameRotation(Character *character) {
  // currentFrame and position change
  CharacterState characterState = character->state;
  Textures *characterTextures = character->textures;
  character->textures[characterState].frameSpeed =
      (float)character->textures[characterState].frameCount / GetFPS();

  float newFrameSpeed = (characterTextures[characterState].frameSpeed) *
                        (character->effectiveScreenFrame);

  character->currentFrame = (int)floor(newFrameSpeed);

  character->sourceRec.x =
      character->currentFrame * character->textures[characterState].framewidth;
  character->effectiveScreenFrame++;

  // reset frame animation
  if (newFrameSpeed > character->textures[characterState].frameCount) {
    character->effectiveScreenFrame = 1;
    character->sourceRec.x = 0;
  }
}

// free all the assets and pointers
void freepointers(Character *ninjaFrog) {
  for (int i = 0; i < COUNT; i++) {
    UnloadTexture(ninjaFrog->textures[i].assest);
    UnloadImage(ninjaFrog->textures[i].image);
  }
  free(ninjaFrog->textures);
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
  ninjaFrogInit(&ninjaFrog, windowWidth, WindowHeight);

  // game loop
  while (!WindowShouldClose()) {
    // logic execution
    updateControlNinjaFrog(&ninjaFrog);
    // 1.frame rotation
    frameRotation(&ninjaFrog);

    // drawing section
    BeginDrawing();
    ClearBackground(WHITE);
    // 1. ninja frog
    DrawTexturePro(ninjaFrog.textures[ninjaFrog.state].assest,
                   ninjaFrog.sourceRec, ninjaFrog.destinationRec,
                   ninjaFrog.origin, 0, WHITE);

    EndDrawing();
  }
  CloseWindow();
  freepointers(&ninjaFrog);
  return 0;
}
