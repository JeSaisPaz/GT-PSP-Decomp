/* GT PSP EBOOT 0x002ee864 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002ee864(Arg0Object_046a44 *object)
{
  LocalView_p2_b11_00_002ee864_tmp *object_ptr;
  LocalView_p2_b11_00_002ee864_ptr *item_ptr;
  item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b11_00_002ee864_tmp, object->ptr_0)->voidptr_0);
  if (item_ptr == 0)
  {
    if (((s32 *) GT_LOAD_P(LocalView_p2_b11_00_002ee864_tmp, object->ptr_0))[1] == 0)
    {
      return;
    }
    FUN_00351098(0);
    object_ptr = GT_LOAD_P(LocalView_p2_b11_00_002ee864_tmp, object->ptr_0);
  }
  else
  {
    GT_LOAD_FN(Vcall_002ee864_1, GT_LOAD_P(Vtable_002ee864_ptr, item_ptr->ptr_0)->ptr_18)(item_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b11_00_002ee864_tmp, object->ptr_0);
  }
  item_ptr = GT_LOAD_P(LocalView_p2_b11_00_002ee864_ptr, object_ptr->ptr_4);
  if (item_ptr == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_002ee864_1, GT_LOAD_P(Vtable_002ee864_ptr, item_ptr->ptr_0)->ptr_1c)(item_ptr);
  return;
}
