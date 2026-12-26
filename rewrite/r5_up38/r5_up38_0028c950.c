/* GT PSP EBOOT 0x0028c950 - leaf helper */
#include "r5_up38.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up38_0028c950(GenObj_up38_arg0_2e882a *source_object)
{
  GenFrame_0028c950 frame;
  s32 byte_position;
  s32 slot;
  GT_STORE_P(source_object->f_0 , gen_tbl_004b2c98);
  callee_0028c888(source_object);
  callee_3403e7_002579ec(((void *) source_object) + 0x30);
  callee_00426e8c(source_object->f_24, source_object->f_28, frame.f_1f);
  byte_position = source_object->f_24;
  if (byte_position != 0)
  {
    callee_8d52c2_00257c54(byte_position, ((source_object->f_2c - byte_position) >> 2) << 2, 4);
  }
  callee_00426e8c(source_object->f_18, source_object->f_1c, &frame.f_20);
  slot = source_object->f_18;
  if (slot != 0)
  {
    callee_8d52c2_00257c54(slot, ((source_object->f_20 - slot) >> 2) << 2, 4);
  }
  if (source_object->f_14 != 0)
  {
    callee_00257930(GT_LOAD_P(void, source_object->f_14_ptr));
  }
  callee_002740b0(source_object);
  return callee_5f5d22_00257c54(source_object, 0x34, 4);
}
