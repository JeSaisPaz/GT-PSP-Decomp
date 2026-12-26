/* GT PSP EBOOT 0x0005a5bc - leaf helper */
#include "p2r9s_b01_00.h"
s32 p2r9s_p2r9s_b01_00_0005a5bc(Arg0Object_573d82 *object, s32 value2)
{
  LocalView_p2r9s_b01_00_0005a5bc_tmp *object_ptr;
  s32 state;
  object_ptr = (LocalView_p2r9s_b01_00_0005a5bc_tmp *) ((((u8 *) GT_LOAD_P(LocalView_p2r9s_b01_00_0005a5bc_tmp, object->ptr_0)) + ((value2 * 0x50))) + 0x4120);
  state = -1;
  if (object_ptr->s8_18 == '\0')
  {
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_0005a5bc_2, GT_LOAD_P(LocalView_p2r9s_b01_00_0005a5bc_tmp, object->ptr_0)->ptr_3f50)->voidptr_0) + (object_ptr->s16_1e * 0x188);
    state = object_ptr->s32_2c;
    if (state == (-1))
    {
      state = object_ptr->s32_1c;
    }
  }
  return state;
}
