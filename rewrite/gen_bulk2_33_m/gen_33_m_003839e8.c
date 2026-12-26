/* GT PSP EBOOT 0x003839e8 - leaf helper */
#include "gen_bulk2_33_m.h"

u32 gen_33_m_003839e8(GenObj_33_m_arg0_169334 *object)
{
  GenFrame_003839e8 frame;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004b49b8);
  gen_callee_003836e0(object->f_14, object->f_18, frame.f_20);
  offset = object->f_14;
  if (offset != 0)
  {
    gen_callee2_00257c54(offset, ((object->f_1c - offset) >> 2) << 2, 4);
  }
  gen_callee_002740b0(object);
  return gen_callee_00257c54(object, 0x20, 4);
}
