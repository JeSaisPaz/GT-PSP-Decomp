/* GT PSP EBOOT 0x001b6a60 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b6a60(Arg0Object_dd21ba *object, Arg1Object_1ff3ae *value2)
{
  s32 state;
  if (value2 == 0)
  {
    return;
  }
  if (GT_LOAD_P(LocalView_p2_b06_01_NestedView_001b6a60_1, value2->ptr_14) == 0)
  {
    (void) state;
  }
  else
  {
    state = GT_LOAD_P(LocalView_p2_b06_01_NestedView_001b6a60_1, value2->ptr_14)->s32_14;
    if (state != 0)
    {
      GT_LOAD_FN(Vcall_001b6a60_1, GT_LOAD_P(Vtable_001b6a60_object, object->ptr_0)->ptr_150)(object, state);
    }
    (void) state;
  }
  GT_LOAD_FN(Vcall_001b6a60_2, GT_LOAD_P(Vtable_001b6a60_object, object->ptr_0)->ptr_160)(object, value2);
  return;
}
