/* GT PSP EBOOT 0x0032bbec - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032bbec(GenObj_2c_r_arg0_d03d33 *value, u32 value2, s32 value3, s32 value4)
{
  s32 state;
  if ((-1) < value->f_c)
  {
    if ((0 < value3) && (value4 != 0))
    {
      state = gen_callee_00476e90(*((u32 *) (((void *) value) + 0xc)), gt_ptr_from_u32(value2), value3, gt_ptr_from_u32(value4));
      if (state < 0)
      {
        return 0;
      }
      return 1;
    }
    state = gen_callee_00476eb0(value->f_c, value2);
    if ((-1) < state)
    {
      return 1;
    }
  }
  return 0;
}
