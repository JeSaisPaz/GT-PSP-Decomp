/* GT PSP EBOOT 0x00267920 - leaf helper */
#include "r5_up23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

s32 r5_up23_00267920(GenObj_up23_arg0_380e22 *source, void *input, s32 target)
{
  u8 *scan_ptr;
  u32 byte_position;
  s32 slot;
  if (target != 0)
  {
    byte_position = source->f_20_u32;
    slot = 0;
    do
    {
      scan_ptr = (void *) GT_LOAD_P(void, source->f_1c_ptr);
      if (byte_position < (*((u32 *) (scan_ptr + (-0xc)))))
      {
        if ((-1) < (*((s32 *) (scan_ptr + (-4)))))
        {
          callee_4a7591_00384ff8(((u8 *) source) + 0x1c);
          scan_ptr = (void *) GT_LOAD_P(void, source->f_1c_ptr);
        }
        *((u8 *) (scan_ptr + byte_position)) = *((u8 *) ((input) + slot));
      }
      else
      {
        callee_003ead1c(&source->f_1c, input, target);
      }
      slot = slot + 1;
      byte_position = source->f_20 + 1;
      source->f_20_u32 = byte_position;
    }
    while (target != slot);
  }
  return target;
}
