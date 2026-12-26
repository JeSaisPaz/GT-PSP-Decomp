/* GT PSP EBOOT 0x0037465c - leaf helper */
#include "p2_b13_01.h"
LocalView_p2_b13_01_0037465c_tmp3 *gen_p2_b13_01_0037465c(void *value, u32 value2, void *value3)
{
  Frame_0037465c frame;
  u32 state;
  s32 status;
  LocalView_p2_b13_01_0037465c_tmp3 *object_ptr;
  state = FUN_003745bc(value, value3, frame.slot_30);
  if ((state == 0) || ((object_ptr = FUN_003744b0(value), object_ptr == 0)))
  {
    object_ptr = 0;
  }
  else
  {
    status = FUN_003762c8(value, value2, frame.slot_30[0], 0x1b6);
    if (status < 0)
    {
      object_ptr->u16_c = 0;
      object_ptr = 0;
    }
    else
    {
      object_ptr->s16_e = (s16) status;
      GT_STORE_P(object_ptr->voidptr_20 , (void *) gen_func_003776f0);
      GT_STORE_P(object_ptr->voidptr_24 , (void *) gen_func_00377780);
      GT_STORE_P(object_ptr->voidptr_28 , (void *) gen_func_00377804);
      GT_STORE_P(object_ptr->voidptr_2c , (void *) gen_func_00377898);
      object_ptr->s16_c = (s16) state;
      GT_STORE_P(object_ptr->ptr_1c , object_ptr);
      if ((state & 0x100) != 0)
      {
        FUN_003749a4(value, object_ptr, 0, 2);
        return object_ptr;
      }
    }
  }
  return object_ptr;
}
