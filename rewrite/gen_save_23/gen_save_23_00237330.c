/* GT PSP EBOOT 0x00237330 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00237330(GenObj_save_23_arg0_3bbd2b *value, s32 value2, u32 value3, u32 *object4, u32 *object5)
{
  GenFrame_00237330 frame;
  u32 word;
  void *handle;
  if (value2 == 0)
  {
    gen_callee_eedbb6_00272aac(frame.f_2c, gen_arrs32_004f2ed8);
    if ((((void *) value) + 0x30) != frame.f_2c)
    {
      gen_callee_421647_00257ad8(((void *) value) + 0x30, frame.f_2c[0]);
    }
    gen_callee_3403e7_002579ec(frame.f_2c);
    gen_callee_eedbb6_00272aac(&frame.f_30, gen_arrs32_004f2ed8);
    if ((((void *) value) + 0x34) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(((void *) value) + 0x34, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
    word = 1;
  }
  else
  {
    handle = GT_LOAD_P(void, value->f_18);
    word = 0;
    if (handle != 0)
    {
      if ((((void *) value) + 0x30) != object4)
      {
        gen_callee_421647_00257ad8(((void *) value) + 0x30, *object4);
      }
      if ((((void *) value) + 0x34) != object5)
      {
        gen_callee_421647_00257ad8(((void *) value) + 0x34, *object5);
      }
      gen_callee_72bec1_002b8bb4(handle, value2, value3);
      word = 1;
    }
  }
  return word;
}
