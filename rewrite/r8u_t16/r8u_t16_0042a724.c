/* GT PSP EBOOT 0x0042a724 - leaf helper */
#include "r8u_t16.h"

void r8u_t16_0042a724(u32 *object, u32 *object2, GenObj_t16_arg2_55f819 *object3)
{
  s32 state;
  u32 *cursor;
  while (1)
  {
    cursor = object;
    object = cursor + (-1);
    state = GT_LOAD_FN(GenVfn_0042a724_1, GT_LOAD_P(GenVt_0042a724_object3, object3->f_0)->f_8)(object3, object2, object);
    if (state == 0)
      break;
    if (cursor != object)
    {
      gen_callee_00257ad8(cursor, *object);
    }
  }

  if (cursor == object2)
  {
    return;
  }
  gen_callee_00257ad8(cursor, *object2);
  return;
}
