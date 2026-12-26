/* GT PSP EBOOT 0x00438584 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00438584(s32 value, u32 value2, u32 value3)
{
  if (value2 < 4)
  {
    *((u32 *) R8U_P(R8U_P(((value2 * 4) + value) + 0xc))) = value3;
  }
  return;
}
