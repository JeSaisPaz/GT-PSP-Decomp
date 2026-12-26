/* GT PSP EBOOT 0x002c5a8c - leaf helper */
#include "p3_alclean_05.h"
void *p3al_p3_alclean_05_002c5a8c(u32 value, Arg1Object_f02f38 *value2, s32 value3)
{
  u32 result;
  void *aux_ptr;
  LocalView_p3_alclean_05_002c5a8c_tmp3 *object_ptr;
  LocalView_p3_alclean_05_002c5a8c_tmp4 *item_ptr;
  object_ptr = GT_LOAD_P(LocalView_p3_alclean_05_002c5a8c_tmp3, value2->ptr_4);
  aux_ptr = 0;
  if (value3 < object_ptr->s32_18)
  {
    FUN_003304e0(gen_arru8_004fc150);
    aux_ptr = FUN_003277d8(gen_arru8_004fc178, 0);
    item_ptr = 0;
    if (aux_ptr != 0)
    {
      FUN_002c5208(aux_ptr);
      item_ptr = aux_ptr;
    }
    FUN_0033057c(gen_arru8_004fc150);
    item_ptr->u32_28 = value;
    result = FUN_002cf7f8(object_ptr, value3);
    aux_ptr = &item_ptr->u32_28;
    item_ptr->u32_30 = result;
    item_ptr->u32_4 = *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_30)) + ((result >> 0x18) * 4))))) + 0x10));
  }
  return aux_ptr;
}
