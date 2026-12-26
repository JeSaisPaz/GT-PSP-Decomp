/* GT PSP EBOOT 0x0031fda8 - leaf helper */
#include "gen_bulk2_2c_o.h"

u32 gen_2c_o_0031fda8(GenObj_2c_o_arg0_644ee0 *value, u32 value2, u32 value3, s32 value4)
{
  s32 state;
  u32 word;
  gen_callee2_003304e0(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value))))))))))))) + 4);
  if (value->f_38 == 0)
  {
    word = 0;
    goto label_1;
  }
  if (value4 <= value->f_44)
  {
    if (value->f_44 != value4)
    {
      word = 0;
      goto label_1;
    }
    word = 0;
    if (value3 <= value->f_40)
      goto label_1;
  }
  word = 1;
  state = gen_callee_0031ffa0(value2, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x38))));
  if (state == 0)
  {
    word = 0;
  }
  label_1:
  gen_callee3_0033057c(((void *) value) + 4);

  return word;
}
