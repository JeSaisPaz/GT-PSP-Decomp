/* GT PSP EBOOT 0x003510e0 - leaf helper */
#include "gen_bulk2_33_d.h"

u32 gen_33_d_003510e0(s32 value)
{
  gen_data_00568e60 = gen_data_00568e60 - ((value + 3U) & 0xfffffffc);
  return gen_data_00568e60;
}
