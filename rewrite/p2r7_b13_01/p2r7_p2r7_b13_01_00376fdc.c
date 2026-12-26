/* GT PSP EBOOT 0x00376fdc - leaf helper */
#include "p2r7_b13_01.h"
void p2r7_p2r7_b13_01_00376fdc(Arg0Object_a56d1e *value)
{
  LocalView_p2r7_b13_01_00376fdc_ptr *object_ptr;
  s32 offset;
  s32 delta;
  LocalView_p2r7_b13_01_00376fdc_ptr2 *item_ptr;
  void *aux_ptr;
  if (value == 0)
  {
    value = FUN_003756c4();
  }
  item_ptr = GT_LOAD_P(LocalView_p2r7_b13_01_00376fdc_ptr2, value->ptr_148);
  if (item_ptr == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_3c);
  }
  else
  {
    delta = item_ptr->s32_4;
    while (1)
    {
      if ((-1) < (delta + (-1)))
      {
        object_ptr = (LocalView_p2r7_b13_01_00376fdc_ptr *) (((u8 *) (((void *) item_ptr) + (delta * 4))) + 4);
        offset = 0;
        aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
        while (1)
        {
          offset = offset + 1;
          object_ptr = ((void *) object_ptr) + (-4);
          ((FnPtr_00376fdc_ptr3_0) aux_ptr)();
          if (delta == offset)
            break;
          aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
        }

      }
      item_ptr = GT_LOAD_P(LocalView_p2r7_b13_01_00376fdc_ptr2, item_ptr->ptr_0);
      if (item_ptr == 0)
        break;
      delta = item_ptr->s32_4;
    }

    aux_ptr = GT_LOAD_P(void, value->voidptr_3c);
  }
  if (aux_ptr == 0)
  {
    return;
  }
  ((FnPtr_00376fdc_ptr3_1) aux_ptr)(value);
  return;
}
