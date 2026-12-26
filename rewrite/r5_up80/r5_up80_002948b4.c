/* GT PSP EBOOT 0x002948b4 - leaf helper */
#include "r5_up80.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up80_002948b4(GenObj_up80_arg0_added3 *source_object)
{
  GenFrame_002948b4 frame;
  s32 byte_position;
  GT_STORE_P(source_object->f_0 , gen_tbl_004b3108);
  callee_003816b0(source_object->f_14, source_object->f_18, frame.f_20);
  byte_position = source_object->f_14;
  if (byte_position != 0)
  {
    callee_8d52c2_00257c54(gt_ptr_from_u32((u32)byte_position), ((source_object->f_1c - byte_position) >> 2) << 2, 4);
  }
  callee_002740b0(source_object);
  return callee_5f5d22_00257c54(source_object, 0x24, 4);
}
