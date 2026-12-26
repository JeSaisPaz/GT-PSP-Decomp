/* GT PSP EBOOT 0x00323ed8 - check that every required buffer pointer is initialized */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00323ed8(GenObj_2c_p_arg0_0d2fa6 *runtime_state)
{
  if (runtime_state->f_14 != 0 && runtime_state->f_34 != 0 && runtime_state->f_40 != 0 &&
      runtime_state->f_48 != 0 && runtime_state->f_50 != 0 && runtime_state->f_18 != 0 &&
      runtime_state->f_2c != 0 && runtime_state->f_10 != 0)
  {
    return 1;
  }
  return 0;
}
