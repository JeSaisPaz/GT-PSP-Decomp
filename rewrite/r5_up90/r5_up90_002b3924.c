/* GT PSP EBOOT 0x002b3924 - leaf helper */
#include "r5_up90.h"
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

void r5_up90_002b3924(GenObj_up90_arg0_888fa2 *source)
{
  void *data_ptr;
  s32 byte_position;
  byte_position = 0;
  data_ptr = source;
  do
  {
    byte_position = byte_position + 1;
    callee_00332018(data_ptr, 0, 0xa4);
    data_ptr = (void *) (((u8 *) data_ptr) + 0xa4);
  }
  while (byte_position != 0x20);
  source->f_1480 = 0;
  return;
}
