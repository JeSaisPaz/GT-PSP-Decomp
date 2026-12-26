/* GT PSP EBOOT 0x0032f688 - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_0032f688(void)
{
  if (((s32) gen_data_00565208) < 1)
  {
    gen_data_00565204 = gen_callee_00477118();
    gen_data_00565208 = gen_callee_0032acac(gen_arru8_004b14dc, gt_u32_from_ptr((const void *)gen_func_0032f624), 0);
    gen_callee_00477130(gen_data_00565208);
    return;
  }
  return;
}
