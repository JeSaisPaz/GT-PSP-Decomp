/* GT PSP EBOOT 0x000830c0 - leaf helper */
#include "p3_alclean_01.h"
u32 p3al_p3_alclean_01_000830c0(Arg0Object_04994d *value, s32 value2)
{
  u32 result;
  LocalView_p3_alclean_01_000830c0_ptr *object_ptr;
  LocalView_p3_alclean_01_000830c0_tmp2 *item_ptr;
  void *cursor;
  item_ptr = (LocalView_p3_alclean_01_000830c0_tmp2 *) (((u8 *) (((void *) value) + (value->s32_54 * 0xc))) + 0x20);
  if ((-1) < value->s32_54)
  {
    cursor = GT_LOAD_P(void, item_ptr->voidptr_8);
    if ((value2 < ((((u8 *) GT_LOAD_P(void, item_ptr->voidptr_c)) - ((u8 *) cursor)) >> 3)) && ((object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((value2 * 8) + cursor)))), object_ptr != 0)))
    {
      result = GT_LOAD_FN(Vcall_000830c0_1, GT_LOAD_P(Vtable_000830c0_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 0, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x54))), gt_ptr_from_u32(value2));
      return result;
    }
  }
  return 0;
}
