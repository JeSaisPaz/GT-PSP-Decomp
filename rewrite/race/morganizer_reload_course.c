/* GT PSP EBOOT 0x0002CD6C - morganizer_reload_course. */
#include "race.h"

void morganizer_reload_course(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue name;
    GtHValue result;
    OrganizerHandle *h;
    GtHObject *arg;
    s32 is_string;
    u8 flag;
    u64 code;
    u8 tag = 0;

    if (argc <= 0)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    arg = GT_LOAD_P(GtHObject, argv[0]);
    if (arg == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    is_string = gt_hobject_is_instance(arg, gt_string_class_00267f34());
    if (is_string == 0) {
        code = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_long, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_long)(arg);
    }
    else {
        GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_string)(&name, arg);
        code = organizer_reload_course_from_arg_0012d014(GT_LOAD_P(GtHObject, name.object));
        gt_hstring_release_object(GT_LOAD_P(GtHObject, name.object), &tag);
    }
    flag = organizer_reload_course_0005bd54(h, 0, (u32) code, (u32) (code >> 32));
    gt_hvalue_new_bool_00293a6c(&result, flag);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
}
