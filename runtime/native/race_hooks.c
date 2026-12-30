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

/* Room for the tyre curves of mods, where the game's 32 bit pointers reach it: car_numbers.hpp, CurveRoom, for 4 cars and one
 * to try. */
static float curve_room[5][2][16][2 * 32];

void leaf_00149d9c_update_race(void *world);
void HOOK(gen_tailcallee_0009d94c_00149d9c)(uint32_t world)
{
    (void)gt_native_race_hook(GT_RACE_WORLD, world, word(curve_room), 0u);
    leaf_00149d9c_update_race((void *)(uintptr_t)world);
    (void)gt_native_race_hook(GT_RACE_WORLD_DONE, world, 0u, 0u);
}

void gen_r3_rows_00146c4c(void *car);
void HOOK(r3_fn_00146c4c)(void *car)
{
    (void)gt_native_race_hook(GT_RACE_TYRES, word(car), 0u, 0u);
    gen_r3_rows_00146c4c(car);
}

void r3g_g_00150ff8(void *car);
void HOOK(r3_fn_00150ff8)(void *car)
{
    r3g_g_00150ff8(car);
    (void)gt_native_race_hook(GT_RACE_DRIVEN, word(car), 0u, 0u);
}

void gen_r3_rows_0013a0fc(void *car);
void HOOK(r3_fn_0013a0fc)(void *car)
{
    (void)gt_native_race_hook(GT_RACE_FALL, word(car), 0u, 0u);
    gen_r3_rows_0013a0fc(car);
    (void)gt_native_race_hook(GT_RACE_FELL, word(car), 0u, 0u);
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

/* A car's model ends when the last holder lets it go: the functions of its counter (0x004be3b8), the third of which
 * takes it apart (0x003a8b64). A mod's car gets a counter that tells the host first. */
static uint32_t counter_of_mods[4];
static void (*take_apart)(uint32_t *counter);
static void car_gone(uint32_t *counter)
{
    (void)gt_native_race_hook(GT_CAR_GONE, counter[3], 0u, 0u);
    take_apart(counter);
}

/* A car's model, made for a race or a menu: 0x000982c0 asks its owner (+0x104) for the name of its files. */
void p2r9g_p2r9g_b02_00_000982c0(uint32_t *model, const uint32_t *owner, void *a, void *b, uint32_t menu, void *c);
void HOOK(gen_callee_444d1e_000982c0)(uint32_t *model, const uint32_t *owner, void *a, void *b, uint32_t menu, void *c)
{
    p2r9g_p2r9g_b02_00_000982c0(model, owner, a, b, menu, c);
    uint32_t (*name)(const uint32_t *) = (uint32_t (*)(const uint32_t *))(uintptr_t)((const uint32_t *)(uintptr_t)*owner)[0x104 / 4];
    if (gt_native_race_hook(GT_CAR_LOADED, *model, name(owner), menu) != 0u) {
        uint32_t *counter = (uint32_t *)(uintptr_t)model[1];
        const uint32_t *functions = (const uint32_t *)(uintptr_t)counter[0];

        for (uint32_t i = 0; i < 4u; ++i) counter_of_mods[i] = functions[i];
        take_apart = (void (*)(uint32_t *))(uintptr_t)functions[2];
        counter_of_mods[2] = (uint32_t)(uintptr_t)car_gone;
        counter[0] = word(counter_of_mods);
    }
}

/* 0x00097ab0 draws a car in one view: its shadow in two parts, then, once 0x00097394 has worked out the four wheels, its
 * body and wheels or, for the driver's view, its inside, and last its exhaust. The parts of a mod's car are marked in the
 * drawing list, and the renderer draws another model there: the shadows, and all from the body to the exhaust. */
static uint32_t in_car;
void gen_33_d_003527f4(void *matrix); /* the matrix in use, 4x4 */
void gen_front_08_00097394(void *car, void *owner);
void HOOK(gen_callee_a2c222_00097394)(uint8_t *car, void *owner)
{
    float body[16] __attribute__((aligned(16)));
    const uint32_t inside = car[0xb70] != 0u && *(const uint32_t *)(car + 0x68) != 0u;

    gen_front_08_00097394(car, owner);
    gen_33_d_003527f4(body);
    in_car = gt_native_race_hook(GT_CAR_BEGIN, word(car), word(body), inside);
    if (in_car != 0u) list_word(in_car);
}

static void leave_car(void)
{
    if (in_car != 0u) list_word(gt_native_race_hook(GT_CAR_END, 0u, 0u, 0u));
    in_car = 0u;
}

void gen_sg2_c5_00097810(void *car, uint32_t shadow);
void HOOK(gen_callee_bad017_00097810)(void *car, uint32_t shadow)
{
    if (shadow == 0u) leave_car();
    gen_sg2_c5_00097810(car, shadow);
}

/* The last thing of a car in every view. */
void r6_scene_set_global_005431bc(uint32_t value);
void HOOK(gen_callee_3fe9a7_002f3de8)(uint32_t value)
{
    leave_car();
    r6_scene_set_global_005431bc(value);
}

/* A part of a car's model: 1 the shadow the sun casts, 2 the one below the car, the others from its body on. */
void gen_2c_g_002f6170(uint32_t model, int32_t part, uint32_t files, uint32_t c);
void HOOK(gen_callee_4447e1_002f6170)(uint32_t model, int32_t part, void *files, uint32_t c)
{
    if (part == 1 || part == 2) {
        float body[16] __attribute__((aligned(16)));

        gen_33_d_003527f4(body);
        in_car = gt_native_race_hook(GT_CAR_SHADOW, word(files), word(body), (uint32_t)part);
        if (in_car != 0u) list_word(in_car);
        gen_2c_g_002f6170(model, part, word(files), c);
        leave_car();
        return;
    }
    gen_2c_g_002f6170(model, part, word(files), c);
}

/* 0x0011170c works out the sound of a car for the next moment: its engine, exhaust, turbo and tyres. */
void FUN_0011170c(const uint32_t *sound, uint32_t listener, void *car, uint32_t unused);
void HOOK(gen_callee_35fcfc_0011170c)(const uint32_t *sound, uint32_t listener, void *car)
{
    uint32_t (*gear)(void *) = (uint32_t (*)(void *))(uintptr_t)((const uint32_t *)(uintptr_t)*(const uint32_t *)car)[0xb4 / 4];

    FUN_0011170c(sound, listener, car, 0u);
    (void)gt_native_race_hook(GT_CAR_SOUND, *sound, gear(car), 0u);
}

/* 0x000d41c4 is the thread that reads a course's files whenever it is told to, and ends with what the course is for;
 * 0x000fb228 reads the scenery and all that belongs to it. */
void sceKernelDelayThread_00476988(uint32_t microseconds);
uint32_t fn_s_000fb228(void *course, void *files);
void HOOK(gen_callee_7cb217_000fb228)(void *course, void *files)
{
    while (gt_native_race_hook(GT_TRACK_FILES, word(files), word(course), 0u) != 0u) sceKernelDelayThread_00476988(10000u);
    (void)fn_s_000fb228(course, files);
}

void r2_rem_000d41c4_op(void *session);
void HOOK(gen_tailcallee_000d4764_000d41c4)(uint32_t session)
{
    r2_rem_000d41c4_op((void *)(uintptr_t)session);
    (void)gt_native_race_hook(GT_TRACK_GONE, *(const uint32_t *)(uintptr_t)(session + 0x14u), 0u, 0u);
}
