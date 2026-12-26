/* GT PSP EBOOT 0x002de1e8 - leaf helper */
#include "p2_b11_00.h"
void fn_sgxsnd_002de1e8(u32 value, s32 value2, s32 value3)
{
  if ((((value < 0x20) && ((-1) < value2)) && (((s32) value2) <= ((s32) (gen_data_0053c69c + (-1))))) && ((((-1) < value3) && (((s32) value3) <= ((s32) (gen_data_0053c69c + (-1))))) && (value2 <= value3)))
  {
    gen_arru8_0053c7ac[value * 2] = value3;
    gen_arru8_0053c7a8[value * 2] = value2;
  }
  else
    if ((gen_data_004dbb3c & 1) != 0)
  {
    fn_str_s_s_d_s_ef5f_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cfe4, 0xc8d, gen_str_0048d3e0, value, value2, value3);
  }
  return;
}
