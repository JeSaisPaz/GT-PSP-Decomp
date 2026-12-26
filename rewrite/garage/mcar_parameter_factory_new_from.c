/* GT PSP EBOOT 0x00053ee4 - MCarParameter wrapper factory from a source handle */
#include "gtparams.h"

void mcar_parameter_factory_new_from(GtHValue *out, GtCarParameterHandle *h, u32 flag_word)
{
    u8 flag = (u8) flag_word;
    GtScriptObject *obj;
    GtHValue tmp;

    obj = (GtScriptObject *)FUN_00257c20(0x1Cu, 4u);
    FUN_00053e1c(obj, h, flag);
    GT_STORE_P(tmp.object , (GtHObject *)obj);
    gt_hvalue_init(out, &tmp);
}
