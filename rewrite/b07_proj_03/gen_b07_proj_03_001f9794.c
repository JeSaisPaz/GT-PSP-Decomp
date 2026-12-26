/* GT PSP EBOOT 0x001f9794 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f9794(Arg0Object_d6516f *object)
{
  LocalView_b07_proj_03_001f9794_ptr *object_ptr;
  LocalView_b07_proj_03_001f9794_ptr2 *item_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004cbd88);
  object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f9794_ptr, object->ptr_10);
  if (object_ptr != (((void *) object) + 8))
  {
    item_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f9794_ptr2, object_ptr->ptr_14);
    while (1)
    {
      if (item_ptr != 0)
      {
        GT_LOAD_FN(Vcall_001f9794_1, GT_LOAD_P(Vtable_001f9794_ptr2, item_ptr->ptr_0)->ptr_4)(item_ptr);
      }
      object_ptr = FUN_91c7_0035b100(object_ptr);
      if ((((void *) object) + 8) == object_ptr)
        break;
      item_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f9794_ptr2, object_ptr->ptr_14);
    }

  }
  FUN_003f513c(((void *) object) + 4, object->u32_c);
  FUN_00360654(object);
  return;
}
