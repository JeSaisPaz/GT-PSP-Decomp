/* GT PSP EBOOT 0x000f86fc - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f86fc(Arg0Object_587f57 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  LocalView_p2_b03_00_000f86fc_ptr *object_ptr;
  s32 offset;
  LocalView_p2_b03_00_000f86fc_ptr2 *item_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f86fc_ptr, value->ptr_28);
  item_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
  object_ptr->u32_0 = 0;
  object_ptr->u32_4 = 0;
  if ((item_ptr != 0) && ((offset = item_ptr->s32_4, item_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_000f86fc_1, GT_LOAD_P(Vtable_000f86fc_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    offset = item_ptr->s32_8;
    item_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_000f86fc_1, GT_LOAD_P(Vtable_000f86fc_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      return;
    }
  }
  return;
}
