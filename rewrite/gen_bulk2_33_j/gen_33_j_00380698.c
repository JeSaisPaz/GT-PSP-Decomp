/* GT PSP EBOOT 0x00380698 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_00380698(void)
{
  u32 word;
  word = 0x80420100;
  if (gen_data_005700f8 == 1)
  {
    gen_data_005700f8 = 0;
    word = 0;
  }
  return word;
}
