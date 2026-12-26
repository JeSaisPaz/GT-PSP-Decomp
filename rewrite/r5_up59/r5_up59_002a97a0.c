/* GT PSP EBOOT 0x002a97a0 - leaf helper */
#include "r5_up59.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up59_002a97a0(u32 *source_object)
{
  GenFrame_002a97a0 frame;
  u32 *data_ptr;
  GenObj_up59_002a97a0_ptr2 *node;
  s32 byte_position;
  byte_position = 0;
  node = (void *) source_object;
  do
  {
    node->f_0 = 0;
    data_ptr = (u32 *) (((u8 *) source_object) + 12);
    node->f_4 = 0;
    callee_7587a7_0026623c((u32 *) (((u8 *) source_object) + 8), gen_arrs32_004f2fdc);
    callee_84ef44_00259414(frame.f_40, gen_arrs32_004f2ed8);
    byte_position = byte_position + 1;
    node = ((void *) node) + 0x10;
    source_object = (u32 *) (((u8 *) source_object) + 16);
    if (data_ptr != frame.f_40)
    {
      callee_421647_00257ad8(data_ptr, frame.f_40[0]);
    }
    callee_3403e7_002579ec(frame.f_40);
  }
  while (byte_position != 0x800);
  return;
}
