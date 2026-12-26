/* GT PSP EBOOT 0x00271bdc - leaf helper */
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

void r5_up44_00271bdc(GenObj_up44_arg0_7ffe04 *source_object, void *source)
{
  GenFrame_00271bdc frame;
  s32 byte_position;
  source_object->f_0 = 0;
  source_object->f_4 = 0;
  source_object->f_8 = 0;
  byte_position = callee_5637a3_00257c20(4, 4);
  source_object->f_8 = byte_position + 4;
  source_object->f_0 = byte_position;
  source_object->f_4 = byte_position;
  callee_002656e4(frame.f_2c);
  callee_004211d0(byte_position, 1, frame.f_2c, frame.f_30);
  callee_00265d68(frame.f_2c);
  source_object->f_4 = source_object->f_0 + 4;
  callee_7587a7_0026623c(GT_LOAD_P(void, source_object->f_0_ptr), source);
  return;
}
