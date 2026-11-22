#pragma once

typedef enum
{
    KEY_0,
    KEY_1,
    KEY_2,
    KEY_3,
    KEY_4,
    KEY_5,
    KEY_6,
    KEY_7,
    KEY_8,
    KEY_9,
    KEY_W,
    KEY_S,
    KEY_A,
    KEY_D,
    KEY_SPACE,
    KEY_LEFT_SHIFT,
    KEY_LEFT_CONTROL,
    KEY_TAB,
    KEY_G,
    KEY_COUNT
} InputKey;

typedef enum
{
    MOUSE_LEFT,
    MOUSE_RIGHT,
    MOUSE_MIDDLE,
    MOUSE_BUTTON_COUNT
} InputMouseButton;

typedef struct
{
    bool keys[KEY_COUNT];
    bool keys_prev[KEY_COUNT]; // to know pressed & released

    double mouse_x, mouse_y;
    double mouse_dx, mouse_dy;

    bool mouse_buttons[MOUSE_BUTTON_COUNT];
    bool mouse_buttons_prev[MOUSE_BUTTON_COUNT];

    bool meta;
} Input;

void input_poll(Input* state, void* backend_ctx);

static inline bool input_key_held(const Input* s, InputKey k)
{
    return s->keys[k];
}
static inline bool input_key_pressed(const Input* s, InputKey k)
{
    return s->keys[k] && !s->keys_prev[k];
}
static inline bool input_key_released(const Input* s, InputKey k)
{
    return !s->keys[k] && s->keys_prev[k];
}
static inline bool input_mouse_pressed(const Input* s, int btn)
{
    return s->mouse_buttons[btn] && !s->mouse_buttons_prev[btn];
}
static inline bool input_mouse_released(const Input* s, int btn)
{
    return !s->mouse_buttons[btn] && s->mouse_buttons_prev[btn];
}
static inline bool input_mouse_held(const Input* s, int btn)
{
    return s->mouse_buttons[btn];
}
