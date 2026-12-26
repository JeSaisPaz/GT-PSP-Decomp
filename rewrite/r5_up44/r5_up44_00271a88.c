/* GT PSP EBOOT 0x00271a88 - leaf helper */
#include "r5_up44.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up44_00271a88(GenObj_up44_arg0_20387f *source_object)
{
  GenFrame_00271a88 frame;
  s32 byte_position;
  callee_00420f04(source_object->f_0, source_object->f_4, frame.f_20);
  byte_position = source_object->f_0;
  if (byte_position != 0)
  {
    callee_8d52c2_00257c54(byte_position, ((source_object->f_8 - byte_position) >> 2) << 2, 4);
  }
  return;
}
