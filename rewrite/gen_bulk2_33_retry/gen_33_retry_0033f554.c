/* GT PSP EBOOT 0x0033f554 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_0033f554(GenObj_33_retry_arg0_9be09d *object, u16 value2, u16 value3)
{
  GenFrame_0033f554 frame;
  u8 result;
  frame.f_20[0] = 0;
  frame.f_20[1] = 0;
  frame.f_18 = 0;
  result = GT_LOAD_FN(GenVfn_0033f554_1, GT_LOAD_P(GenVt_0033f554_object, object->f_0)->f_a0)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  frame.f_20[0] = ((((u32) (((u32) ((((u32) frame.f_20[0]) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) result) & 255)) ^ 1;
  frame.f_18 = (((u32) ((u16) value3)) << 16) | ((u16) value2);
  frame.f_20[1] = 0xffffffff;
  gen_callee_f170b9_0033ea90(object, 0x4e2a, frame.f_20, 0xc, 1, 1, 0, 0);
  return;
}
