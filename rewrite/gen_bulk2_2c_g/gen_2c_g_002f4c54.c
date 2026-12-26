/* GT PSP EBOOT 0x002f4c54 - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f4c54(GenObj_2c_g_arg0_a939a4 *value, u32 value2)
{
  void *cursor;
  u32 *handle;
  u32 word;
  u32 *handle2;
  cursor = GT_LOAD_P(void, value->f_54);
  if (cursor == 0)
  {
    word = 0;
  }
  else
  {
    handle2 = cursor + (((u32) value->f_2a) * 4);
    handle = gen_callee_0043c938(cursor, handle2, value2);
    if (handle2 == handle)
    {
      word = 0;
    }
    else
    {
      word = *handle;
    }
  }
  return word;
}
