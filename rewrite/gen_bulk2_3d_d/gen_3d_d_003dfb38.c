/* GT PSP EBOOT 0x003dfb38 - leaf helper */
#include "gen_bulk2_3d_d.h"

u32 gen_3d_d_003dfb38(GenObj_3d_d_arg0_3d338c *value, s32 value2)
{
  s32 *handle;
  s32 *handle2;
  u32 state;
  GenObj_3d_d_003dfb38_tmp2 *entry;
  u32 word;
  u32 state2;
  gen_callee_003304e0(((void *) value) + 0xc);
  entry = GT_LOAD_P(GenObj_3d_d_003dfb38_tmp2, value->f_4);
  state2 = 0;
  if (entry != 0)
  {
    word = ~(value2 - 1U);
    do
    {
      handle = (void *) (((void *) entry) + 0x14);
      handle2 = (void *) (((void *) entry) + 0x18);
      entry = GT_LOAD_P(GenObj_3d_d_003dfb38_tmp2, entry->f_8);
      state = ((*handle2) - ((((value2 - 1U) + (*handle)) & word) - (*handle))) & word;
      if (state2 < state)
      {
        state2 = state;
      }
    }
    while (entry != 0);
  }
  gen_callee_0033057c(((void *) value) + 0xc);
  return state2;
}
