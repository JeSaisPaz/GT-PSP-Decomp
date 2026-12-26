/* GT PSP EBOOT 0x00373f84 - leaf helper */
#include "p2r2_b13_01.h"
void *gen_p2r2_b13_01_00373f84(void *value, u16 value2, void *value3)
{
  Frame_00373f84 frame;
  s32 state;
  LocalView_p2r2_b13_01_00373f84_tmp2 *object_ptr;
  state = FUN_003745bc(value, value3, frame.slot_20);
  if (state != 0)
  {
    object_ptr = FUN_003744b0(value);
    if (object_ptr != 0)
    {
      object_ptr->u16_c = (u16) state;
      if ((frame.slot_20[0] & 8) != 0)
      {
        object_ptr->u16_c = ((u16) state) | 0x100;
      }
      GT_STORE_P(object_ptr->voidptr_20 , (void *) gen_func_003776f0);
      GT_STORE_P(object_ptr->voidptr_24 , (void *) gen_func_00377780);
      object_ptr->u16_e = value2;
      GT_STORE_P(object_ptr->voidptr_28 , (void *) gen_func_00377804);
      GT_STORE_P(object_ptr->voidptr_2c , (void *) gen_func_00377898);
      GT_STORE_P(object_ptr->ptr_1c , object_ptr);
      return object_ptr;
    }
  }
  return 0;
}
