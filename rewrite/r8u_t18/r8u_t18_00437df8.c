/* GT PSP EBOOT 0x00437df8 - leaf helper */
#include "r8u_t18.h"

void r8u_t18_00437df8(GenObj_t18_arg0_169334 *object)
{
  GenFrame_00437df8 frame;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004d1e80);
  gen_callee_004311dc(object->f_14, object->f_18, frame.f_20);
  offset = object->f_14;
  if (offset != 0)
  {
    gen_callee2_00331254(offset, ((object->f_1c - offset) >> 2) << 2, 4);
  }
  GT_STORE_P(object->f_0 , gen_tbl_004d1e30);
  gen_callee_002579ec(((void *) object) + 0xc);
  gen_callee_00257b5c(object);
  gen_callee_00331254(object, 0x20, 4);
  return;
}
