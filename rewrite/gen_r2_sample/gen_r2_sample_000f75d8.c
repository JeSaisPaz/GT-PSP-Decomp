/* GT PSP EBOOT 0x000f75d8 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_r2_sample_arg0_5f8e73 *gen_r2_sample_000f75d8(GenObj_r2_sample_arg0_5f8e73 *object, GenObj_r2_sample_arg1_31e67e *object2, GenObj_r2_sample_arg2_0e669a *object3)
{
  GenFrame_000f75d8 frame;
  if (object2->f_4 == 0)
  {
    if (object2->f_0 == 0)
    {
      object->f_0 = 0;
      object->f_4 = 0;
      object->f_8 = 0;
    }
    else
    {
      frame.f_1c = object3->f_4;
      frame.f_20 = object3->f_0;
      gen_callee_00100a8c(object, object2->f_0, &frame.f_20);
    }
  }
  else
  {
    frame.f_14 = object3->f_4;
    frame.f_18 = object3->f_0;
    gen_callee_000fe884(object, object2->f_4, &frame.f_18);
  }
  return object;
}
