/* GT PSP EBOOT 0x002bd788 - leaf helper */
#include "r5_up115.h"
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

u32 r5_up115_002bd788(u32 source, GenObj_up115_arg1_80885a *source_object)
{
  GenFrame_002bd788 frame;
  s32 status;
  u32 outcome;
  GenObj_up115_002bd788_tmp3 *node;
  s32 byte_position;
  (void) source;
  node = (GenObj_up115_002bd788_tmp3 *) ((u8 *) source_object + source_object->f_0);
  if (source_object->f_2 != 0)
  {
    byte_position = 0;
    do
    {
      callee_002be6a4(frame.f_30, node);
      status = callee_002be690(frame.f_30);
      byte_position = byte_position + 1;
      if (status == 0x4e414d45)
      {
        callee_002be730(frame.f_2c, frame.f_30, 0);
        status = callee_d8ce37_002be864(frame.f_2c);
        if ((-1) < status)
        {
          outcome = callee_188c70_002be900(frame.f_2c);
          callee_002be6dc(frame.f_2c);
          callee_002be6b4(frame.f_30);
          return outcome;
        }
        callee_002be6dc(frame.f_2c);
      }
      node = (GenObj_up115_002bd788_tmp3 *) ((u8 *) node + node->f_6);
      callee_002be6b4(frame.f_30);
    }
    while (byte_position < ((s32) ((u32) source_object->f_2)));
  }
  return 0;
}
