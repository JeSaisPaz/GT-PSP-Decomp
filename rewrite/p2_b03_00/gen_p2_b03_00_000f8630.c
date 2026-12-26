/* GT PSP EBOOT 0x000f8630 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f8630(Arg0Object_b7a55b *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  s32 offset;
  LocalView_p2_b03_00_000f8630_ptr *object_ptr;
  object_ptr = GT_LOAD_P(void, value->voidptr_14);
  value->u32_10 = 0;
  value->u32_14 = 0;
  if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_000f8630_1, GT_LOAD_P(Vtable_000f8630_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_000f8630_1, GT_LOAD_P(Vtable_000f8630_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      return;
    }
  }
  return;
}
