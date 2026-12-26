/* GT PSP EBOOT 0x00053d04 - MCarParameter wrapper factory (variant) */
#include "gtparams.h"

u32 mcar_parameter_factory_new2(GtHValue *out, u32 flag_word)
{
    u8 flag = (u8) flag_word;
    GtScriptObject *obj;
    GtHValue tmp;

    obj = (GtScriptObject *)FUN_00257c20(0x1Cu, 4u);
    FUN_00053bec(obj, flag);
    GT_STORE_P(tmp.object , (GtHObject *)obj);
    return gt_hvalue_init(out, &tmp);
}
