/* GT PSP EBOOT 0x0038305c - define a class method native function. */
#include "adhoc.h"

u32 adhoc_native_register_method(GtAdhocClassInfo *cls, const char *name,
                                  const GtAdhocMethodDesc *desc,
                                  GtAdhocNativeFn fn)
{
    GtAdhocSymbol *symbol GT_SLOT_INIT;
    GtAdhocNativeMethod *obj;
    GtAdhocObject *object GT_SLOT_INIT;
    GtAdhocObject *holder GT_SLOT_INIT;

    (void)desc;
    symbol = 0;
    gt_symbol_from_cstr_00265b3c((GT_PTR32(GtAdhocSymbol) *) &symbol, name);
    obj = (GtAdhocNativeMethod *)gt_alloc(0x18, 4);
    gt_ctor_0027c214(obj, (GT_PTR32(GtAdhocSymbol) *) &symbol);
    GT_STORE_P(obj->vtbl , &gt_native_method_vtbl_004d05c8);
    GT_STORE_P(obj->fn , fn);
    gt_symbol_release_slot(&symbol);
    object = (GtAdhocObject *)(void *)obj;
    gt_holder_copy_00259414(&holder, &object);
    gt_module_define_static_002785c8(cls, &holder);
    return gt_holder_release(&holder);
}
