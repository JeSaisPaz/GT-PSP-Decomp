/* GT PSP EBOOT 0x0033f370 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_33_retry_0033f370(GenObj_33_retry_arg0_6847ba *object, s32 value2_word, s32 value3_word)
{
  s16 value2 = (s16) value2_word;
  s16 value3 = (s16) value3_word;
  GenFrame_0033f370 frame;
  u8 result;
  u32 result2;
  if ((value2 < 0x20) && ((-1) < value3))
  {
    frame.f_20[0] = 0;
    frame.f_20[1] = 0;
    frame.f_18 = 0;
    result = GT_LOAD_FN(GenVfn_0033f370_1, GT_LOAD_P(GenVt_0033f370_object, object->f_0)->f_a0)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
    frame.f_20[0] = ((((u32) (((u32) ((((u32) frame.f_20[0]) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) result) & 255)) ^ 1;
    frame.f_20[1] = 0xffffffff;
    frame.f_18 = (((u32) ((u16) value3)) << 16) | ((u16) value2);
    result2 = gen_callee_f170b9_0033ea90(object, 0x4e2b, frame.f_20, 0xc, 1, 1, 0, 0);
  }
  else
  {
    result2 = 0;
  }
  return result2;
}
