/* GT PSP EBOOT 0x00124124 - adapted operation */
#include "r2_call_ops.h"

float r2_call_00124124_op(void *object1)
{
  GenObj_mech_co_00124124_tmp *item;
  item = r2_fn_001237b4(object1);
  return GenDivF(1.0f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(item->f_94)));
}
