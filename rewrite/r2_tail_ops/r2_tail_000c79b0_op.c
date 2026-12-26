/* GT PSP EBOOT 0x000c79b0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c79b0_op(GenObj_t17_arg0_7c904d *arg, s32 arg_b)
{
  u8 slot;
  u8 slot_b;
  GenObj_t17_000c79b0_tmp *item;
  s32 index;
  GenObj_t17_000c79b0_tmp3 *item_b;
  float fvalue;
  float fvalue2;
  s32 slot_c;
  index = arg->f_b50 + arg_b;
  if (0x23 < index)
  {
    index = index - 0x24;
  }
  item_b = (((void *)( ((((void *)( arg))) + (index * 0x24))))) + 0x640;
  slot_c = index + 1;
  if (0x23 < (index + 1))
  {
    slot_c = index - 0x23;
  }
  item = (((void *)( ((((void *)( arg))) + (slot_c * 0x24))))) + 0x640;
  if ((item_b->f_18 <= arg->f_b58) || ((slot = 1, arg->f_b54 <= item_b->f_18)))
  {
    slot = 0;
  }
  slot_b = 0;
  if ((arg->f_b58 < item->f_18) && ((slot_b = 1, arg->f_b54 <= item->f_18)))
  {
    slot_b = 0;
  }
  fvalue = 0.0f;
  if (!slot)
  {
    fvalue = 1.0f;
  }
  fvalue2 = 0.0f;
  item_b->f_1c = GenAddF(item_b->f_1c, GenMulF(GenSubF(fvalue, item_b->f_1c), 0.02f));
  if (!slot_b)
  {
    fvalue2 = 1.0f;
  }
  item->f_1c = GenAddF(item->f_1c, GenMulF(GenSubF(fvalue2, item->f_1c), 0.02f));
  fvalue = item_b->f_1c;
  if (fvalue < 0.0f)
  {
    fvalue = 0.0f;
    item_b->f_1c = GenBitsF32(((u32)( 0)));
  }
  if (1.0f < fvalue)
  {
    item_b->f_1c = GenBitsF32(((u32)( 0x3f800000)));
    item_b->f_1c = GenBitsF32(((u32)( 0x3f800000)));
  }
  else
  {
    item_b->f_1c = fvalue;
  }
  fvalue = item->f_1c;
  if (fvalue < 0.0f)
  {
    fvalue = 0.0f;
    item->f_1c = GenBitsF32(((u32)( 0)));
  }
  if (1.0f < fvalue)
  {
    fvalue = 1.0f;
    item->f_1c = GenBitsF32(((u32)( 0x3f800000)));
  }
  item->f_1c = fvalue;
  if (arg_b < 0)
  {
    fvalue = GenDivF(gt_fpu_cvt_s_w(arg_b), 0.0f);
  }
  else
  {
    fvalue = 0.5f;
    if (arg_b < 0x1f)
    {
      item_b->f_20 = GenBitsF32(((u32)( 0x3f000000)));
      goto label_1;
    }
    fvalue = GenSubF(1.0f, GenDivF((float) (arg_b - 0x1e), 5.0f));
  }
  fvalue = GenMulF(GenMulF(fvalue, 0.5f), 0.5f);
  item_b->f_20 = fvalue;
  label_1:
  if (GenSrem(index, arg->f_600) != 0)
  {
    item_b->f_20 = GenMulF(GenSubF(1.0f, item_b->f_1c), fvalue);
  }

  return;
}
