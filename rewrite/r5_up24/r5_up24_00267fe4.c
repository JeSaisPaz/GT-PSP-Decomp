/* GT PSP EBOOT 0x00267fe4 - leaf helper */
#include "r5_up24.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

s32 r5_up24_00267fe4(GenObj_up24_arg0_8b5a07 *value, u32 value2)
{
  s32 word;
  word = value->f_14 + value2;
  if ((*((u32 *) (((void *) GT_LOAD_P(void, value->f_14_ptr)) + (-0xc)))) <= value2)
  {
    word = 0;
  }
  return word;
}
