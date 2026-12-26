/* GT PSP EBOOT 0x00327f20 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_00327f20(Arg0Object_5c127f *value, Arg1Object_eed26d *value2)
{
  void *aux_ptr;
  LocalView_p2_b12_00_00327f20_tmp2 *object_ptr;
  LocalView_p2_b12_00_00327f20_tmp3 *item_ptr;
  item_ptr = (void *) GT_LOAD_P(Arg1Object_eed26d, value->ptr_38);
  if (item_ptr == 0)
  {
    object_ptr = 0;
  }
  else
  {
    aux_ptr = GT_LOAD_P(void, item_ptr->voidptr_4);
    object_ptr = (void *) item_ptr;
    if (((void *) value2) < ((void *) item_ptr))
    {
      object_ptr = 0;
    }
    else
    {
      while (1)
      {
        item_ptr = aux_ptr;
        if ((item_ptr == 0) || (((void *) value2) < ((void *) item_ptr)))
          break;
        aux_ptr = GT_LOAD_P(void, item_ptr->voidptr_4);
        object_ptr = (void *) item_ptr;
      }

    }
  }
  GT_STORE_P(value2->ptr_4 , item_ptr);
  if (object_ptr == 0)
  {
    GT_STORE_P(value->ptr_38 , value2);
  }
  else
  {
    GT_STORE_P(object_ptr->ptr_4 , value2);
    value2 = FUN_00327ee0(value, object_ptr, value2);
  }
  if (value2 == 0)
  {
    return;
  }
  FUN_b23f_00327ee0(value, value2, item_ptr);
  return;
}
