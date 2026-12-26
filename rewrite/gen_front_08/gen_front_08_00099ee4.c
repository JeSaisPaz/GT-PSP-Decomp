/* GT PSP EBOOT 0x00099ee4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00099ee4(GenObj_front_08_arg0_30c4fb *object, float *object2, float *object3)
{
  GenFrame_00099ee4 frame;
  s32 offset;
  float *handle;
  float *handle2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  handle2 = frame.f_54 + 3;
  handle = frame.f_54;
  GT_LOAD_FN(GenVfn_00099ee4_1, GT_LOAD_P(GenVt_00099ee4_object, object->f_0)->f_14)(object, frame.f_54 + 6);
  GT_LOAD_FN(GenVfn_00099ee4_1, GT_LOAD_P(GenVt_00099ee4_object, object->f_0)->f_10)(object, frame.f_60);
  frame.f_54[6] = GenNegF(frame.f_54[6]);
  frame.f_38 = GenNegF(frame.f_38);
  frame.f_34 = GenNegF(frame.f_34);
  gen_callee_d4ddad_00346a68(object2, object2, frame.f_60);
  gen_callee_ceaacf_00347aa8(frame.f_54 + 6, object2);
  GT_LOAD_FN(GenVfn_00099ee4_2, GT_LOAD_P(GenVt_00099ee4_object, object->f_0)->f_2c)(object, handle, handle2);
  offset = 0;
  fvalue3 = *object3;
  while (1)
  {
    fvalue2 = *handle;
    fvalue = *object2;
    offset = offset + 1;
    object2 = ((void *) object2) + 4;
    handle = ((void *) handle) + 4;
    object3 = ((void *) object3) + 4;
    if ((fvalue < GenSubF(fvalue2, fvalue3)) || ((fvalue2 = *handle2, handle2 = ((void *) handle2) + 4, GenAddF(fvalue3, fvalue2) < fvalue)))
      break;
    if (offset == 3)
    {
      return 1;
    }
    fvalue3 = *object3;
  }

  return 0;
}
