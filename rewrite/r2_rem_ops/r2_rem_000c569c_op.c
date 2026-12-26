/* GT PSP EBOOT 0x000c569c - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"

u64 r2_rem_000c569c_op(GenObj_rem_arg0_bde55b *value, u32 value2, u32 value3, u32 value4, GenObj_rem_arg4_595892 *object5)
{
  GenFrame_000c569c frame;
  GenObj_rem_000c569c_ptr *entry;
  u32 word;
  float fvalue;
  u32 word2;
  (void) value2;
  fvalue = (float) object5->f_4;
  word = object5->f_0;
  word2 = object5->f_8;
  gen_callee_001505bc(&frame.f_70);
  entry = GT_LOAD_P(GenObj_rem_000c569c_ptr, value->f_14);
  frame.f_44 = '\x01';
  frame.f_40 = value3;
  frame.f_3c = value4;
  if (entry != 0)
  {
    frame.f_70 = word;
    frame.f_6c = fvalue + 200.0f;
    frame.f_68 = word2;
    GT_LOAD_FN(GenVfn_000c569c_1, GT_LOAD_P(GenVt_000c569c_ptr, entry->f_0)->f_18)(entry, &frame.f_70);
  }
  if (frame.f_44 == '\0')
  {
    object5->f_4 = gt_fpu_from_bits(frame.f_64);
    value3 = frame.f_40;
    value4 = frame.f_3c;
  }
  return (((u64) value4) << 32) | ((u32) value3);
}
