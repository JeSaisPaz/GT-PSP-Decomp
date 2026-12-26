/* GT PSP EBOOT 0x001b6928 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b6928(Arg0Object_f631d1 *value, Arg1Object_83867a *object2, u32 value3, u32 value4)
{
  s32 word;
  LocalView_p2_b06_01_001b6928_ptr *object_ptr;
  LocalView_p2_b06_01_001b6928_tmp2 *item_ptr;
  GT_LOAD_FN(Vcall_001b6928_1, GT_LOAD_P(Vtable_001b6928_object2, object2->ptr_0)->ptr_8)(object2, value, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
  item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b6928_tmp2, value->ptr_44);
  if (item_ptr != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b6928_ptr, item_ptr->ptr_c);
    while (1)
    {
      if (object_ptr == 0)
      {
        item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b6928_tmp2, item_ptr->ptr_18);
      }
      else
      {
        (void) word;
        while (1)
        {
          GT_LOAD_FN(Vcall_001b6928_1, GT_LOAD_P(Vtable_001b6928_ptr, object_ptr->ptr_0)->ptr_134)(object_ptr, object2, 0, 0);
          object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b6928_ptr, object_ptr->ptr_54);
          if (object_ptr == 0)
            break;
          (void) word;
        }

        item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b6928_tmp2, item_ptr->ptr_18);
      }
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b6928_ptr, item_ptr->ptr_c);
    }

  }
  return;
}
