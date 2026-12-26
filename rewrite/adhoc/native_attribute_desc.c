/* GT PSP EBOOT 0x0038382c - define a class attribute native with an explicit descriptor. */
#include "adhoc.h"

u32 adhoc_native_attribute_desc(GtAdhocClassInfo *cls, const char *name,
                                 const GtAdhocMethodDesc *desc,
                                 GtAdhocNativeFn get, GtAdhocNativeFn set)
{
    GtAdhocSymbol *symbol GT_SLOT_INIT;
    GtAdhocNativeAttribute *obj;
    GtAdhocObject *object GT_SLOT_INIT;
    GtAdhocObject *holder GT_SLOT_INIT;

    (void)desc;
    symbol = 0;
    gt_symbol_from_cstr_00265b3c((GT_PTR32(GtAdhocSymbol) *) &symbol, name);
    obj = (GtAdhocNativeAttribute *)gt_alloc(0x1c, 4);
    gt_ctor_00294220(obj, (GT_PTR32(GtAdhocSymbol) *) &symbol);
    GT_STORE_P(obj->vtbl , &gt_native_attribute_vtbl_004b4ce8);
    GT_STORE_P(obj->get , get);
    GT_STORE_P(obj->set , set);
    gt_symbol_release_slot(&symbol);
    object = (GtAdhocObject *)(void *)obj;
    gt_holder_copy_00259414(&holder, &object);
    gt_module_define_static_002785c8(cls, &holder);
    return gt_holder_release(&holder);
}
