/* GT PSP EBOOT 0x000b8c9c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b8c9c_op(GenObj_tailfin_arg0_bd7058 *arg)
{
  GenObj_tailfin_000b8c9c_tmp *item;
  s32 slot;
  GenObj_tailfin_000b8c9c_tmp3 *item_b;
  float fvalue;
  float fvalue2;
  u32 ref_val;
  item_b = GT_LOAD_P(GenObj_tailfin_000b8c9c_tmp3, arg->f_24);
  slot = item_b->f_8;
  ref_val = (u32) r2_fn_000d61c8(arg->f_c, arg->f_10);
  fvalue = (float) (ref_val + 1u);
  if ((-slot) < 0x259)
  {
    fvalue = GenAddF(GenAddF(GenMulF(fvalue, -0.002f), 0.625f), GenMulF(GenDivF(gt_fpu_cvt_s_w(((s32)( ((((s32)( GT_LOAD_P(GenObj_tailfin_000b8c9c_tmp, arg->f_8)->f_58e))) - (((u32)( GT_LOAD_P(GenObj_tailfin_GenObjNest_000b8c9c_2, arg->f_4)->f_2a6))))))), (float) GT_LOAD_P(GenObj_tailfin_GenObjNest_000b8c9c_2, arg->f_4)->f_23c), -2.0f));
    item_b->f_28 = fvalue;
    if (fvalue <= 1.0f)
    {
      if (0.0f <= fvalue)
      {
        return;
      }
      item_b->f_28 = GenBitsF32(((u32)( 0)));
      return;
    }
  }
  else
  {
    item = GT_LOAD_P(GenObj_tailfin_000b8c9c_tmp, arg->f_8);
    fvalue2 = item->f_4f4;
    if (item_b->f_3b == '\0')
    {
      if (((((s32)( ((((u32)( GT_LOAD_P(GenObj_tailfin_GenObjNest_000b8c9c_2, arg->f_4)->f_2a6))) * 3)))) >> 2) <= (((s32)( item->f_58e))))
      {
        label_1:
        fvalue = GenSubF(item_b->f_28, GenMulF(fvalue2, GenAddF(GenMulF(fvalue, -0.4f), 10.0f)));

        item_b->f_28 = fvalue;
        if (0.0f <= fvalue)
        {
          return;
        }
        item_b->f_28 = GenBitsF32(((u32)( 0)));
        return;
      }
      item_b->f_3b_u8 = 1;
    }
    else
      if (((((s32)( ((((u32)( GT_LOAD_P(GenObj_tailfin_GenObjNest_000b8c9c_2, arg->f_4)->f_2a6))) * 0xf)))) >> 4) <= (((s32)( item->f_58e))))
    {
      item_b->f_3b_u8 = 0;
      goto label_1;
    }
    fvalue = GenAddF(item_b->f_28, GenMulF(fvalue2, GenAddF(GenMulF(fvalue, -0.2f), 5.0f)));
    item_b->f_28 = fvalue;
    if (fvalue <= 1.0f)
    {
      return;
    }
  }
  item_b->f_28 = GenBitsF32(((u32)( 0x3f800000)));
  return;
}
