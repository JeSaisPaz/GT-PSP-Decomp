/* GT PSP EBOOT 0x002c8e04 - leaf helper */
#include "r5_up110.h"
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

u32 r5_up110_002c8e04(GenObj_up110_arg0_176747 *source)
{
  s8 *data_ptr;
  s8 status;
  u8 *frame_ptr;
  s32 idx;
  s32 byte_position;
  if (source->f_304 == '\0')
  {
    return 0;
  }
  if (source->f_328 < 1)
  {
    byte_position = source->f_32c;
    label_1:
    if (byte_position < 1)
    {
      return 1;
    }

    idx = 0;
    status = ((u8) source->f_4e9);
    while (status != '\0')
    {
      idx = idx + 1;
      if (idx == byte_position)
      {
        return 1;
      }
      data_ptr = (void *) (&source->f_5d9);
      source = ((void *) source) + 0xf0;
      status = *data_ptr;
    }

  }
  else
  {
    byte_position = 0;
    status = ((u8) source->f_415);
    frame_ptr = (u8 *) source;
    while (status != '\0')
    {
      byte_position = byte_position + 1;
      if (source->f_328 == byte_position)
      {
        byte_position = source->f_32c;
        goto label_1;
      }
      data_ptr = (s8 *) (frame_ptr + 0x501);
      frame_ptr = frame_ptr + 0xec;
      status = *data_ptr;
    }

  }
  return 0;
}
