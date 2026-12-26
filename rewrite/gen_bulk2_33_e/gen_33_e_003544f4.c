/* GT PSP EBOOT 0x003544f4 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_003544f4(u32 value, u32 value2, u32 value3)
{
  gen_data_00568f04 = (((value3 & 0xff) << 0x10) | ((value2 & 0xff) << 8)) | (value & 0xff);
  if (gen_data_00568ef8 == 0x30a)
  {
    gen_data_00568e6c = gen_data_00568e6c | 0x800;
  }
  return;
}
