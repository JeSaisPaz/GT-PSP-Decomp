/* GT PSP EBOOT 0x003b7144 - leaf helper */
#include "gen_bulk2_38_d.h"

s32 gen_38_d_003b7144(GenObj_38_d_arg0_7855e2 *value)
{
  value = ((void *) (((void *) value) + (value->f_30 * 0xc))) + (-8);
  return (value->f_10 - value->f_c) >> 5;
}
