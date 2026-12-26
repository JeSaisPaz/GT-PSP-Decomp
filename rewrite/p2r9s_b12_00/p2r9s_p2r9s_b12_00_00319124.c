/* GT PSP EBOOT 0x00319124 - leaf helper */
#include "p2r9s_b12_00.h"
u32 p2r9s_p2r9s_b12_00_00319124(Arg0Object_ee3249 *value, u32 value2, u32 value3, u32 value4, FnPtr_00319124_object5 object5)
{
  s32 state;
  LocalView_p2r9s_b12_00_00319124_tmp2 *object_ptr;
  (void) value2;
  (void) value3;
  (void) value4;
  FUN_003304e0(((void *) value) + 4);
  state = FUN_00319080(value, 0, value3, value4);
  if ((-1) < state)
  {
    object_ptr = (LocalView_p2r9s_b12_00_00319124_tmp2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00319124_tmp2, value->ptr_2c)) + (state * 0x10));
    (*object5)(object_ptr->u32_8, object_ptr->u32_c);
  }
  FUN_0033057c(((void *) value) + 4);
  return (u8) ((-1) < state);
}
