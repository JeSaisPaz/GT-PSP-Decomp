/* GT PSP EBOOT 0x002eb874 - leaf helper */
#include "p2r2_b11_00.h"
void gen_p2r2_b11_00_002eb874(s32 value, u32 value2, void *object3, u32 value4)
{
  s32 state;
  LocalView_p2r2_b11_00_002eb874_tmp2 *object_ptr;
  object_ptr = (LocalView_p2r2_b11_00_002eb874_tmp2 *) (GT_LOAD_P(void, gen_ptr_0053db6c) + (value * 0x38));
  state = object_ptr->s32_18;
  if (state == 1)
  {
    FUN_002eb484(object_ptr, value2, object3, value4);
  }
  else
    if ((1 < state) && (state == 2))
  {
    FUN_002eb714((void *) object_ptr, value2, object3);
  }
  return;
}
