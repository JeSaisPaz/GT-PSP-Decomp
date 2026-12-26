/* GT PSP EBOOT 0x002cc058 - leaf helper */
#include "r5_up112.h"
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

void r5_up112_002cc058(GenObj_up112_arg0_8f1087 *source)
{
  s32 byte_position;
  callee_00330888(((void *) source) + 4);
  byte_position = source->f_60;
  if (byte_position != 0)
  {
    source->f_60 = byte_position + 1;
  }
  callee_00330b24(((void *) source) + 4);
  if (byte_position < 2)
  {
    callee_002bbab8(source, 0, 0, 0, 0, 0, 0.0f);
    return;
  }
  if ((byte_position != 0) && (4 < (byte_position + 1)))
  {
    callee_002bbb14(source);
    return;
  }
  return;
}
