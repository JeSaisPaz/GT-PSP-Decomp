/* GT PSP EBOOT 0x00067444 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00067444(GenObj_front_06_arg0_2111a3 *value, u32 value2)
{
  if ((((s32) value2) < 0) || (0xd < ((s32) value2)))
  {
    return 0;
  }
  return ((*((s32 *) (((void *) (((void *) GT_LOAD_P(void, value->f_4)) + ((((s32) value2) >> 5) * 4))) + 0x32c))) >> (value2 & 0x1f)) & 1;
}
