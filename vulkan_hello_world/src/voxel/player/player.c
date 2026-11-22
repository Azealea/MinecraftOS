#include "player.h"

#include "app.h"
#include "raycast.h"
#include "voxel/block/block_orientation.h"
#include "voxel/block/block_state.h"

Player player_init(VEC3(i32) pos)
{
    return (Player){.cam = camera_init(pos)};
}

static void switch_game_mode(Player* p)
{
    [[maybe_unused]] static const char* gameModeNames[GAMEMODE_COUNT] = {
        [GAMEMODE_NOCLIP] = "noclip",
        [GAMEMODE_CLIP] = "clip",
    };
    p->mode = (p->mode + 1) % GAMEMODE_COUNT;
    INFO("game mode is now: %s", gameModeNames[p->mode]);
}

static void move_player(App* app)
{
    Player* p = &app->player;
    VEC3(f32) delta = camera_move_delta(&p->cam, &app->inputState);

    switch (p->mode)
    {
    case GAMEMODE_NOCLIP:
        p->cam.pos = VEC3_ADD(p->cam.pos, delta);
        break;
    case GAMEMODE_CLIP: // TODO
        p->cam.pos = VEC3_ADD(p->cam.pos, delta);
        break;
    case GAMEMODE_COUNT:
        break;
    }
}

static void break_on_hit(App* app, RaycastHit hit)
{
    world_set_block(&app->world, hit.block, (Block){.type = BLK_AIR}, &app->mesher.dirty);
    TRACE("breaking " VEC3_FMT, VEC3_ARGS(hit.block));
}

static void place_on_hit(App* app, RaycastHit hit, Block block)
{
    VEC3(i32) blockPlace = VEC3_ADD(hit.block, hit.normal);
    world_set_block(&app->world, blockPlace, block, &app->mesher.dirty);
    TRACE("placing " VEC3_FMT, VEC3_ARGS(blockPlace));
}

static enum BlockOrientation rotation_from_camera(const Camera* cam)
{
    VEC3(f32) away = VEC3_SCALE(cam->basis.front, -1);
    enum Direction facing = direction_nearest(away);

    if (facing != Z_PLUS && facing != Z_MINUS)
    {
        return (enum BlockOrientation)facing;
    }

    VEC3(f32) roll = cam->basis.up;
    if (facing == Z_MINUS)
        roll = VEC3_SCALE(roll, -1);
    enum Direction roll_id = direction_nearest(roll);

    return (enum BlockOrientation)(
        (facing == Z_MINUS ? BLKORIENT_DOWN_X_PLUS : BLKORIENT_UP_X_PLUS) + roll_id);
}

static void interact_on_hit(App* app, RaycastHit hit)
{
    world_interact_block(&app->world, hit.block, &app->mesher.dirty);
    TRACE("interacting " VEC3_FMT, VEC3_ARGS(hit.block));
}

void player_consume_input(App* app)
{
    Player* p = &app->player;
    move_player(app);
    camera_update_look(&p->cam, &app->inputState);

    if (app->inputState.meta)
        return;

    if (input_key_pressed(&app->inputState, KEY_G))
        switch_game_mode(p);

    struct pair_key_block
    {
        InputKey key;
        enum BlockType block;
    } pairs[] = {
        {KEY_0, BLK_AIR},       {KEY_1, BLK_APP_CONTROLLER}, {KEY_2, BLK_APP_BRIDGE},
        {KEY_3, BLK_LAMP},      {KEY_4, BLK_APP_SCREEN},     {KEY_5, BLK_GRASS},
        {KEY_6, BLK_DARKSTONE}, {KEY_7, BLK_SNAKE_TEST},     {KEY_8, BLK_OAK},
    };

    for (size_t i = 0; i < sizeof(pairs) / sizeof(pairs[0]); i++)
        if (input_key_pressed(&app->inputState, pairs[i].key))
        {
            p->chosenBlock = pairs[i].block;
        }

    if (input_mouse_pressed(&app->inputState, MOUSE_LEFT))
    {
        RaycastHit hit = raycast(&p->cam, &app->world, 8.0f);
        if (hit.hit)
            break_on_hit(app, hit);
    }
    if (input_mouse_pressed(&app->inputState, MOUSE_RIGHT))
    {
        RaycastHit hit = raycast(&p->cam, &app->world, 8.0f);
        if (hit.hit)
        {
            if (p->chosenBlock == BLK_AIR)
            {
                interact_on_hit(app, hit);
            }
            else
            {
                Block block = {.type = p->chosenBlock};
                if (blockBehaviours[p->chosenBlock].rotates)
                    block_state_set(&block.state, BLK_STATE_ROTATION_BIT,
                                    rotation_from_camera(&app->player.cam));
                place_on_hit(app, hit, block);
            }
        }
    }
}
