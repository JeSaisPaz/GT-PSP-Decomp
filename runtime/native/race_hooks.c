/* The game's functions a mod's physics, camera and scene join. Each is called by one name of one caller, so taking
 * that name is enough: the game image defines it (which takes the place of the alias file's PROVIDE), a linked
 * game wraps it (CMakeLists.txt). Without a mod the host answers at once and the game does what it always did. */
#include "race_hooks.h"

#if GT_NATIVE_LINKED_GAME
#define HOOK(name) __wrap_##name
#else
#define HOOK(name) name
#endif

/* The part of a frame, in fiftieths, the race's clock has gone past its last whole frame (0x000d5c70). */
uint32_t gt_race_clock_part;

static uint32_t word(const void *p) { return (uint32_t)(uintptr_t)p; }

/* 0x00062fbc, the race's fixed step: entries first, then the race itself. */
static uint32_t only_camera; /* the only camera that may move in this frame, 0: all */
void gen_sg2_c2_0005c890(void *organizer);
void HOOK(gen_callee_972eb5_0005c890)(void *organizer)
{
    only_camera = gt_native_race_hook(GT_RACE_FRAME, word(organizer), 0u, 0u);
    gen_sg2_c2_0005c890(organizer);
}

void r2_rem_000ddc04_op(void *session, void *step);
void HOOK(gen_callee_43adab_000ddc04)(void *session, void *step)
{
    uint32_t times = gt_native_race_hook(GT_RACE_STEP, word(session), word(step), word(&gt_race_clock_part));

    for (; times != 0u; --times) {
        r2_rem_000ddc04_op(session, step);
        (void)gt_native_race_hook(GT_RACE_STEP_DONE, word(session), word(step), word(&gt_race_clock_part));
    }
}

uint32_t gen_r3_rows_00149484(void *world, int32_t place, void *position, void *turn, int32_t speed);
uint32_t HOOK(gen_callee_fad5a3_00149484)(void *world, int32_t place, void *position, void *turn, int32_t speed)
{
    (void)gt_native_race_hook(GT_RACE_GRID, word(world), (uint32_t)place, 0u);
    return gen_r3_rows_00149484(world, place, position, turn, speed);
}

void leaf_00149d9c_update_race(void *world);
void HOOK(gen_tailcallee_0009d94c_00149d9c)(uint32_t world)
{
    (void)gt_native_race_hook(GT_RACE_WORLD, world, 0u, 0u);
    leaf_00149d9c_update_race((void *)(uintptr_t)world);
    (void)gt_native_race_hook(GT_RACE_WORLD_DONE, world, 0u, 0u);
}

void gen_r3_rows_0013a0fc(void *car);
void HOOK(r3_fn_0013a0fc)(void *car)
{
    (void)gt_native_race_hook(GT_RACE_FALL, word(car), 0u, 0u);
    gen_r3_rows_0013a0fc(car);
}

uint32_t gen_b04_course_r2_00_0010a41c(void *light, void *view, void *scale);
uint32_t HOOK(gen_tailcallee_0010a75c_0010a41c)(uint32_t light, uint32_t view, uint32_t scale)
{
    (void)gt_native_race_hook(GT_RACE_LIGHT, light, 0u, 0u);
    return gen_b04_course_r2_00_0010a41c((void *)(uintptr_t)light, (void *)(uintptr_t)view, (void *)(uintptr_t)scale);
}

/* What an object of the scene draws. The flag at +0x20 (0x002ee238) clears the depth behind it: the sky. */
extern uint32_t gen_ptr_00568e5c; /* where the next word of the drawing list goes */
static void list_word(uint32_t value)
{
    *(uint32_t *)(uintptr_t)gen_ptr_00568e5c = value;
    gen_ptr_00568e5c += 4u;
}

void gen_2c_f_002ee2a4(void *object, void *view);
void HOOK(r6_scene_ext_002ee2a4)(void *object, void *view)
{
    uint32_t colour = ((const uint8_t *)object)[0x20] != 0u ? gt_native_race_hook(GT_RACE_SKY, word(object), 0u, 0u) : 0u;

    if (colour != 0u) list_word(colour);
    gen_2c_f_002ee2a4(object, view);
    if (colour != 0u) list_word(colour & 0xff000000u);
}

void gen_b04_course_03_00122ae0(void *camera, uint32_t session, uint32_t step, uint32_t slot);
void HOOK(FUN_00122ae0)(void *camera, uint32_t session, uint32_t step, uint32_t slot)
{
    if (only_camera == 0u || only_camera == word(camera))
        gen_b04_course_03_00122ae0(camera, session, step, slot);
    (void)gt_native_race_hook(GT_RACE_CAMERA, word(camera), session, slot);
}
