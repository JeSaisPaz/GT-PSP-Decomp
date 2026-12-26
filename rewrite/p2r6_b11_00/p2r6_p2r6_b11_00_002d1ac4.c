/* GT PSP EBOOT 0x002d1ac4 - leaf helper */
#include "p2r6_b11_00.h"
void p2r6_p2r6_b11_00_002d1ac4(Arg0Object_02e6cb *object, s32 value2)
{
  s32 state;
  LocalView_p2r6_b11_00_002d1ac4_ptr *object_ptr;
  s32 result;
  object_ptr = (LocalView_p2r6_b11_00_002d1ac4_ptr *) GT_LOAD_P(void, ((GT_PTR32(void) *) object)[(value2 * 4) + 1]);
  state = object_ptr->s32_0;
  if (state < 0)
  {
    return;
  }
  result = fn_sgxsnd_002db258(state, 0, 1);
  object_ptr->s32_4 = result;
  GT_LOAD_FN(Vcall_002d1ac4_1, GT_LOAD_P(Vtable_002d1ac4_object, object->ptr_0)->ptr_20)(object, value2);
  return;
}
