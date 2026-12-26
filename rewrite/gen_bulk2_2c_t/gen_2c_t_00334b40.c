/* GT PSP EBOOT 0x00334b40 - leaf helper */
#include "gen_bulk2_2c_t.h"

u32 gen_2c_t_00334b40(u32 value, u32 *object2, u32 *object3)
{
  s32 state;
  *object2 = 0;
  *object3 = 0;
  state = gen_callee_00334a84(gt_ptr_from_u32(value), object2);
  if ((state != 0) && ((state = gen_callee2_00334a14(value), state != (-1))))
  {
    if (state == 0x2c)
    {
      state = gen_callee_00334a84(gt_ptr_from_u32(value), object3);
      if (state == 0)
      {
        return 0xe;
      }
    }
    else
    {
      *object3 = *object2;
      gen_callee2_003348fc(value, object3);
    }
    state = gen_callee2_00334a14(value);
    if ((state != (-1)) && (state == 0x7d))
    {
      return 5;
    }
  }
  return 0xe;
}
