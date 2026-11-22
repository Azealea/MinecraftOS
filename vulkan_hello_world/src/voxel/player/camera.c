#include "camera.h"

static VEC3(f32) worldup = {0.0f, 0.0f, 1.0f};

VEC3(f32) camera_move_delta(const Camera* camera, const Input* input)
{
    VEC3(f32) delta = {0};
    if (input->meta)
        return delta;

    float movescale = 0.04f;

    if (input_key_held(input, KEY_LEFT_CONTROL))
        movescale *= 10.0f;

    if (input_key_held(input, KEY_W))
        delta = VEC3_ADD(delta, VEC3_SCALE(camera->basis.front, movescale));
    if (input_key_held(input, KEY_S))
        delta = VEC3_ADD(delta, VEC3_SCALE(camera->basis.front, -movescale));
    if (input_key_held(input, KEY_A))
        delta = VEC3_ADD(delta, VEC3_SCALE(camera->basis.right, -movescale));
    if (input_key_held(input, KEY_D))
        delta = VEC3_ADD(delta, VEC3_SCALE(camera->basis.right, movescale));
    if (input_key_held(input, KEY_SPACE))
        delta = VEC3_ADD(delta, VEC3_SCALE(worldup, movescale));
    if (input_key_held(input, KEY_LEFT_SHIFT))
        delta = VEC3_ADD(delta, VEC3_SCALE(worldup, -movescale));

    return delta;
}

void camera_update_look(Camera* camera, const Input* input)
{
    if (input->meta)
        return;

    if (camera->firstMouse)
    {
        camera->firstMouse = false;
        return;
    }

    float sensitivity = 0.01f;
    camera->yaw -= (float)input->mouse_dx * sensitivity;
    camera->pitch -= (float)input->mouse_dy * sensitivity;

    if (camera->pitch > deg_to_rad(89.9f))
        camera->pitch = deg_to_rad(89.9f);
    if (camera->pitch < -deg_to_rad(89.9f))
        camera->pitch = -deg_to_rad(89.9f);

    VEC3(f32) front = {cosf(camera->yaw) * cosf(camera->pitch),
                       sinf(camera->yaw) * cosf(camera->pitch), sinf(camera->pitch)};
    camera->basis.front = vec3_normalize(front);
    camera->basis.right = vec3_normalize(VEC3_CROSS(camera->basis.front, worldup));
    camera->basis.up = VEC3_CROSS(camera->basis.right, camera->basis.front);
}

Camera camera_init(VEC3(i32) pos)
{
    TRACE(VEC3_FMT "\n", VEC3_ARGS(pos));
    Camera camera = {
        .pos = {pos.x, pos.y, pos.z},
    };

    camera.yaw = deg_to_rad(90.0f);
    camera.pitch = 0.0f;

    camera.firstMouse = true;

    VEC3(f32) front = {cosf(camera.yaw) * cosf(camera.pitch),
                       sinf(camera.yaw) * cosf(camera.pitch), sinf(camera.pitch)};
    camera.basis.front = vec3_normalize(front);

    camera.basis.right = vec3_normalize(VEC3_CROSS(camera.basis.front, worldup));
    camera.basis.up = VEC3_CROSS(camera.basis.right, camera.basis.front);

    return camera;
}

void camera_view_proj(const Camera* cam, const VEC3(u32)* extent, mat4 dest)
{
    VEC3(f32) look_pos = VEC3_ADD(cam->pos, cam->basis.front);

    mat4 view;
    mat4_lookat(cam->pos, look_pos, worldup, view);

    mat4 proj;
    mat4_perspective(deg_to_rad(45.0f), (float)extent->x / (float)extent->y, 0.1f, 500.0f,
                     proj);
    proj[1][1] *= -1;

    mat4_mul(proj, view, dest);
}
