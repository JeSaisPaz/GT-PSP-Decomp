/* GT PSP EBOOT 0x000c0bb0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c0bb0_op(GenObj_t14_arg0_29cd3d *arg)
{
  s8 status;
  u32 index;
  GenObj_t14_000c0bb0_tmp2 *item;
  float fvalue;
  float fvalue2;
  index = r2_fn_000c09fc(arg);
  fvalue2 = GenAddF(GT_LOAD_P(GenObj_t14_GenObjNest_000c0bb0_1, arg->f_8)->f_10, GT_LOAD_P(GenObj_t14_GenObjNest_000c0bb0_1, arg->f_8)->f_14);
  item = GT_LOAD_P(GenObj_t14_000c0bb0_tmp2, arg->f_24);
  if (fvalue2 < 0.0f)
  {
    fvalue2 = GenNegF(fvalue2);
  }
  if ((item->f_48 & 0x19f) == 0)
  {
    fvalue = (float) r2_fn_000c0a90(arg);
    if (GenMulF(GenMulF(fvalue, (float) index), 0.01f) <= GenSubF(fvalue2, gt_fpu_cvt_s_w(((s32)( fvalue2)))))
    {
      status = ((u8) item->f_f);
      goto label_1;
    }
    index = index - (index != 0);
  }
  else
  {
    fvalue = (float) r2_fn_000c0a40(arg);
    if (GenMulF(GenMulF(fvalue, (float) (100 - index)), 0.01f) <= GenSubF(fvalue2, gt_fpu_cvt_s_w(((s32)( fvalue2)))))
    {
      status = ((u8) item->f_f);
      goto label_1;
    }
    if (99 < index)
    {
      status = ((u8) item->f_f);
      goto label_1;
    }
    index = index + 1;
  }
  status = ((u8) item->f_f);
  label_1:
  if ((status != '\0') || (((u8) item->f_6d) != '\0'))
  {
    index = 0;
  }

  r2_fn_000c0ba4(arg, index);
  return;
}
