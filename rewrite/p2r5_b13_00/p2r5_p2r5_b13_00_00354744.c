/* GT PSP EBOOT 0x00354744 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00354744(u32 value, u8 value2, u8 value3)
{
  gen_data_00568ef0 = value;
  gen_u8_00568ef4 = value2;
  gen_u8_00568ef5 = value3;
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (((((u32) value3) << 0x10) | 0xdb000000) | (((u32) value2) << 8)) | (value & 7);
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  return;
}
