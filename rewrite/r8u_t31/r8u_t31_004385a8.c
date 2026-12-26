/* GT PSP EBOOT 0x004385a8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t31_004385a8(s32 value, u32 value2)
{
  u32 word;
  word = 0;
  if (value2 < 4)
  {
    word = *((u32 *) R8U_P(R8U_P(((value2 * 4) + value) + 0xc)));
  }
  return word;
}
