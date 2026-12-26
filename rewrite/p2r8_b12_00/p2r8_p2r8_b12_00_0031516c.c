/* GT PSP EBOOT 0x0031516c - leaf helper */
#include "p2r8_b12_00.h"
void *p2r8_p2r8_b12_00_0031516c(u32 *object, s8 *object2, s8 *object3)
{
  Frame_0031516c frame;
  LocalView_p2r8_b12_00_0031516c_tmp *object_ptr;
  s32 state;
  s8 *aux_ptr;
  s8 *temp_ptr;
  FUN_00315154(frame.slot_30, *object);
  object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031516c_tmp, frame.slot_24);
  do
  {
    if (frame.slot_28 == 0)
    {
      return 0;
    }
    temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(frame.slot_24 , object_ptr);
    if (object3 == 0)
    {
      state = FUN_192f_00331fd8(object2, temp_ptr);
      if (state == 0)
      {
        return object_ptr;
      }
    }
    else
    {
      if (object3 == object2)
      {
        return object_ptr;
      }
      aux_ptr = object2;
      if ((*object2) == (*temp_ptr))
      {
        do
        {
          aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
          temp_ptr = (void *) (((u8 *) temp_ptr) + 1);
          if (object3 == aux_ptr)
          {
            return object_ptr;
          }
        }
        while ((*temp_ptr) == (*aux_ptr));
      }
    }
    FUN_00314cec(frame.slot_30);
    object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031516c_tmp, frame.slot_24);
  }
  while (1);
}
