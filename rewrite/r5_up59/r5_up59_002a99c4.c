/* GT PSP EBOOT 0x002a99c4 - leaf helper */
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

void r5_up59_002a99c4(GenObj_up59_arg0_3f1728 *source_object)
{
  u32 *data_ptr;
  s32 byte_position;
  byte_position = 0x800;
  data_ptr = (void *) source_object;
  do
  {
    *data_ptr = 0;
    callee_0026572c((u32 *) (((u8 *) data_ptr) + 8), gen_arrs32_004f2fdc);
    byte_position = byte_position + (-1);
    callee_00259438((u32 *) (((u8 *) data_ptr) + 12));
    data_ptr = (u32 *) (((u8 *) data_ptr) + 16);
  }
  while (byte_position != 0);
  source_object->f_8000 = 0;
  callee_3cc5fd_002a97a0(source_object);
  return;
}
