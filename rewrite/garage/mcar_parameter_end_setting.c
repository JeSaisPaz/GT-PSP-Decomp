/* GT PSP EBOOT 0x0004b7b4 - MCarParameter Settings.endSetting wrapper */
#include "gtparams.h"

void mcar_parameter_end_setting(GtHValue *out, GT_PTR32(GtHObject) const *holder)
{
    GtHValue self;

    (void)out;
    mcar_parameter_self_from(&self, holder);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MCarParameter_004993bc);
    FUN_000a1cd8(mcar_parameter_engine_of(GT_LOAD_P(GtHObject, self.object)));
    gt_hvalue_release(&self);
}
