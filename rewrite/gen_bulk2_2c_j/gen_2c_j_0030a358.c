/* GT PSP EBOOT 0x0030a358 - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030a358(GenObj_2c_j_arg0_bc94d1 *object, s8 value2)
{
  u8 word;
  s32 state;
  gen_callee_00330888(((void *) object) + 4);
  state = object->f_a4;
  object->f_e9 = 1;
  if (state == 1)
  {
    state = gen_callee_00309d88(object);
    if (state == 0)
    {
      word = 0;
      goto label_1;
    }
    gen_callee_0030d434(object->f_38, object);
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0030a358_object, object->f_0);
  }
  else
  {
    if (state != 2)
    {
      if (state == 0)
      {
        gen_callee_00309f0c(object);
        object->f_a8 = 1;
        word = 1;
        GT_LOAD_FN(GenVfn_0030a358_1, GT_LOAD_P(GenVt_0030a358_object, object->f_0)->f_20)(object);
      }
      else
      {
        word = 0;
      }
      goto label_1;
    }
    state = gen_callee_00309d88(object);
    if (state == 0)
    {
      word = 0;
      goto label_1;
    }
    gen_callee_0030ccc4(object->f_38, object);
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0030a358_object, object->f_0);
  }
  word = 1;
  object->f_a8 = 1;
  GT_LOAD_FN(GenVfn_0030a358_1, GT_LOAD_P(GenVt_0030a358_object, object->f_0)->f_20)(object);
  gen_callee_0030a31c(object);
  label_1:
  gen_callee_00330b24(((void *) object) + 4);

  if (word && (value2 != '\0'))
  {
    GT_LOAD_FN(GenVfn_0030a358_1, GT_LOAD_P(GenVt_0030a358_object, object->f_0)->f_24)(object);
    return;
  }
  return;
}
