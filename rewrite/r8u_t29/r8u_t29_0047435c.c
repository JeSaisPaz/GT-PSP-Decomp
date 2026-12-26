/* GT PSP EBOOT 0x0047435c - leaf helper */
#include "r8u_t29.h"

GenObj_t29_arg0_f76779 *r8u_t29_0047435c(GenObj_t29_arg0_f76779 *object, u32 value2, u32 value3)
{
  GenFrame_0047435c frame;
  s32 state;
  s32 *handle;
  handle = ((void *) object) + 0x24;
  state = gen_callee2_0035d534(handle);
  if (state == 0)
  {
    gen_callee_0035d5e0(handle, value2, value3, 0x1b4);
    state = gen_callee2_0035d534(handle);
    if (state != 0)
    {
      gen_callee_00472aa4(object);
      state = object->f_78;
      object->f_c = state;
      object->f_60 = object->f_30;
      object->f_64 = object->f_34;
      object->f_68 = object->f_38;
      object->f_6c = object->f_3c;
      object->f_70 = object->f_40;
      object->f_74 = object->f_44;
      object->f_2c = value3;
      object->f_81 = 0;
      object->f_82 = 0;
      object->f_4 = state;
      object->f_8 = state;
      object->f_14 = 0;
      object->f_10 = 0;
      object->f_18 = 0;
      object->f_48 = object->f_30;
      object->f_4c = object->f_34;
      object->f_50 = object->f_38;
      object->f_54 = object->f_3c;
      object->f_58 = object->f_40;
      object->f_5c = object->f_44;
      if ((((value3 & 2) == 0) || ((GT_LOAD_FN(GenVfn_0047435c_1, GT_LOAD_P(GenVt_0047435c_object, object->f_0)->f_10)(&frame.f_40, object, 0, 0, 2, value3), frame.f_40 != (-1)))) || (frame.f_3c != (-1)))
      {
        return object;
      }
      gen_callee_00474130(object);
    }
  }
  return 0;
}
