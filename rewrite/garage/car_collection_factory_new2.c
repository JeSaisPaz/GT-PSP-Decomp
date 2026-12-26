/* GT PSP EBOOT 0x00018d34 - allocate and wrap an MCarCollection script object. */
#include "gtgarage.h"

u32 car_collection_factory_new2(GtHValue *out)
{
    GtScriptObject *obj;
    GtHValue tmp;

    obj = (GtScriptObject *)FUN_00257c20(0x1c, 4);
    car_collection_script_ctor2(obj);
    GT_STORE_P(tmp.object , (GtHObject *)obj);
    return gt_hvalue_init(out, &tmp);
}
