/* GT PSP EBOOT 0x0037fce8 - leaf helper */
#include "gen_bulk2_33_j.h"

s32 gen_33_j_0037fce8(u32 value)
{
  s32 offset;
  offset = -0x7fbdfeff;
  if ((gen_data_005700f8 == 0) && ((offset = gen_callee_00477048(gen_arru8_00570100, value, 0x20, 0, 0xac44), offset == 0)))
  {
    offset = 0;
    do
    {
      if (((gen_data_005700f8 != 0) && ((gen_callee_004770a8(gen_arru8_00570100, offset, 0x1000), gen_data_005700f8 != 0))) && ((gen_callee_004770c0(gen_arru8_00570100, offset, 0xf, 0x5fc0), gen_data_005700f8 != 0)))
      {
        gen_callee_00477050(gen_arru8_00570100, offset, 0, 0, 0, 0);
      }
      offset = offset + 1;
    }
    while (offset < 0x20);
    gen_data_005700f8 = 1;
    offset = 0;
  }
  return offset;
}
