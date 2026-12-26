/* GT PSP EBOOT 0x00327490 - leaf helper */
#include "gen_bulk2_2c_q.h"

u32 gen_2c_q_00327490(s32 value)
{
  gen_callee_00330888(gen_arru8_00564cc8);
  gen_data_00564cf4 = gen_data_00564cf4 + value;
  return gen_callee_00330b24(gen_arru32_00564cc8);
}
