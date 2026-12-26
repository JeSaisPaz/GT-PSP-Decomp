/* GT PSP EBOOT 0x00084578 - leaf helper */
#include "p3_alclean_01.h"
u32 p3al_p3_alclean_01_00084578(Arg0Object_07eb58 *value, s32 value2)
{
  u32 result;
  LocalView_p3_alclean_01_00084578_ptr *object_ptr;
  LocalView_p3_alclean_01_00084578_tmp2 *item_ptr;
  void *cursor;
  item_ptr = (LocalView_p3_alclean_01_00084578_tmp2 *) (((u8 *) (((void *) value) + (value->s32_48 * 0xc))) + 0x10);
  if ((-1) < value->s32_48)
  {
    cursor = GT_LOAD_P(void, item_ptr->voidptr_c);
    if ((value2 < ((((u8 *) GT_LOAD_P(void, item_ptr->voidptr_10)) - ((u8 *) cursor)) >> 3)) && ((object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((value2 * 8) + cursor)))), object_ptr != 0)))
    {
      result = GT_LOAD_FN(Vcall_00084578_1, GT_LOAD_P(Vtable_00084578_ptr, object_ptr->ptr_0)->ptr_38)(object_ptr, 0, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x48))), gt_ptr_from_u32(value2));
      return result;
    }
  }
  return 0;
}
