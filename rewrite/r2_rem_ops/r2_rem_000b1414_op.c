/* GT PSP EBOOT 0x000b1414 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000b1414_op(s32 value, s32 value2)
{
  s32 state;
  u32 state2;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      state2 = gen_data_00571f48 + 1;
      gen_data_00571f4c = ((u32) (state2 < gen_data_00571f48)) + gen_data_00571f4c;
      GT_STORE_P(gen_ptr_004df034 , gen_tbl_004bf288);
      gen_data_00571f48 = state2;
      if ((((state2 == 1) && (gen_data_00571f4c == 0)) && (gen_u8_00571f50 == '\0')) && ((state = gen_callee_0036041c(gen_arrs8_00571f50), state != 0)))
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
        gen_callee_00373b1c(gen_func_000b0e94);
        return;
      }
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    GT_STORE_P(gen_ptr_004df034 , gen_tbl_004bf200);
  }
  return;
}
