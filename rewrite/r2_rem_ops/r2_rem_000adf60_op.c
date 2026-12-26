/* GT PSP EBOOT 0x000adf60 - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000adf60_op(GenObj_rem_arg0_5b5354 *value, u32 value2, GenObj_rem_arg2_19cae7 *object3)
{
  GenFrame_000adf60 frame = {0};
  s32 *handle;
  u8 result;
  GenObj_rem_000adf60_ptr2 *entry;
  GenObj_rem_000adf60_tmp *entry2;
  void *handle2;
  s32 offset;
  u32 word;
  u64 result2;
  entry = GT_LOAD_P(GenObj_rem_000adf60_ptr2, object3->f_0);
  GT_STORE_P(value->f_8 , entry);
  if ((entry == 0) || ((entry2 = GT_LOAD_FN(GenVfn_000adf60_1, GT_LOAD_P(GenVt_000adf60_ptr2, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), object3), entry2 == 0)))
  {
    value->f_328 = 0;
  }
  else
  {
    value->f_328 = 1;
  }
  value->f_329 = 2;
  value->f_c = object3->f_4;
  handle2 = gen_callee_000b661c();
  gen_callee_000b6db4(((void *) value) + 0x10, handle2, 1);
  offset = 0;
  entry2 = (void *) value;
  entry = (void *) object3;
  do
  {
    handle = ((void *) entry) + 0x14;
    offset = offset + 1;
    entry = ((void *) entry) + 4;
    entry2->f_2cc = *handle;
    entry2 = ((void *) entry2) + 4;
  }
  while (offset != 4);
  value->f_2f8 = object3->f_c;
  word = object3->f_10;
  value->f_2fc = word;
  result2 = ((((u64) (word >> 0x10)) << 32) | ((u32) (word << 0x10))) | 0x330e;
  if ((value->f_300 != 0) || (value->f_304 != 0))
  {
    result2 = gen_callee_0036c8c4((word << 0x10) | 0x330e, word >> 0x10, value->f_300, value->f_304);
  }
  value->f_308 = result2;
  GT_STORE_P(frame.f_90 , (void *) gen_func_000b048c);
  GT_STORE_P(frame.f_60 , (void *) gen_func_000b048c);
  frame.f_5c = 0;
  frame.f_8c = 0;
  frame.f_88 = value2;
  frame.f_58 = value2;
  gen_callee_003acf28(&frame.f_50, value->f_2dc, value->f_2dc + (value->f_2e0 * 0x400), &frame.f_90);
  GT_STORE_P(frame.f_a0 , GT_LOAD_P(GenObj_rem_000adf60_ptr2, value->f_8));
  frame.f_84 = frame.f_50;
  frame.f_80 = frame.f_4c;
  frame.f_7c = frame.f_48;
  GT_STORE_P(frame.f_a8 , (void *) gen_func_000b0494);
  GT_STORE_P(frame.f_6c , (void *) gen_func_000b0494);
  frame.f_68 = 0;
  frame.f_a4 = 0;
  GT_STORE_P(frame.f_64 , GT_LOAD_P(GenObj_rem_000adf60_ptr2, frame.f_a0));
  gen_callee_003acff0(&frame.f_40, value->f_2dc, value->f_2dc + (value->f_2e0 * 0x400), &frame.f_a8);
  frame.f_b8 = value->f_c_u32;
  frame.f_9c = frame.f_40;
  GT_STORE_P(frame.f_c0 , (void *) gen_func_000b049c);
  GT_STORE_P(frame.f_78 , (void *) gen_func_000b049c);
  frame.f_98 = frame.f_3c;
  frame.f_94 = frame.f_38;
  frame.f_74 = 0;
  frame.f_bc = 0;
  frame.f_70 = frame.f_b8;
  gen_callee_003ad0b8(&frame.f_30, value->f_2dc, value->f_2dc + (value->f_2e0 * 0x400), &frame.f_c0);
  frame.f_b4 = frame.f_30;
  frame.f_b0 = frame.f_2c;
  frame.f_ac = frame.f_28;
  gen_callee_000b0100(((void *) value) + 0x310);
  value->f_32a = 0;
  result = gen_callee_000adc94(GT_LOAD_P(GenObj_rem_000adf60_ptr2, value->f_8), GT_LOAD_P(s32, object3->f_8));
  value->f_32a = result;
  return result;
}
