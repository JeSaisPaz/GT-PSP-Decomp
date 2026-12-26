/* The "less" functor of std::map<script holder, ...>, inlined at every comparison in the EBOOT:
 * the functor object (+0x2c of the map's comparator) is called with the two keys, and the
 * script object it returns is asked for its truth value. */
#ifndef SCRIPT_LESS_H
#define SCRIPT_LESS_H
#include "gt_types.h"

typedef struct ScriptLessVtbl {
    u8 unused_0[0x30];
    u32 is_true_30;
    u8 unused_34[0xcc - 0x34];
    u32 call_cc;
} ScriptLessVtbl;
typedef struct ScriptLessObject {
    GT_PTR32(const ScriptLessVtbl) vtbl;
} ScriptLessObject;
typedef void (*ScriptLessCall)(ScriptLessObject *self, void *result, u32 argc, void *args);
typedef u32 (*ScriptLessIsTrue)(ScriptLessObject *self);

extern void script_less_init_00272aa0(void *holder);
extern void script_less_assign_00257ad8(void *holder, u32 object);
extern void script_less_release_002579ec(void *holder);
extern void script_less_assert_00257b7c(const void *text);
extern const char script_less_text_004ad5a0[];

static inline u32 script_less(const void *comparator, const void *left, const void *right)
{
    struct {
        GT_PTR32(ScriptLessObject) result;
        u32 args[2];
    } frame;
    ScriptLessObject *object;
    u32 less;

    script_less_init_00272aa0(&frame.result);
    script_less_init_00272aa0(&frame.args[0]);
    script_less_init_00272aa0(&frame.args[1]);
    script_less_assign_00257ad8(&frame.args[0], *(const u32 *) left);
    script_less_assign_00257ad8(&frame.args[1], *(const u32 *) right);
    object = GT_LOAD_P(ScriptLessObject, *(const GT_PTR32(ScriptLessObject) *) ((const u8 *) comparator + 0x2c));
    if (object == 0)
        script_less_assert_00257b7c(script_less_text_004ad5a0);
    ((ScriptLessCall) gt_ptr_from_u32(GT_LOAD_P(const ScriptLessVtbl, object->vtbl)->call_cc))(object, &frame.result, 2, frame.args);
    object = GT_LOAD_P(ScriptLessObject, frame.result);
    if (object == 0)
        script_less_assert_00257b7c(script_less_text_004ad5a0);
    less = ((ScriptLessIsTrue) gt_ptr_from_u32(GT_LOAD_P(const ScriptLessVtbl, object->vtbl)->is_true_30))(object);
    script_less_release_002579ec(&frame.args[1]);
    script_less_release_002579ec(&frame.args[0]);
    script_less_release_002579ec(&frame.result);
    return less;
}
#endif
