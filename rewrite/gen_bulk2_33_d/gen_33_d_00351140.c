/* GT PSP EBOOT 0x00351140 - leaf helper */
#include "gen_bulk2_33_d.h"
#include "../include/gt_fpu.h"

void gen_33_d_00351140(s32 value, s32 value2, GenObj_33_d_arg2_dcc0bc *object3)
{
  u32 word;
  value = value * 0x28;
  if ((object3 != 0) && (value2 == 0xd))
  {
    object3->f_0 = gt_fpu_from_bits(*((u32 *) (((void *) gen_arru32_00567fd4) + value)));
    object3->f_4 = gt_fpu_from_bits(*((u32 *) (((void *) gen_arru32_00567fd8) + value)));
    object3->f_8 = gt_fpu_from_bits(*((u32 *) (((void *) gen_arru32_00567fdc) + value)));
    word = 0;
    if (gen_arru8_00567ff8[value] != '\0')
    {
      word = gt_fpu_bits(gen_data_004b21a0);
    }
    object3->f_c = gt_fpu_from_bits(word);
  }
  return;
}
