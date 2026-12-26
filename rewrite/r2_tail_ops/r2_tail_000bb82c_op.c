/* GT PSP EBOOT 0x000bb82c - adapted operation */
#include "r2_tail_ops.h"
#include "../include/gt_fpu.h"

void r2_tail_000bb82c_op(GenObj_t14_arg0_005ba1 *arg)
{
  GenFrame_000bb82c frame;
  s8 status;
  float *ref;
  GenObj_t14_000bb82c_tmp *item;
  float fvalue;
  s8 *ref_b;
  s32 index;
  GenObj_t14_000bb82c_tmp4 *item_b;
  float fvalue2;
  item_b = ((void *)( GT_LOAD_P(void, arg->f_24_ptr)));
  r2_fn_000c10b8(frame.f_40, arg->f_1c, item_b->f_10);
  ref = r2_fn_c_000db13c(arg->f_c, arg->f_10);
  fvalue2 = *ref;
  item_b->f_11 = ((s8)( frame.f_40[0]));
  if (0 < frame.f_40[0])
  {
    index = 0;
    do
    {
      item = r2_fn_b_000c10c4(frame.f_40, index);
      if (fvalue2 < item->f_14)
      {
        item_b->f_11 = ((s8)( index));
        break;
      }
      index = index + 1;
    }
    while (frame.f_40[0] != index);
  }
  index = (frame.f_40[0] + (((u32)( item_b->f_11_u8)))) - 1;
  if (frame.f_40[0] <= index)
  {
    for (index = index - frame.f_40[0]; frame.f_40[0] <= index; index = index - frame.f_40[0])
    {
    }

  }
  fvalue = GenBitsF32(((u32)( r2_fn_000c12a0(frame.f_40, index))));
  ref_b = r2_fn_b_000c10c4(frame.f_40, gt_fpu_bits(fvalue));
  status = *ref_b;
  item_b->f_13 = status;
  if (status == '\0')
  {
    item_b->f_1c = gt_fpu_from_bits(GT_LOAD_P(GenObj_t14_GenObjNest_000bb82c_1, arg->f_4)->f_1360_u32);
  }
  else
  {
    fvalue = r2_fn_a_000b9ee0(arg, gt_fpu_bits(fvalue));
    item_b->f_1c = fvalue;
  }
  r2_fn_000ba160(arg);
  return;
}
