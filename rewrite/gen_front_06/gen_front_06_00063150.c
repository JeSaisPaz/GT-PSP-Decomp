/* GT PSP EBOOT 0x00063150 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00063150(s32 value, s32 value2, GenObj_front_06_arg2_c76783 *object3, GenObj_front_06_arg3_0e669a *object4, float *object5)
{
  GenFrame_00063150 frame;
  frame.f_40 = object3->f_0;
  frame.f_3c = object3->f_4;
  frame.f_38 = object3->f_8;
  frame.f_34 = 1.0f;
  gen_callee_868eeb_00346774(frame.f_30, (value + (value2 * 0x40)) + 0x4390, &frame.f_40);
  gen_callee_868eeb_00346774(&frame.f_40, (value + (value2 * 0x40)) + 0x4290, frame.f_30);
  if (object5 != 0)
  {
    *object5 = frame.f_38;
  }
  if (frame.f_38 < 0.0f)
  {
    object4->f_4 = 0.0f;
    object4->f_0 = 0.0f;
  }
  else
  {
    object4->f_0 = GenAddF(GenMulF(GenDivF(frame.f_40, frame.f_34), 0.5f), 0.5f);
    object4->f_4 = GenSubF(0.5f, GenMulF(GenDivF(frame.f_3c, frame.f_34), 0.5f));
  }
  return (u8) (frame.f_38 >= 0.0f);
}
