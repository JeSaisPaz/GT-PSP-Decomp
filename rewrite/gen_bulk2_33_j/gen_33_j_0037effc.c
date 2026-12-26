/* GT PSP EBOOT 0x0037effc - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037effc(void)
{
  u32 word;
  word = 0x80440002;
  if (gen_data_0056ee4c == 1)
  {
    gen_callee_00476bb8(gen_data_005700d8);
    gen_callee_00476bb8(gen_data_005700ec);
    gen_callee_00476bb8(gen_data_005700f0);
    gen_callee_00476bb8(gen_data_005700f4);
    gen_data_005700e4 = 0;
    gen_data_0056ee4c = 0;
    gen_data_005700e0 = 0;
    word = 0;
  }
  return word;
}
