/* GT PSP EBOOT 0x002f4500 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f4500(GenObj_2c_g_arg0_83a970 *value, s32 value2, u32 value3, u32 value4, s32 value5)
{
  s32 state;
  s32 *handle;
  (void) value3;
  (void) value4;
  if ((((s32) value2) < ((s32) gen_data_0054325c)) || (((s32) gen_data_00543260) < ((s32) value2)))
  {
    return;
  }
  handle = GT_LOAD_P(void, value->f_38) + (value2 * 0x30);
  if (value5 != 0)
  {
    state = (*handle) << 0x16;
    if (value5 == 1)
    {
      if (state < 0)
      {
        return;
      }
    }
    else
      if ((value5 == 2) && ((-1) < state))
    {
      return;
    }
  }
  gen_callee_002f44b0(handle, 0, value->f_94, 0);
  return;
}
