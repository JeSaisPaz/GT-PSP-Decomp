/* GT PSP EBOOT 0x00018ce4 - allocate and wrap a new MCarCollection script object. */
#include "gtgarage.h"

extern void *FUN_00257c20(u32 size, u32 align);

void car_collection_factory_new(GtHValue *out)
{
    GtScriptObject *obj;
    GtHValue tmp;

    obj = (GtScriptObject *)FUN_00257c20(0x1c, 4);
    car_collection_script_ctor2(obj);
    GT_STORE_P(tmp.object , (GtHObject *)obj);
    gt_hvalue_init(out, &tmp);
}
