/* GT PSP EBOOT 0x0024f814 - STStructure.define native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_ststructure_define(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                              u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *structure GT_SLOT_INIT;
    GtAdhocObject *type GT_SLOT_INIT;
    GtAdhocObject *arg;
    GtAdhocSymbolRef symbol;
    u32 count;

    (void)result;
    if (argc != 2u && argc != 3u)
        return;
    type = 0;
    adhoc_as_class_0024ea18(&type, argv + 1);
    structure = 0;
    adhoc_as_class_0024f34c(&structure, self);
    if (structure == 0)
        gt_assert_fail(s_STStructure_004ab5a0);
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004ab520);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_symbol, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_symbol)(&symbol, arg);
    if (argc == 2u) {
        gt_structure_define_004197a4(structure, &symbol, (GT_PTR32(GtAdhocObject) *) &type);
    } else {
        arg = GT_LOAD_P(GtAdhocObject, argv[2]);
        if (arg == 0)
            gt_assert_fail(s_HObject_004ab520);
        count = (u32)GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
        gt_structure_define_array_0024f5a4(structure, &symbol, (GT_PTR32(GtAdhocObject) *) &type, count, 0);
    }
    gt_symbol_release_slot(&symbol.symbol);
    gt_holder_release(&structure);
    gt_holder_release(&type);
}
