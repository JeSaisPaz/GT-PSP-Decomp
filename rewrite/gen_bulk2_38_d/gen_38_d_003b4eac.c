/* GT PSP EBOOT 0x003b4eac - leaf helper */
#include "gen_bulk2_38_d.h"

u32 gen_38_d_003b4eac(GenObj_38_d_arg0_852c83 *value, u32 value2)
{
  u16 word;
  word = 0xffff;
  if (value2 < value->f_404)
  {
    word = *((u16 *) (((void *) (((void *) value) + (value2 * 4))) + 6));
  }
  return (u16) (word);
}
