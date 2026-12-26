/* GT PSP EBOOT 0x0026d61c - leaf helper */
#include "r5_up40.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up40_0026d61c(GenObj_up40_arg0_28c364 *source_object)
{
  GenFrame_0026d61c frame;
  s32 byte_position;
  GT_STORE_P(source_object->f_0 , gen_tbl_004c9748);
  callee_004209f8(source_object->f_18, source_object->f_1c, frame.f_20);
  byte_position = source_object->f_18;
  if (byte_position != 0)
  {
    callee_8d52c2_00257c54(gt_ptr_from_u32((u32)byte_position), source_object->f_20 - byte_position, 4);
  }
  callee_3403e7_002579ec(((void *) source_object) + 0x14);
  callee_cf9bd4_002740b0(source_object);
  return callee_5f5d22_00257c54(source_object, 0x24, 4);
}
