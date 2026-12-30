/* Game side of gt_game_image.h, compiled into the game image: the host functions the game calls go through a
 * table the host fills, and the few C library functions compiled code needs are here, so the image links
 * without any library and every system runs the same code. Compile with -ffreestanding -fno-builtin. */
#include "gt_game_image.h"
#include "gt_native_hle.h"
#include "race_hooks.c" /* one file for the image and for a linked game */
#include "record_hooks.c"

extern const GtNativeFnEntry gt_native_fn_table[];
extern const size_t gt_native_fn_table_count;
extern const char _end[]; /* linker */

static GtGameHost g_host;

/* r11 carries the called function's guest address: nothing but the jump may run here. */
__attribute__((naked)) static void recomp_entry(void)
{
    __asm__("jmp *%c0(%%rip)" : : "i"(&g_host.recomp_entry));
}

#define PC_NATIVE(which)                                                 \
    static void pc_native_##which(uint32_t out, uint32_t argc, uint32_t argv) \
    {                                                                    \
        g_host.pc_native(which, out, argc, argv);                        \
    }
PC_NATIVE(0)
PC_NATIVE(1)
PC_NATIVE(2)
PC_NATIVE(3)
PC_NATIVE(4)
PC_NATIVE(5)
PC_NATIVE(6)
static void (*const pc_natives[GT_PC_NATIVES])(uint32_t, uint32_t, uint32_t) = {pc_native_0, pc_native_1, pc_native_2,
                                                                                pc_native_3, pc_native_4, pc_native_5,
                                                                                pc_native_6};
extern uint32_t gt_script_mods_off[2];

const GtGameImage gt_game_image = {GT_GAME_IMAGE_MAGIC, 0, gt_native_fn_table, &gt_native_fn_table_count, &g_host, _end,
                                   (const void *)&recomp_entry, pc_natives, gt_script_mods_off};

/* 0x2230ac creates the script module the PC natives join: the link wraps it (--wrap; build_game.py). */
int32_t *__real_fn_str_existpatch_002230ac(int32_t *object);
int32_t *__wrap_fn_str_existpatch_002230ac(int32_t *object)
{
    int32_t *result = __real_fn_str_existpatch_002230ac(object);
    g_host.pc_module_created((uint32_t)*object);
    return result;
}

/* The game calls 0x10a3a4, the course's fog setup, by this name; clear air starts the fog farther out. Defining it
 * here takes the place of the alias file's PROVIDE, which --wrap cannot redirect. */
void gen_b04_course_r2_00_0010a3a4(float near, float far, float fvalue3, uint32_t value4);
void FUN_0010a3a4(float near, float far, float fvalue3, uint32_t value4)
{
    const float scale = g_host.pc_fog_scale();
    gen_b04_course_r2_00_0010a3a4(near * scale, far * scale, fvalue3, value4);
}

/* Likewise 0x1277e8, which gets what the player does from every pad report of the race: the pedals join there. */
void gen_b04_course_03_001277e8(uint32_t *object, void *out, void *state);
void FUN_001277e8(uint32_t *object, void *out, void *state)
{
    g_host.pc_race_pad((uint32_t)(uintptr_t)state);
    gen_b04_course_03_001277e8(object, out, state);
}

/* Likewise 0x179118, in which the menus read the pad: the mouse joins there. */
void gen_p2r2_b05_00_00179118(void *device);
void FUN_00179118(void *device)
{
    g_host.pc_menu_input((uint32_t)(uintptr_t)device);
    gen_p2r2_b05_00_00179118(device);
}

uint64_t gt_native_import_call(uint32_t slot, const uint32_t *regs, uint32_t nregs)
{
    return g_host.import_call(slot, regs, nregs);
}

void gt_native_poll(void) { g_host.poll(); }
void gt_native_trap(const char *symbol) { g_host.trap(symbol); }
void gt_native_script_fault(const char *source, uint32_t line, const char *words, const char *name)
{
    g_host.script_fault(source, line, words, name);
}
uint32_t gt_native_race_hook(uint32_t point, uint32_t a, uint32_t b, uint32_t c) { return g_host.race_hook(point, a, b, c); }
void gt_native_record_hook(uint32_t which, uint32_t object, uint32_t self, int32_t argc, uint32_t argv,
                           uint32_t fake_fn, uint32_t fake_value)
{
    g_host.record_hook(which, object, self, argc, argv, fake_fn, fake_value);
}
uint32_t gt_native_volume_file(const char *name, uint32_t *file)
{
    return g_host.volume_file(name, file);
}
void gt_native_menu_key(void *widget, uint32_t context, uint32_t event)
{
    g_host.menu_key(widget, context, event);
}
uint32_t gt_native_garage(uint32_t op, const void *collection, const void *in, uint32_t in_size, const void *vacant,
                          void *out)
{
    return g_host.garage(op, collection, in, in_size, vacant, out);
}
void gt_native_script_number(char *text, uint32_t size, double value, uint32_t single)
{
    g_host.script_number(text, size, value, single);
}
uint32_t gt_native_script_memory(void) { return g_host.script_memory(); }
uint32_t *gt_native_k0(void) { return g_host.k0(); }
uint32_t gt_native_sp(void) { return g_host.sp(); }
uint32_t gt_native_code_to_guest(uint32_t code) { return g_host.code_to_guest(code); }
uint32_t gt_vfpu_c_dot(const uint32_t *a, const uint32_t *b) { return g_host.vfpu_dot(a, b); }
void gt_vfpu_c_sincos(uint32_t x, uint32_t *s, uint32_t *c) { g_host.vfpu_sincos(x, s, c); }
uint32_t gt_vfpu_c_exp2(uint32_t x) { return g_host.vfpu_exp2(x); }
uint32_t gt_vfpu_c_rcp(uint32_t x) { return g_host.vfpu_rcp(x); }
uint32_t gt_vfpu_c_rsq(uint32_t x) { return g_host.vfpu_rsq(x); }
uint32_t gt_vfpu_c_sqrt(uint32_t x) { return g_host.vfpu_sqrt(x); }

float sqrtf(float x)
{
    __asm__("sqrtss %0, %0" : "+x"(x));
    return x;
}

void *memcpy(void *restrict dst, const void *restrict src, size_t n)
{
    void *d = dst;
    __asm__ volatile("rep movsb" : "+D"(d), "+S"(src), "+c"(n) : : "memory");
    return dst;
}

void *memmove(void *dst, const void *src, size_t n)
{
    char *d = dst;
    const char *s = src;
    if ((uintptr_t)d - (uintptr_t)s >= n)
        return memcpy(dst, src, n);
    while (n-- != 0u)
        d[n] = s[n];
    return dst;
}

void *memset(void *dst, int value, size_t n)
{
    void *d = dst;
    __asm__ volatile("rep stosb" : "+D"(d), "+c"(n) : "a"(value) : "memory");
    return dst;
}

size_t strlen(const char *s)
{
    size_t n = 0;
    while (s[n] != '\0')
        ++n;
    return n;
}

size_t wcslen(const int *s)
{
    size_t n = 0;
    while (s[n] != 0)
        ++n;
    return n;
}
