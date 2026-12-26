/* GT PSP EBOOT 0x000771f4 - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_000771f4(Arg0Object_5a9bd0 *object, u32 value2)
{
  LocalView_g3_missing_000771f4_ptr *object_ptr;
  u32 word;
  if (((s32) value2) < 0)
  {
    word = object->s32_24;
  }
  else
  {
    object_ptr = (LocalView_g3_missing_000771f4_ptr *) GT_LOAD_P(void, ((GT_PTR32(void) *) object)[(value2 * 0xe) + 0x18]);
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_000771f4_1, GT_LOAD_P(Vtable_000771f4_ptr, object_ptr->ptr_0)->ptr_d0)(object_ptr, gt_ptr_from_u32(value2));
    }
    object_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_000771f4_2, GT_LOAD_P(Vtable_000771f4_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, value2);
      FUN_0009e3ec(object->s32_0, value2);
    }
    ((u32 *) object)[(((s32) value2) >> 5) + 10] = ((u32 *) object)[(((s32) value2) >> 5) + 10] & (~(1 << (value2 & 0x1f)));
    word = (object->s32_24 & 0xc0000000U) | ((((object->s32_24 << 2) >> 2) - 1U) & 0x3fffffff);
    object->s32_24 = word;
  }
  if (((s32) (word << 2)) < 1)
  {
    FUN_000770dc(object);
    return;
  }
  return;
}
