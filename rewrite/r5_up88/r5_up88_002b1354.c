/* GT PSP EBOOT 0x002b1354 - leaf helper */
#include "r5_up88.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

u32 r5_up88_002b1354(GenObj_up88_arg0_d8b388 *source_object)
{
  GenFrame_002b1354 frame;
  s32 byte_position;
  u32 *data_ptr;
  GT_STORE_P(source_object->f_0 , gen_tbl_004d1798);
  data_ptr = (void *) (((u8 *) GT_LOAD_P(void, source_object->f_2c)) + (-0xc));
  if (data_ptr != gen_arru32_00570fd0)
  {
    byte_position = callee_0035c804((void *) (((u8 *) GT_LOAD_P(void, source_object->f_2c)) + (-4)), 0xffffffff);
    if (byte_position < 1)
    {
      callee_0038142c(data_ptr, frame.f_2e);
    }
  }
  data_ptr = (void *) (((u8 *) GT_LOAD_P(void, source_object->f_28)) + (-0xc));
  if (data_ptr != gen_arru32_00570fd0)
  {
    byte_position = callee_0035c804((void *) (((u8 *) GT_LOAD_P(void, source_object->f_28)) + (-4)), 0xffffffff);
    if (byte_position < 1)
    {
      callee_0038142c(data_ptr, &frame.f_2f);
    }
  }
  callee_00427f24(source_object->f_1c, source_object->f_20, &frame.f_30);
  byte_position = source_object->f_1c;
  if (byte_position != 0)
  {
    callee_8d52c2_00257c54(byte_position, ((source_object->f_24 - byte_position) >> 2) << 2, 4);
  }
  callee_00257b5c(source_object);
  return callee_5f5d22_00257c54(source_object, 0x3c, 4);
}
