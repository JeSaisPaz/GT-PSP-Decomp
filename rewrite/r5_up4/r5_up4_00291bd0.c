/* GT PSP EBOOT 0x00291bd0 - leaf helper */
#include "r5_up4.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r5_up4_00291bd0(GenObj_up4_arg0_b39130 *value)
{
  return (u8) (value->f_14 != '\0');
}
