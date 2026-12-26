/* GT PSP EBOOT 0x00314b98 - leaf helper */
#include "gen_bulk2_2c_l.h"

s32 gen_2c_l_00314b98(s32 value, s32 value2)
{
  s32 number;
  number = 0;
  while (value != value2)
  {
    number = ((number * 10) + *((s8 *) gt_ptr_from_u32((u32) value))) - '0';
    value = value + 1;
  }
  return number;
}
