/* GT PSP EBOOT 0x002d7bd4 - leaf helper */
#include "p2r5_b11_00.h"
void fn_sgxres_002d7bd4(u32 value, u32 value2, u16 value3)
{
  void *cursor;
  cursor = fn_sgxres_002d7278(value, gen_str_0048ce18);
  if (cursor != 0)
  {
    if (value2 < 4)
    {
      *((u16 *) (((value2 * 2) + cursor) + 0x19c)) = value3;
    }
    else
      if ((gen_data_004dbb3c & 1) != 0)
    {
      fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cd44, 0x255, gen_str_0048ce20, value2);
    }
  }
  return;
}
