/* GT PSP EBOOT 0x002c92ec - leaf helper */
#include "r5_up111.h"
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

void r5_up111_002c92ec(GenObj_up111_arg0_dc5600 *source, s8 input)
{
  u8 *scan_ptr;
  u8 *byte_ptr;
  s32 byte_position;
  s32 byte_off;
  if (input == '\0')
  {
    if (0 < source->f_32c)
    {
      byte_position = 0;
      scan_ptr = ((u8 *) source) + 0x4a0;
      byte_off = 0;
      do
      {
        callee_a875ed_003304e0(scan_ptr);
        *(((u8 *) source) + byte_off + 0x50c) = 0;
        callee_bdf83c_0033057c(scan_ptr);
        byte_position = byte_position + 1;
        byte_off = byte_off + 0xf0;
        scan_ptr = scan_ptr + 0xf0;
      }
      while (byte_position < source->f_32c);
      byte_position = 0;
      if (0 < source->f_32c)
      {
        byte_ptr = ((u8 *) source) + 0x448;
        do
        {
          callee_00324c74(byte_ptr);
          byte_position = byte_position + 1;
          byte_ptr = byte_ptr + 0xf0;
        }
        while (byte_position < source->f_32c);
      }
    }
  }
  else
  {
    byte_position = 0;
    if (0 < source->f_32c)
    {
      byte_ptr = ((u8 *) source) + 0x4a0;
      byte_off = 0;
      do
      {
        callee_a875ed_003304e0(byte_ptr);
        *(((u8 *) source) + byte_off + 0x50c) = 1;
        callee_bdf83c_0033057c(byte_ptr);
        byte_position = byte_position + 1;
        byte_off = byte_off + 0xf0;
        byte_ptr = byte_ptr + 0xf0;
      }
      while (byte_position < source->f_32c);
    }
  }
  return;
}
