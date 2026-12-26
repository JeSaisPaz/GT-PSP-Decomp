/* GT PSP EBOOT 0x00354d08 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00354d08(u32 value, u32 value2, s32 value3, s32 value4)
{
  gen_u16_00568f34 = (s16) value3;
  gen_u16_00568f36 = (s16) value4;
  gen_u16_00568eb4 = ((u16) (value3 + 0x3fU)) & 0xffc0;
  gen_u16_00568eac = (0x1000 - gen_u16_00568f34) * 8;
  gen_u16_00568eae = (0x1000 - gen_u16_00568f36) * 8;
  gen_data_00568e9c = value;
  gen_data_00568ea0 = value2;
  gen_u16_00568eb0 = gen_u16_00568f34;
  gen_u16_00568eb2 = gen_u16_00568f36;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (((value >> 0x18) << 0x10) | 0x9d000000) | ((value3 + 0x3fU) & 0x7c0);
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value & 0xffffff) | 0x9c000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[2] = (value2 & 3) | 0xd2000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[3] = 0x15000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[4] = ((((value4 - 1U) & 0x3ff) << 10) | 0x16000000) | ((value3 - 1U) & 0x3ff);
  gen_data_00568e6c = gen_data_00568e6c | 4;
  gen_data_00568f50 = gen_data_004b2200;
  gen_data_00568f60 = gen_data_004b2204;
  gen_data_00568f4c = gen_data_004b2200;
  gen_data_00568f54 = 0;
  gen_data_00568f58 = 0;
  gen_data_00568f5c = gen_data_004b2204;
  gen_u16_00568f30 = 0;
  gen_u16_00568f32 = 0;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 5);
  FUN_003549a0(gen_arru8_00568e00);
  return;
}
