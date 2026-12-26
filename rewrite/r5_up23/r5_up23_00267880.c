/* GT PSP EBOOT 0x00267880 - leaf helper */
#include "r5_up23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void *r5_up23_00267880(GenObj_up23_arg0_fe7b6b *source, s32 input, void *target, s32 payload)
{
  u8 *scan_ptr;
  scan_ptr = (void *) GT_LOAD_P(void, source->f_1c_ptr);
  if ((*((u32 *) (scan_ptr + (-0xc)))) < ((u32) (input + payload)))
  {
    callee_00382674(&source->f_1c, input + payload, 0);
    scan_ptr = (void *) GT_LOAD_P(void, source->f_1c_ptr);
  }
  if ((-1) < (*((s32 *) (scan_ptr + (-4)))))
  {
    callee_960a21_00384ff8(&source->f_1c);
    scan_ptr = (void *) GT_LOAD_P(void, source->f_1c_ptr);
  }
  return callee_00375a88(scan_ptr + input, target, payload);
}
