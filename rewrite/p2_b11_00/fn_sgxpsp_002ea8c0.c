/* GT PSP EBOOT 0x002ea8c0 - leaf helper */
#include "p2_b11_00.h"
void fn_sgxpsp_002ea8c0(u32 value, s32 value2)
{
  s32 state;
  (void) value;
  if ((((-1) < value2) && ((state = sceIoClose_00476840(value2), state < 0))) && ((gen_data_004dbb3c & 1) != 0))
  {
    fn_str_s_s_d_s_8548_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0xc0c, gen_str_0048e4f8, value2, state);
  }
  return;
}
