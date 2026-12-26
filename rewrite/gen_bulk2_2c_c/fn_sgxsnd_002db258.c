/* GT PSP EBOOT 0x002db258 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_sgxsnd_002db258(u32 value, u32 value2, u32 value3)
{
  void *handle;
  u32 result;
  handle = gen_callee_002d7e98(value, value2, 0);
  if (handle == 0)
  {
    if ((gen_data_004dbb3c & 1) == 0)
    {
      result = 0xfffffffe;
    }
    else
    {
      gen_callee_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cfe4, 0x453, gen_str_0048d080, value, value2);
      result = 0xfffffffe;
    }
  }
  else
  {
    result = gen_callee_002daba0(0, value, value2, 0, value3, 0);
  }
  return result;
}
