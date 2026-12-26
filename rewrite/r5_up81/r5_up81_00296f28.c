/* GT PSP EBOOT 0x00296f28 - leaf helper */
#include "r5_up81.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up81_00296f28(GenObj_up81_arg0_269a00 *source, s32 input)
{
  GenFrame_00296f28 frame;
  u32 scan_ptr;
  void *data_ptr;
  u32 byte_position;
  byte_position = 1;
  if (1 < (input + 1U))
  {
    for (byte_position = 2; byte_position < (input + 1U); byte_position = byte_position << 1)
    {
    }

  }
  callee_00272aa0(frame.f_20);
  data_ptr = GT_LOAD_P(void, source->f_18);
  scan_ptr = ((u32) (((s32) (((u8 *) data_ptr) - ((u8 *) GT_LOAD_P(void, source->f_14_ptr)))) >> 2));
  if (byte_position < (scan_ptr))
  {
    callee_34509d_00381798(&source->f_14, (void *) (((u8 *) GT_LOAD_P(void, source->f_14_ptr)) + (byte_position * 4)), data_ptr);
  }
  else
  {
    callee_80c1d1_00381f30(&source->f_14, data_ptr, byte_position - scan_ptr, frame.f_20);
  }
  return callee_3403e7_002579ec(frame.f_20);
}
