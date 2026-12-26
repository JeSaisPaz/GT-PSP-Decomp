/* GT PSP EBOOT 0x0027388c - Object.setObjectAttribute native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_object_set_object_attribute(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                       u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *name;
    GtAdhocSymbolRef symbol;

    (void)result;
    if (argc != 2u)
        return;
    holder = 0;
    gt_holder_copy_272abc(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_HObject_004ace38);
    name = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (name == 0)
        gt_assert_fail(s_HObject_004ace38);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_symbol, GT_LOAD_P(const GtAdhocValueVtbl, name->vtbl)->to_symbol)(&symbol, name);
    (void)gt_object_set_attribute_0027361c(holder, &symbol, argv + 1);
    gt_symbol_release_slot(&symbol.symbol);
    gt_holder_release(&holder);
}
