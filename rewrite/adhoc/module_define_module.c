/* GT PSP EBOOT 0x00278ec8 - Module.defineModule native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_module_define_module(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *module GT_SLOT_INIT;
    GtAdhocObject *other GT_SLOT_INIT;
    GtAdhocObject *arg;
    GtAdhocSymbolRef symbol;

    (void)result;
    module = 0;
    adhoc_as_class_002783a4(&module, self);
    if (argc == 1u) {
        if (module == 0)
            gt_assert_fail(s_HModule_004ad360);
        other = 0;
        adhoc_as_class_002783a4(&other, argv);
        gt_module_define_00278e50(module, (GT_PTR32(GtAdhocObject) *) &other);
        gt_holder_release(&other);
    } else if (argc == 2u) {
        if (module == 0)
            gt_assert_fail(s_HModule_004ad360);
        arg = GT_LOAD_P(GtAdhocObject, argv[0]);
        if (arg == 0)
            gt_assert_fail(s_HObject_004ad350);
        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_symbol, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_symbol)(&symbol, arg);
        other = 0;
        adhoc_as_class_002783a4(&other, argv + 1);
        gt_module_define_named_00278ba8(module, &symbol, (GT_PTR32(GtAdhocObject) *) &other);
        gt_holder_release(&other);
        gt_symbol_release_slot(&symbol.symbol);
    }
    return gt_holder_release(&module);
}
