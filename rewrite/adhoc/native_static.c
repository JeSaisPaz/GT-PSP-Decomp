/* GT PSP EBOOT 0x00382fb0 - define a module static native function. */
#include "adhoc.h"

u32 adhoc_native_static(void *module, const char *name, GtAdhocNativeFn fn)
{
    GtAdhocSymbol *symbol GT_SLOT_INIT;
    GtAdhocNativeStatic *obj;
    GtAdhocObject *object GT_SLOT_INIT;
    GtAdhocObject *holder GT_SLOT_INIT;

    symbol = 0;
    gt_symbol_from_cstr_00265b3c((GT_PTR32(GtAdhocSymbol) *) &symbol, name);
    obj = (GtAdhocNativeStatic *)gt_alloc(0x18, 4);
    gt_ctor_00282bdc(obj, (GT_PTR32(GtAdhocSymbol) *) &symbol);
    GT_STORE_P(obj->vtbl , &gt_native_static_vtbl_004d0658);
    GT_STORE_P(obj->fn , fn);
    gt_symbol_release_slot(&symbol);
    object = (GtAdhocObject *)(void *)obj;
    gt_holder_copy_00259414(&holder, &object);
    gt_module_define_static_002785c8(module, &holder);
    return gt_holder_release(&holder);
}
