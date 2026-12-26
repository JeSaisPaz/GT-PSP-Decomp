/* GT PSP EBOOT 0x0027a2b0 - Module.removeStatic native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_module_remove_static(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *module GT_SLOT_INIT;
    GtAdhocObject *arg;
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
        gt_module_remove_static_00279e18(module, &symbol);
        gt_symbol_release_slot(&symbol.symbol);
    }
    return gt_holder_release(&module);
}
