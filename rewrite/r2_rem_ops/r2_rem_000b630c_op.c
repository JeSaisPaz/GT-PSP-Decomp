/* GT PSP EBOOT 0x000b630c - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000b630c_op(s32 value, s32 value2)
{
  s32 state;
  u32 state2;
  if ((value == 1) && (value2 == 0xffff))
  {
    state2 = gen_data_00571f48 + 1;
    gen_data_00571f4c = ((u32) (state2 < gen_data_00571f48)) + gen_data_00571f4c;
    gen_data_00571f48 = state2;
    if ((state2 == 1) && (((gen_data_00571f4c == 0) && (gen_u8_00571f50 == '\0')) && ((state = gen_callee_0036041c(gen_arrs8_00571f50), state != 0))))
    {
      GT_STORE_P(gen_ptr_00571f74 , gt_ptr_from_u32(0x1001));
      GT_STORE_P(gen_ptr_00571f68 , gen_arru8_00571f68);
      gen_data_00571f6c = 0;
      gen_data_00571f60 = 0;
      gen_data_00571f64 = 0;
      GT_STORE_P(gen_ptr_00571f70 , (GenObj_rem_000b42dc_ptr *) (void *) gen_arru8_00571f68);
      gen_data_00571f78 = 0;
      gen_data_00571f7c = 0;
      gen_data_00571f80 = 0;
      gen_data_00571f5c = 0;
      gen_callee_00360494(gen_arru8_00571f50);
      gen_callee2_00373b1c(gen_code_000b4234);
    }
    state2 = gen_data_00571f88 + 1;
    gen_data_00571f8c = ((u32) (state2 < gen_data_00571f88)) + gen_data_00571f8c;
    gen_data_00571f88 = state2;
    if ((state2 == 1) && (gen_data_00571f8c == 0))
    {
      gen_callee_003adf48();
      return;
    }
  }
  return;
}
