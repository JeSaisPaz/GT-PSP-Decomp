/* GT PSP EBOOT 0x0033cf28 - leaf helper */
#include "p2_b12_01.h"
u32 gen_p2_b12_01_0033cf28(Arg0Object_bc9956 *value, u32 value2)
{
  LocalView_p2_b12_01_0033cf28_ptr *object_ptr;
  LocalView_p2_b12_01_0033cf28_tmp *item_ptr;
  u64 result;
  result = GT_LOAD_FN(Vcall_0033cf28_1, GT_LOAD_P(Vtable_0033cf28_obj1, ((LocalView_p2_b12_01_0033cf28_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_3c)(((LocalView_p2_b12_01_0033cf28_obj1 *) GT_LOAD_P(void, value->voidptr_b0)), gt_ptr_from_u32(value2));
  object_ptr = FUN_0033b360(((void *) value) + 0x8dc);
  if (object_ptr != 0)
  {
    item_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033cf28_tmp, object_ptr->ptr_0);
    while (1)
    {
      if (item_ptr->s32_38 == ((s32) result))
      {
        if (item_ptr->s32_3c == ((s32) (((u64) result) >> 0x20)))
        {
          FUN_0033a7fc(value2, item_ptr);
          return 1;
        }
        object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033cf28_ptr, object_ptr->ptr_8);
      }
      else
      {
        object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033cf28_ptr, object_ptr->ptr_8);
      }
      if (object_ptr == 0)
        break;
      item_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033cf28_tmp, object_ptr->ptr_0);
    }

  }
  return 0;
}
