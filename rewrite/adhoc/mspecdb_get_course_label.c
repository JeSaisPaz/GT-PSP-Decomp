/* GT PSP EBOOT 0x0003a534 - MSpecDB.getCourseLabel native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mspecdb_get_course_label(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    char buffer[0x100];
    GtAdhocObject *arg;
    void *string_class;
    u64 code;

    if (argc <= 0)
        return;
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_00497d48);
    string_class = gt_string_class_00267f34();
    if (gt_object_matches_group_272f20(arg, string_class) != 0) {
        if (result != argv)
            gt_holder_assign(result, arg);
        return;
    }
    buffer[0] = 'n'; buffer[1] = 'o'; buffer[2] = ' '; buffer[3] = 's';
    buffer[4] = 'u'; buffer[5] = 'c'; buffer[6] = 'h'; buffer[7] = ' ';
    buffer[8] = 'c'; buffer[9] = 'o'; buffer[10] = 'u'; buffer[11] = 'r';
    buffer[12] = 's'; buffer[13] = 'e'; buffer[14] = '\0';
    gt_memzero(buffer + 15, 0, 0xf1);
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_00497d48);
    code = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_ulong, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_ulong)(arg);
    (void)gt_label_of_code_0012bfe0((u32) code, (u32) (code >> 32), buffer, 0x100);
    gt_adhoc_return_text(result, buffer);
}
