/* GT PSP EBOOT 0x00280048 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_00280048(GenObj_26_c_arg0_9132ca *value, u8 *object2, u32 value3, GenObj_26_c_arg3_08220e *object4)
{
  GenFrame_00280048 frame;
  u32 result;
  u32 word;
  u32 result2;
  u32 result3;
  s32 word2;
  GenObj_26_c_00280048_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_c_00280048_ptr, object4->f_0);
  result3 = value->f_18;
  word2 = value->f_1c;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad68c);
  }
  result = GT_LOAD_FN(GenVfn_00280048_1, GT_LOAD_P(GenVt_00280048_ptr, entry->f_0)->f_4c)(entry);
  word = result3 << (result & 0x1f);
  result2 = word;
  result3 = ((result3 >> 1) >> ((~result) & 0x1f)) | (word2 << (result & 0x1f));
  if ((result & 0x20) != 0)
  {
    result2 = 0;
    result3 = word;
  }
  gen_callee2_0027f160(frame.f_30, ((u64) (u32) (result3) << 32) | (u32) (result2));
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee2_002579ec(frame.f_30);
}
