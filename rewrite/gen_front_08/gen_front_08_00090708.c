/* GT PSP EBOOT 0x00090708 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00090708(GenObj_front_08_arg0_df1a4e *value, GenObj_front_08_arg1_79bd69 *object2)
{
  s32 state;
  object2->f_0 = 0x2f;
  object2->f_1 = 2;
  state = value->f_54 + 1;
  value->f_54 = state;
  if (state < 300)
  {
    object2->f_8 = 0x400;
    return 1;
  }
  if (599 < state)
  {
    if (state < 900)
    {
      object2->f_c = 0x800;
      return 1;
    }
    if (0x4af < state)
    {
      value->f_54_u32 = 0;
      return 1;
    }
  }
  object2->f_a = 0x1000;
  return 1;
}
