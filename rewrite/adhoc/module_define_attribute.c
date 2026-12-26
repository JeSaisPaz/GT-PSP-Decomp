/* GT PSP EBOOT 0x00278fe8 - Module.defineAttribute native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_module_define_attribute(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                   u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *module GT_SLOT_INIT;
    GtAdhocObject *arg;
    GtAdhocObject *value GT_SLOT_INIT;
    GtAdhocSymbolRef symbol;

    (void)result;
    module = 0;
    adhoc_as_class_002783a4(&module, self);
    if (argc == 1u) {
        if (module == 0)
            gt_assert_fail(s_HModule_004ad360);
        arg = GT_LOAD_P(GtAdhocObject, argv[0]);
        if (arg == 0)
            gt_assert_fail(s_HObject_004ad350);
        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_symbol, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_symbol)(&symbol, arg);
        value = 0;
        gt_holder_init_empty(&value);
        gt_attribute_define_0041c3c8(module, &symbol, (GT_PTR32(GtAdhocObject) *) &value);
        gt_holder_release(&value);
        gt_symbol_release_slot(&symbol.symbol);
    } else if (argc == 2u) {
        if (module == 0)
            gt_assert_fail(s_HModule_004ad360);
        arg = GT_LOAD_P(GtAdhocObject, argv[0]);
        if (arg == 0)
            gt_assert_fail(s_HObject_004ad350);
        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_symbol, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_symbol)(&symbol, arg);
        value = 0;
        gt_holder_copy_272abc(&value, argv + 1);
        gt_attribute_define_0041c3c8(module, &symbol, (GT_PTR32(GtAdhocObject) *) &value);
        gt_holder_release(&value);
        gt_symbol_release_slot(&symbol.symbol);
    }
    return gt_holder_release(&module);
}
