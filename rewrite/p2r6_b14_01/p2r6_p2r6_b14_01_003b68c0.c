/* GT PSP EBOOT 0x003b68c0 - leaf helper */
#include "p2r6_b14_01.h"
void p2r6_p2r6_b14_01_003b68c0(Arg0Object_6a26b6 *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  Frame_003b68c0 frame;
  s32 state;
  LocalView_p2r6_b14_01_003b68c0_ptr *object_ptr;
  s32 offset;
  (void) value2;
  state = GT_LOAD_FN(Vcall_003b68c0_1, GT_LOAD_P(Vtable_003b68c0_obj1, ((LocalView_p2r6_b14_01_003b68c0_obj1 *) GT_LOAD_P(LocalView_p2r6_b14_01_003b68c0_ptr, value->ptr_c))->ptr_0)->ptr_8)(((LocalView_p2r6_b14_01_003b68c0_obj1 *) GT_LOAD_P(LocalView_p2r6_b14_01_003b68c0_ptr, value->ptr_c)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6);
  if (0 < state)
  {
    object_ptr = GT_LOAD_P(LocalView_p2r6_b14_01_003b68c0_ptr, value->ptr_c);
    offset = 0;
    while (1)
    {
      GT_LOAD_FN(Vcall_003b68c0_2, GT_LOAD_P(Vtable_003b68c0_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, offset, frame.slot_30);
      FUN_002f8c14(*((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((*((s16 *) (((frame.slot_30[0] * 0x30) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r6_b14_01_NestedView_003b68c0_1, value->ptr_8)->voidptr_30)) + 0x2c))) * 4) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r6_b14_01_NestedView_003b68c0_1, value->ptr_8)->voidptr_a4))))) + 0x20)), value3, frame.slot_28, 0, 1);
      if (state == (offset + 1))
        break;
      object_ptr = GT_LOAD_P(LocalView_p2r6_b14_01_003b68c0_ptr, value->ptr_c);
      offset = offset + 1;
    }

  }
  return;
}
