/* GT PSP EBOOT 0x003543fc - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_003543fc(u32 value, u32 value2, u32 value3)
{
  gen_data_00568f08 = (((value3 & 0xff) << 0x10) | ((value2 & 0xff) << 8)) | (value & 0xff);
  if (gen_data_00568efc == 0x30a)
  {
    gen_data_00568e6c = gen_data_00568e6c | 0x800;
  }
  return;
}
