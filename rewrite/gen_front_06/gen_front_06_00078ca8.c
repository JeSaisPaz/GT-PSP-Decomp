/* GT PSP EBOOT 0x00078ca8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00078ca8(GenObj_front_06_arg0_5f5451 *value, s32 value2, u32 *object3, void *value4)
{
  GenFrame_00078ca8 frame;
  s32 state;
  u32 result;
  s32 offset;
  gen_callee_a03b97_00398c58(frame.f_44, value->f_4);
  if (value2 < 1)
  {
    result = 1;
  }
  else
  {
    offset = 0;
    do
    {
      gen_callee_3429fc_00314a58(frame.f_50, frame.f_44);
      gen_callee_277c04_003156b8(frame.f_38, frame.f_50, value4, offset);
      gen_callee_c4ceee_00314a98(frame.f_50);
      offset = offset + 1;
      if (frame.f_38[0] == 0)
      {
        label_1:
        gen_callee_855777_00314a98(frame.f_38);

        result = 0;
        goto label_2;
      }
      result = *object3;
      object3 = ((void *) object3) + 4;
      state = gen_callee_0de396_00315e4c(gt_fpu_from_bits(result), frame.f_38);
      if (state == 0)
        goto label_1;
      gen_callee_c4ceee_00314a98(frame.f_38);
    }
    while (value2 != offset);
    result = 1;
  }
  label_2:
  gen_callee_855777_00314a98(frame.f_44);

  return result;
}
