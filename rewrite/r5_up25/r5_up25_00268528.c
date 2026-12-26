/* GT PSP EBOOT 0x00268528 - leaf helper */
#include "r5_up25.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void *r5_up25_00268528(GenObj_up25_arg0_352c4b *source, s32 input, void *target, s32 payload)
{
  u8 *scan_ptr;
  scan_ptr = (void *) GT_LOAD_P(void, source->f_14_ptr);
  if ((*((u32 *) (scan_ptr + (-0xc)))) < ((u32) (input + payload)))
  {
    callee_00382674(&source->f_14, input + payload, 0);
    scan_ptr = (void *) GT_LOAD_P(void, source->f_14_ptr);
  }
  if ((-1) < (*((s32 *) (scan_ptr + (-4)))))
  {
    callee_00384ff8(&source->f_14);
    scan_ptr = (void *) GT_LOAD_P(void, source->f_14_ptr);
  }
  return callee_00375a88(scan_ptr + input, target, payload);
}
