#include <raylib.h>

// GLOBAL VARS
#define WINDOW_WIDTH 840
#define WINDOW_HEIGHT 520
#define FRAME_WIDTH 32
#define SCALE 2
#define FRAME_SPEED 10
#define FPS 60

// generale character info
// state
typedef enum { Idle, Moving, STATE_COUNT } CharacterState;
typedef struct {
  Texture2D asset;
  int currentFrame;
  int frameCounter;
} Textures;
// vars
typedef struct {
  Textures textures[STATE_COUNT];
  Rectangle sourceRec;
  Rectangle destinationRec;
  CharacterState state;
  CharacterState previousState;
  int speed;
} Character;

// game logic
//
// character init values
// main character texture
void mainCharacterInitTex(Character *mainCharacter, char **sprites) {
  // textures vars
  for (int i = 0; i < STATE_COUNT; i++) {
    mainCharacter->textures[i].asset = LoadTexture(sprites[i]);
    SetTextureFilter(mainCharacter->textures[i].asset, TEXTURE_FILTER_POINT);
    mainCharacter->textures[i].currentFrame = 0;
    mainCharacter->textures[i].frameCounter = 0;
  }
}
//  main character stats
void mainCharacterInit(Character *mainCharacter, char **sprites) {
  mainCharacterInitTex(mainCharacter, sprites);
  mainCharacter->state = Idle;
  mainCharacter->previousState = Idle;
  mainCharacter->speed = 90;

  mainCharacter->destinationRec = (Rectangle){
      ((float)WINDOW_WIDTH / 2) - ((float)FRAME_WIDTH / 2),
      ((float)WINDOW_HEIGHT / 2) -
          ((float)mainCharacter->textures[mainCharacter->state].asset.height /
           2),
      FRAME_WIDTH * SCALE,
      mainCharacter->textures[mainCharacter->state].asset.height *
          SCALE}; // to change with actual starting coordinates of the game

  mainCharacter->sourceRec = (Rectangle){
      0, 0, FRAME_WIDTH,
      mainCharacter->textures[mainCharacter->state]
          .asset.height}; // hard coded frame width until further changes
}
// main character state update
void setState(Character *mainCharacter, CharacterState newState) {
  mainCharacter->state = newState;
  if (mainCharacter->state != mainCharacter->previousState) {
    // storing the state
    mainCharacter->previousState = mainCharacter->state;
    // updating dimentions to match the state's texture
    mainCharacter->sourceRec.height =
        mainCharacter->textures[mainCharacter->state].asset.height;
    mainCharacter->destinationRec.height =
        mainCharacter->textures[mainCharacter->state].asset.height * SCALE;
    // resetting frame pointers
    mainCharacter->sourceRec.x = 0;
    mainCharacter->textures[mainCharacter->state].currentFrame = 0;
    mainCharacter->textures[mainCharacter->state].frameCounter = 0;
  }
}
// main character controlls
void updateControlsMainChar(Character *mainCharacter) {
  int direction = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
  if (direction) {
    setState(mainCharacter, Moving);
    mainCharacter->destinationRec.x +=
        direction * mainCharacter->speed * GetFrameTime();
    mainCharacter->sourceRec.width = FRAME_WIDTH * direction;
  } else {
    setState(mainCharacter, Idle);
  }
}

// frame rotation
void frameRotation(Character *character) {
  character->textures[character->state].frameCounter++;
  if (character->textures[character->state].frameCounter >= FPS / FRAME_SPEED) {
    character->textures[character->state].frameCounter = 0;
    character->textures[character->state].currentFrame =
        (character->textures[character->state].currentFrame + 1) %
        (character->textures[character->state].asset.width / FRAME_WIDTH);

    character->sourceRec.x =
        (float)character->textures[character->state].currentFrame * FRAME_WIDTH;
  }
}

// assets freeing
// TODO : implement the freeing mecanisem
int main() {
  // window init
  InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Monster Jumper");
  // FPS
  SetTargetFPS(FPS);
  // characters
  // main character : ninja frog
  Character ninjaFrog;
  char *sprites[STATE_COUNT] = {
      "./assets/second-assets/Free/Main Characters/Ninja "
      "Frog/Idle (32x32).png",
      "./assets/second-assets/Free/Main Characters/Ninja Frog/Run (32x32).png"};

  mainCharacterInit(&ninjaFrog, sprites);

  while (!WindowShouldClose()) {
    // logic execution
    updateControlsMainChar(&ninjaFrog);
    frameRotation(&ninjaFrog);

    // drawing
    BeginDrawing();
    ClearBackground(WHITE);
    DrawTexturePro(ninjaFrog.textures[ninjaFrog.state].asset,
                   ninjaFrog.sourceRec, ninjaFrog.destinationRec,
                   (Vector2){0, 0}, 0.0f, WHITE);
    EndDrawing();
  }

  // TODO: Unloading and freeing evrything
  for (int i = 0; i < STATE_COUNT; i++) {
    UnloadTexture(ninjaFrog.textures[i].asset);
  }

  CloseWindow();
  return 0;
}
