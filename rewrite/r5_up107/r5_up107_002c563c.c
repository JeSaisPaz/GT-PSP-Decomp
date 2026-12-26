/* GT PSP EBOOT 0x002c563c - leaf helper */
#include "r5_up107.h"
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

void r5_up107_002c563c(u32 source, u32 input, GenObj_up107_arg2_9eba0d *source_object, s32 target, s32 payload, s32 owner)
{
  GenFrame_002c563c frame;
  s32 status;
  s32 outcome;
  u32 flags;
  void *data_ptr;
  s32 byte_position;
  if (0 < target)
  {
    byte_position = 0;
    data_ptr = GT_LOAD_P(void, source_object->f_0);
    while (1)
    {
      status = callee_002d84e0(input, data_ptr, &frame.f_40, &frame.f_3c, frame.f_38);
      source_object = ((void *) source_object) + 4;
      outcome = byte_position + owner;
      byte_position = byte_position + 1;
      if (status != 0)
      {
        flags = 0x20000;
        if ((frame.f_40 != 0) && ((flags = 0x10000, frame.f_40 != 2)))
        {
          flags = 0;
        }
        callee_002cf72c(source, data_ptr, outcome, (((payload << 0x18) | flags) | (frame.f_3c << 8)) | frame.f_38[0]);
      }
      if (target == byte_position)
        break;
      data_ptr = GT_LOAD_P(void, source_object->f_0);
    }

  }
  return;
}
