/* GT PSP EBOOT 0x002dc994 - leaf helper */
#include "p2r5_b11_00.h"
void fn_sgxsnd_002dc994(u32 value, u32 value2, u32 value3)
{
  void *cursor;
  cursor = fn_sgxsnd_002d9cd4(value, gen_str_0048d1b4);
  if (cursor != 0)
  {
    if (value2 < 8)
    {
      *((u32 *) (((value2 * 4) + cursor) + 0xb0)) = value3;
    }
    else
      if ((gen_data_004dbb3c & 1) != 0)
    {
      fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cfe4, 0x86f, gen_str_0048d1bc, value2);
    }
  }
  return;
}
