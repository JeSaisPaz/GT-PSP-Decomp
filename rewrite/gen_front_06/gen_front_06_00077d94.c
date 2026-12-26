/* GT PSP EBOOT 0x00077d94 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_06_00077d94(s32 value)
{
  return (u16) (*((u16 *) (((void *) gen_arru8_004def10) + (value * 2))) + gen_u16_004def36);
}
