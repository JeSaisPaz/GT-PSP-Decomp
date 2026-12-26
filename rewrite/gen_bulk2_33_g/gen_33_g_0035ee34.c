/* GT PSP EBOOT 0x0035ee34 - leaf helper */
#include "gen_bulk2_33_g.h"

u32 gen_33_g_0035ee34(GenObj_33_g_arg0_6a30c9 *object, u32 value2, u32 *object3, u32 value4, u32 value5, float fvalue6)
{
  (void) value4;
  GenFrame_0035ee34 frame;
  u8 word;
  frame.f_18 = 0x10;
  frame.f_20 = 0;
  frame.f_1c = 0;
  frame.f_14 = 0;
  GT_LOAD_FN(GenVfn_0035ee34_1, GT_LOAD_P(GenVt_0035ee34_object, object->f_0)->f_18)(object, value2, *object3, &frame.f_20, gt_ptr_from_u32(value5), fvalue6);
  word = (frame.f_1c & 6) == 6;
  if (word)
  {
    *object3 = frame.f_20;
  }
  return (u8) (word);
}
