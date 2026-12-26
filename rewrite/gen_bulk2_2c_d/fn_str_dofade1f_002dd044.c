/* GT PSP EBOOT 0x002dd044 - leaf helper */
#include "gen_bulk2_2c_d.h"
#include "../include/gt_fpu.h"

void fn_str_dofade1f_002dd044(float fvalue, float value2, u32 value3)
{
  s32 state;
  float fvalue2;
  state = gen_callee_002d9cd4(value3, gen_str_0048d2f0);
  if (state != 0)
  {
    if ((gen_data_004b20b8 <= fvalue) || ((fvalue2 = gen_data_004b20bc, (gen_data_004b20bc <= fvalue) && ((fvalue2 = fvalue, gen_data_004b20b8 <= fvalue)))))
    {
      fvalue2 = gen_data_004b20b8;
    }
    gen_callee_002dceb0(value2, state, (s32) (fvalue2 * gen_data_004b20c0), 0);
  }
  return;
}
