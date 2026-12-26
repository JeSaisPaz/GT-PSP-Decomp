/* GT PSP EBOOT 0x001b94dc - leaf helper */
#include "p2r9s_b06_00.h"
void *p2r9s_p2r9s_b06_00_001b94dc(Arg0Object_65abc9 *object)
{
  LocalView_p2r9s_b06_00_001b94dc_tmp *object_ptr;
  LocalView_p2r9s_b06_00_001b94dc_ptr *item_ptr;
  object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001b94dc_1, GT_LOAD_P(Vtable_001b94dc_object, object->ptr_0)->ptr_184)(object));
  if (object_ptr != 0)
  {
    return 0;
  }
  item_ptr = (void *) (&object->ptr_40);
  if ((GT_LOAD_P(Arg0Object_65abc9, object->ptr_40) == 0) || (GT_LOAD_P(Arg0Object_65abc9, object->ptr_40)->s32_4 == 0))
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001b94dc_2, GT_LOAD_P(Vtable_001b94dc_object, object->ptr_0)->ptr_180)(object));
    if (object_ptr == 0)
    {
      if (object->s32_4c == 0)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001b94dc_tmp, item_ptr->ptr_0);
        goto label_1;
      }
      object_ptr = (LocalView_p2r9s_b06_00_001b94dc_tmp *) ((__INTPTR_TYPE__) p2r9s_p2r9s_b06_00_001b94dc((Arg0Object_65abc9 *) ((__INTPTR_TYPE__) object->s32_4c)));
      if (object_ptr != 0)
      {
        FUN_00257a08(object_ptr);
      }
      if (GT_LOAD_P(Arg0Object_65abc9, object->ptr_40) == 0)
      {
        GT_STORE_P(object->ptr_40 , (void *) object_ptr);
      }
      else
      {
        FUN_1eba_00257930(GT_LOAD_P(void, object->voidptr_40));
        GT_STORE_P(object->ptr_40 , (void *) object_ptr);
      }
    }
    else
    {
      if (object == 0)
      {
        object_ptr = (LocalView_p2r9s_b06_00_001b94dc_tmp *) ((__INTPTR_TYPE__) (-0x50500000));
      }
      else
      {
        FUN_00257a08(object);
        object_ptr = (void *) GT_LOAD_P(Arg0Object_65abc9, object->ptr_40);
      }
      if (object_ptr == 0)
      {
        GT_STORE_P(object->ptr_40 , (void *) object);
      }
      else
      {
        FUN_1eba_00257930(GT_LOAD_P(void, object->voidptr_40));
        GT_STORE_P(object->ptr_40 , (void *) object);
      }
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001b94dc_tmp, item_ptr->ptr_0);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001b94dc_tmp, item_ptr->ptr_0);
  }
  label_1:
  if ((object_ptr == 0) || (object_ptr->s32_4 == 0))
  {
    return 0;
  }

  return object_ptr;
}
