/* GT PSP EBOOT 0x003f4e6c - leaf helper */
#include "p2r6_b15_01.h"
void p2r6_p2r6_b15_01_003f4e6c(Arg0Object_da04da *object, Arg1Object_cd58b9 *object2)
{
  s32 state;
  LocalView_p2r6_b15_01_003f4e6c_tmp2 *object_ptr;
  LocalView_p2r6_b15_01_003f4e6c_tmp2 *item_ptr;
  s32 status;
  item_ptr = GT_LOAD_P(LocalView_p2r6_b15_01_003f4e6c_tmp2, object2->ptr_0);
  status = object2->s32_4;
  do
  {
    object_ptr = (LocalView_p2r6_b15_01_003f4e6c_tmp2 *) GT_LOAD_P(void, ((GT_PTR32(void) *) object)[-2]);
    state = object_ptr->s32_134;
    if (item_ptr->s32_134 < state)
    {
      object->s32_4 = ((u32 *) object)[-1];
    }
    else
    {
      if (state < item_ptr->s32_134)
      {
        object->s32_4 = status;
        return;
      }
      if ((s32) ((u32 *) object)[-1] <= status)
      {
        GT_STORE_P(object->ptr_0 , item_ptr);
        object->s32_4 = status;
        return;
      }
      object->s32_4 = ((u32 *) object)[-1];
    }
    GT_STORE_P(object->ptr_0 , object_ptr);
    object = ((void *) object) + (-8);
  }
  while (1);
}
