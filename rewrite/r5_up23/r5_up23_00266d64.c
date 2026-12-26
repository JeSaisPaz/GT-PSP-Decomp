/* GT PSP EBOOT 0x00266d64 - leaf helper */
#include "r5_up23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

s32 r5_up23_00266d64(GenObj_up23_arg0_7ae45c *source, u32 input)
{
  s32 flags;
  flags = source->f_1c + input;
  if ((*((u32 *) (((void *) GT_LOAD_P(void, source->f_1c_ptr)) + (-0xc)))) <= input)
  {
    flags = 0;
  }
  return flags;
}
