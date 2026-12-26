/* GT PSP EBOOT 0x002c8d34 - leaf helper */
#include "r5u_core.h"

s32 r5u_core_002c8d34(u32 value, R5uObj_002c8d34_value2 *value2, u32 value3, u32 value4)
{
  (void) value;
  r5u_data_004fc408 = value3;
  return sceMpegAvcDecode(value2->f_b4, value2->f_bc, value2->f_d0, r5u_arru8_004fc408, value4);
}
