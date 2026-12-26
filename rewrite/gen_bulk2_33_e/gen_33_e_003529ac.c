/* GT PSP EBOOT 0x003529ac - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_003529ac(GenObj_33_e_arg0_3d9cf9 *value, s32 value2)
{
  u16 word;
  u32 word2;
  if (value2 != value->f_d10)
  {
    word = *((u16 *) (((void *) gen_arru16_0049166c) + (value2 * 2)));
    word2 = *((u32 *) (((void *) gen_arru32_0049165c) + (value2 * 4)));
    value->f_d10 = value2;
    value->f_d20 = word;
    value->f_d24 = word2;
    value->f_d22 = word;
  }
  return;
}
