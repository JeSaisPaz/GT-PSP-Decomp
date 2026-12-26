/* GT PSP EBOOT 0x0005be4c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005be4c(GenObj_front_04_arg0_09d94e *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  s32 state;
  s32 offset;
  u32 word;
  offset = GT_LOAD_P(GenObj_front_04_GenObjNest_0005be4c_1, object->f_0)->f_5ac;
  if (value2 == '\0')
  {
    gen_callee_8ec3f4_000d2e58(offset);
    while (state = gen_callee_747747_000d5e58(gt_ptr_from_u32(offset)), state == 0)
    {
      state = gen_callee_fe5f67_00316844();
      if (state != 0)
        goto label_1;
      gen_callee_1bd57e_0032a2b8(10000);
    }

    state = gen_callee_d7981b_000d38ec(offset, offset + 4, 0);
    word = 0;
    if (state != 0)
    {
      while (state = gen_callee_50281c_0005abdc(object), state == 0)
      {
        gen_callee_1bd57e_0032a2b8(16000);
      }

      word = 1;
    }
  }
  else
  {
    label_1:
    word = 0;

  }
  gen_callee_566fac_000d7974(offset);
  GT_LOAD_P(GenObj_front_04_GenObjNest_0005be4c_1, object->f_0)->f_3fdb = 0;
  return word;
}
