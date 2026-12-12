#include <raylib.h>
#include <stdbool.h>

// GLOBAL VARIABLES
#define WINDOW_WIDTH 840
#define WINDOW_HEIGHT 520

#define SCALE 2
#define FRAME_SPEED 10

#define GRAVITY 1500
#define INITIAL_JUMP_SPEED -620
#define INITIAL_HORIZONTAL_SPEED 100

#define WORLD_WIDTH 840
#define WORLD_HEIGHT 520

// CHARACTER VARIABLES
//  STATE
typedef enum {
  Appearing,
  Idle,
  Moving,
  Jumping,
  Falling,
  State_Count
} Character_State;
// SPRITE
typedef struct {
  int frame_number; // how mush frames in the Sprite
  char *path;
} Sprite;
// TEXTURE
typedef struct {
  Texture2D asset;
  int current_frame;
  int frame_number; // how much frames in the texture
  int frame_counter;
  float frame_width;
  float frame_height;
} Textures;
// CHARACTER
typedef struct {
  Textures textures[State_Count];
  Rectangle source_rec;
  Rectangle destination_rec;
  Character_State state;
  Vector2 velocity;
  bool isOnGround;
  int facing_direction;
} Character;

// GAME LOGIC
//

//
// CHARACTER INITIALIZATION
// TEXTURES
void character_init_tex(Character *character, Sprite *sprite) {
  for (int i = 0; i < State_Count; i++) {
    character->textures[i].asset = LoadTexture(sprite[i].path);
    SetTextureFilter(character->textures[i].asset, TEXTURE_FILTER_POINT);
    character->textures[i].current_frame = 0;
    character->textures[i].frame_counter = 0;
    character->textures[i].frame_number = sprite[i].frame_number;
    character->textures[i].frame_height = character->textures[i].asset.height;
    character->textures[i].frame_width =
        (float)character->textures[i].asset.width / sprite[i].frame_number;
  }
}
// CHARACTER VARIABLES INIT
void character_init(Character *character, Sprite *sprite,
                    Character_State init_state) {
  character_init_tex(character, sprite);
  character->state = init_state;
  character->facing_direction = 1; // right direction

  character->source_rec =
      (Rectangle){0, 0, character->textures[character->state].frame_width,
                  character->textures[character->state].frame_height};

  character->destination_rec = (Rectangle){
      ((float)WINDOW_WIDTH / 2) -
          (character->textures[character->state].frame_width * SCALE / 2),
      ((float)WINDOW_HEIGHT / 2) -
          character->textures[character->state].frame_height * SCALE / 2,
      character->textures[character->state].frame_width * SCALE,
      character->textures[character->state].frame_height * SCALE};

  character->isOnGround = false;
  character->velocity = (Vector2){INITIAL_HORIZONTAL_SPEED, 0};
}

// CHARACTER STATE UPDATE
void set_state(Character *character, Character_State new_state) {
  if (new_state == character->state)
    return;

  character->state = new_state;
  Textures *character_texture = &character->textures[character->state];

  character->source_rec.height = character_texture->frame_height;

  character->source_rec.x = 0;
  character_texture->current_frame = 0;
  character_texture->frame_counter = 0;

  character->destination_rec.x += (character->destination_rec.width -
                                   character_texture->frame_width * SCALE) /
                                  2;
  character->destination_rec.y =
      character->destination_rec.y + (character->destination_rec.height -
                                      character_texture->frame_height * SCALE) /
                                         2;
  character->destination_rec.width = character_texture->frame_width * SCALE;
  character->destination_rec.height = character_texture->frame_height * SCALE;
}

// CHARACTER CONTROLLS
void update_character_controls(Character *character) {
  if (character->state == Appearing &&
      character->textures[character->state].current_frame <
          character->textures[character->state].frame_number)
    return;
  int direction = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);

  if (direction) {
    character->destination_rec.x +=
        direction * character->velocity.x * GetFrameTime();
    character->facing_direction = direction;
  }

  if (IsKeyPressed(KEY_SPACE) && character->isOnGround) {
    character->velocity.y = INITIAL_JUMP_SPEED;
    character->isOnGround = false;
  }
  if (!character->isOnGround) {
    character->velocity.y += GRAVITY * GetFrameTime();
    character->destination_rec.y += character->velocity.y * GetFrameTime();
  }
  if (character->destination_rec.y >=
      WINDOW_HEIGHT - character->destination_rec
                          .height) { // change with collision detection
    character->isOnGround = true;
    character->destination_rec.y =
        WINDOW_HEIGHT - character->destination_rec.height;
  }

  if (!character->isOnGround)
    set_state(character, character->velocity.y >= 0 ? Falling : Jumping);
  else
    set_state(character, direction ? Moving : Idle);

  character->source_rec.width =
      character->facing_direction *
      character->textures[character->state].frame_width;
}

// FRAME ROTATION
void frame_rotation(Character *character) {
  Textures *char_tex = &character->textures[character->state];
  char_tex->frame_counter++;
  if (char_tex->frame_counter > GetFPS() / FRAME_SPEED) {
    char_tex->frame_counter = 0;
    if (character->state == Appearing)
      char_tex->current_frame = char_tex->current_frame + 1;
    else
      char_tex->current_frame =
          (char_tex->current_frame + 1) % char_tex->frame_number;
    character->source_rec.x = char_tex->current_frame * char_tex->frame_width;
  }
}

// ASSETS FREEING
// TODO : implement the freeing mecanism

// MAIN
//
int main() {
  // window init
  InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Monster Jumper");
  // FPS
  SetTargetFPS(60);
  // world Initializing
  //
  // characters
  // main character : ninja frog
  Character ninjaFrog;
  Sprite sprites[State_Count] = {
      {7, "./assets/second-assets/Free/Main Characters/Appearing (96x96).png"},
      {11, "./assets/second-assets/Free/Main "
           "Characters/Ninja Frog/Idle (32x32).png"},
      {12, "./assets/second-assets/Free/Main "
           "Characters/Ninja Frog/Run (32x32).png"},
      {1, "./assets/second-assets/Free/Main Characters/Ninja Frog/Jump "
          "(32x32).png"},
      {1, "./assets/second-assets/Free/Main "
          "Characters/Ninja Frog/Fall (32x32).png"}};

  character_init(&ninjaFrog, sprites, Appearing);

  while (!WindowShouldClose()) {
    // logic execution
    update_character_controls(&ninjaFrog);
    frame_rotation(&ninjaFrog);

    // drawing
    BeginDrawing();
    ClearBackground(WHITE);
    DrawTexturePro(ninjaFrog.textures[ninjaFrog.state].asset,
                   ninjaFrog.source_rec, ninjaFrog.destination_rec,
                   (Vector2){0, 0}, 0.0f, WHITE);

    EndDrawing();
  }

  // TODO: Unloading and freeing evrything
  for (int i = 0; i < State_Count; i++) {
    UnloadTexture(ninjaFrog.textures[i].asset);
  }

  CloseWindow();
  return 0;
}
