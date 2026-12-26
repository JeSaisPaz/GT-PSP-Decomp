/* GT PSP EBOOT 0x00353968 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00353968(float fvalue, s32 value2, u32 value3)
{
  s32 offset;
  float value_f;
  value2 = value2 + (-0x65);
  switch (value3)
  {
    case 6:
      FUN_003537f8(gen_arru8_00568e00, 0x87, value2, fvalue);
      return;

    case 7:
      if (fvalue == gen_fdata_004b21c4)
    {
      gen_arru8_00568fc1[value2 * 0x28] = 0;
    }
    else
    {
      gen_arru8_00568fc1[value2 * 0x28] = 1;
      value_f = FUN_00354178(fvalue);
      FUN_dc24_003537f8(value_f, gen_arru8_00568e00, 0x8b, value2);
    }
      gen_data_00568e6c = gen_data_00568e6c | 0x400;
      return;

    case 8:
      offset = 0x7b;
      break;

    case 9:
      offset = 0x7c;
      break;

    case 10:
      offset = 0x7d;
      break;

    default:
      return;

  }

  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (((value2 * 3) + offset) * 0x1000000) | (gt_fpu_bits(fvalue) >> 8);
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  return;
}
