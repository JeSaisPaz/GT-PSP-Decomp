/* GT PSP EBOOT 0x002b9034 - leaf helper */
#include "r5u_core.h"

void r5u_core_002b9034(R5uObj_002b9034_object *object)
{
  s32 state;
  state = r5u_callee_0032a6dc();
  object->f_10 = state;
  GT_LOAD_FN(R5uVfn_002b9034_1, GT_LOAD_P(R5uVt_002b9034_object, object->f_0)->f_2c)(object);
  state = GT_LOAD_FN(R5uVfn_002b9034_2, GT_LOAD_P(R5uVt_002b9034_object, object->f_0)->f_8)(object);
  if (state == 0)
  {
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R5uVt_002b9034_object, object->f_0);
  }
  else
  {
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R5uVt_002b9034_object, object->f_0);
    while (1)
    {
      GT_LOAD_FN(R5uVfn_002b9034_1, GT_LOAD_P(R5uVt_002b9034_object, object->f_0)->f_34)(object);
      GT_LOAD_FN(R5uVfn_002b9034_1, GT_LOAD_P(R5uVt_002b9034_object, object->f_0)->f_38)(object);
      state = GT_LOAD_FN(R5uVfn_002b9034_2, GT_LOAD_P(R5uVt_002b9034_object, object->f_0)->f_8)(object);
      if (state == 0)
        break;
      GT_LOAD_FN(R5uVfn_002b9034_1, GT_LOAD_P(R5uVt_002b9034_object, object->f_0)->f_3c)(object);
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R5uVt_002b9034_object, object->f_0);
    }

    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R5uVt_002b9034_object, object->f_0);
  }
  GT_LOAD_FN(R5uVfn_002b9034_1, GT_LOAD_P(R5uVt_002b9034_object, object->f_0)->f_30)(object);
  object->f_10 = -1;
  return;
}
