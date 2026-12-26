/* GT PSP EBOOT 0x00294b54 - leaf helper */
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

void r5_up80_00294b54(GenObj_up80_arg0_b9d104 *source_object, s32 source)
{
  GenFrame_00294b54 frame;
  s32 byte_position;
  s32 slot;
  slot = source * 4;
  callee_00272acc(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004b3108);
  source_object->f_14 = 0;
  source_object->f_18 = 0;
  source_object->f_1c = 0;
  byte_position = callee_5637a3_00257c20(slot, 4);
  source_object->f_1c = byte_position + slot;
  source_object->f_14 = byte_position;
  source_object->f_18 = byte_position;
  callee_d4a319_00272aa0(frame.f_2c);
  callee_00381af4(byte_position, source, frame.f_2c, frame.f_30);
  callee_3403e7_002579ec(frame.f_2c);
  source_object->f_18 = slot + source_object->f_14;
  source_object->f_20 = 0;
  return;
}
