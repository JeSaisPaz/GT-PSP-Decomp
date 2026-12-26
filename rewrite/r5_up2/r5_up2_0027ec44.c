/* GT PSP EBOOT 0x0027ec44 - leaf helper */
#include "r5_up2.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r5_up2_0027ec44(GenObj_up2_arg0_71c0b7 *value)
{
  return (u8) ((value->f_18 != 0) || (value->f_1c != 0));
}
