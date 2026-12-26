/* GT PSP EBOOT 0x002a7548 - leaf helper */
#include "r5_up57.h"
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

s32 r5_up57_002a7548(GenObj_up57_arg0_c58012 *source_object)
{
  u8 *scan_ptr;
  s32 flags;
  u32 byte_position;
  scan_ptr = (void *) GT_LOAD_P(void, source_object->f_0_ptr);
  flags = -1;
  byte_position = source_object->f_4;
  if (byte_position < (*((u32 *) (scan_ptr + (-0xc)))))
  {
    source_object->f_4 = byte_position + 1;
    if ((-1) < (*((s32 *) (scan_ptr + (-4)))))
    {
      callee_00384ff8(source_object);
      scan_ptr = (void *) GT_LOAD_P(void, source_object->f_0_ptr);
    }
    flags = (s32) (*((s8 *) (scan_ptr + byte_position)));
  }
  return flags;
}
