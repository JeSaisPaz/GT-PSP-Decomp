/* GT PSP EBOOT 0x001d1690 - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d1690(Arg0Object_89377c *object, Arg1Object_63d280 *object2, u32 value3)
{
  void *aux_ptr;
  LocalView_b07_proj_r2_01_001d1690_tmp2 *object_ptr;
  aux_ptr = (void *) GT_LOAD_FN(Vcall_001d1690_1, GT_LOAD_P(Vtable_001d1690_object, object->ptr_0)->ptr_24)(object, object2, gt_ptr_from_u32(value3));
  object_ptr = (void *) GT_LOAD_FN(Vcall_001d1690_2, GT_LOAD_P(Vtable_001d1690_object2, object2->ptr_0)->ptr_24)(object2);
  if (aux_ptr == object_ptr)
  {
    if (object->s32_18 != object2->s32_18)
    {
      return 0;
    }
    if (object->s32_1c != object2->s32_1c)
    {
      return 0;
    }
    aux_ptr = (void *) GT_LOAD_FN(Vcall_001d1690_2, GT_LOAD_P(Vtable_001d1690_object, object->ptr_0)->ptr_114)(object);
    object_ptr = (void *) GT_LOAD_FN(Vcall_001d1690_2, GT_LOAD_P(Vtable_001d1690_object2, object2->ptr_0)->ptr_114)(object2);
    if (aux_ptr == object_ptr)
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1690_tmp2, object->ptr_24);
      aux_ptr = 0;
      if ((object_ptr != 0) && ((aux_ptr = object_ptr, object_ptr->s32_4 == 0)))
      {
        aux_ptr = 0;
      }
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1690_tmp2, object2->ptr_24);
      if (object_ptr == 0)
      {
        object_ptr = 0;
      }
      else
        if (object_ptr->s32_4 == 0)
      {
        object_ptr = 0;
      }
      if (aux_ptr == object_ptr)
      {
        if (object->s32_28 != object2->s32_28)
        {
          return 0;
        }
        if (object->s32_2c != object2->s32_2c)
        {
          return 0;
        }
        if (object->s32_30 == object2->s32_30)
        {
          return 1;
        }
      }
    }
  }
  return 0;
}
