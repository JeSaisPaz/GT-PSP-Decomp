/* GT PSP EBOOT 0x00354c9c - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00354c9c(u32 value, u32 value2, s32 value3, u16 value4)
{
  gen_u16_00568ed4 = ((u16) (value3 + 0x3fU)) & 0xffc0;
  gen_data_00568ec8 = gen_data_004b21fc;
  gen_u16_00568ed0 = (u16) value3;
  gen_data_00568ecc = 0;
  gen_data_00568eb8 = value;
  gen_data_00568ebc = value2;
  gen_u16_00568ed2 = value4;
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value & 0xffffff) | 0x9e000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (((value >> 0x18) << 0x10) | 0x9f000000) | ((value3 + 0x3fU) & 0x7c0);
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  FUN_00354b5c(gen_arru8_00568e00);
  return;
}
