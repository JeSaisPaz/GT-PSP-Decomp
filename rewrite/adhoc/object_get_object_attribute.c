/* GT PSP EBOOT 0x0027358c - Object.getObjectAttribute native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_object_get_object_attribute(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                       u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *object;
    GtAdhocObject *name;
    GtAdhocSymbolRef symbol;

    (void)argc;
    object = GT_LOAD_P(GtAdhocObject, *self);
    if (object == 0)
        gt_assert_fail(s_HObject_004ace38);
    name = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (name == 0)
        gt_assert_fail(s_HObject_004ace38);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_symbol, GT_LOAD_P(const GtAdhocValueVtbl, name->vtbl)->to_symbol)(&symbol, name);
    (void)gt_object_get_attribute_002734b0(object, result, &symbol);
    gt_symbol_release_slot(&symbol.symbol);
}
