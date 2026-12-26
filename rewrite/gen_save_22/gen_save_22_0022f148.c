/* GT PSP EBOOT 0x0022f148 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_save_22_0022f148(GenObj_save_22_arg0_d1aabd *value)
{
  return ((((value->f_1c / 1000) + (((u32) value->f_1a) * 1000)) + (((u32) value->f_19) * 60000)) + (((u32) value->f_18) * 3600000)) + (((u32) value->f_17) * 86400000);
}
