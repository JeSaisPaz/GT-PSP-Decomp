/* GT PSP EBOOT 0x000381c8 - MSpecDB.getCarShortName native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mspecdb_get_car_short_name(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    char buffer[0x100];
    GtAdhocObject *arg;
    u64 code;

    if (argc <= 0)
        return;
    buffer[0] = 'n'; buffer[1] = 'o'; buffer[2] = ' '; buffer[3] = 's';
    buffer[4] = 'u'; buffer[5] = 'c'; buffer[6] = 'h'; buffer[7] = ' ';
    buffer[8] = 'c'; buffer[9] = 'a'; buffer[10] = 'r'; buffer[11] = '\0';
    gt_memzero(buffer + 12, 0, 0xf4);
    (void)gt_car_code_00037848(argv);
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_00497d48);
    code = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_ulong, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_ulong)(arg);
    gt_short_name_of_code_0012ca9c((u32) code, (u32) (code >> 32), buffer, 0x100);
#if !GT_GUEST_LAYOUT
    {
        /* A car of a mod that is not there has no name of its own (runtime/mod/tables/garage_park.hpp). */
        u32 gt_native_garage(u32 op, const void *object, const void *in, u32 in_size, const void *vacant, void *out);
        u32 words[2] = {(u32) code, (u32) (code >> 32)};
        gt_native_garage(6, 0, words, sizeof words, 0, buffer);
    }
#endif
    gt_adhoc_return_text(result, buffer);
}
