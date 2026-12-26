/* GT PSP EBOOT 0x000ada90 - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_000ada90(Arg0Object_d27a85 *value)
{
  Frame_000ada90 frame;
  LocalView_g3_missing_000ada90_ptr *object_ptr;
  object_ptr = (void *) GT_LOAD_P(void, value->voidptr_330);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_000ada90_1, GT_LOAD_P(Vtable_000ada90_ptr, object_ptr->ptr_0)->ptr_2c)(object_ptr);
    value->u32_330 = 0;
  }
  FUN_000b00f8(((void *) value) + 0x310);
  GT_STORE_P(frame.slot_3c , (void *) ((GenCode ) ((__INTPTR_TYPE__) gt_u32_from_ptr((const void *) gen_func_000b0638))));
  frame.slot_38 = 0;
  frame.slot_34 = FUN_003acd40(value->s32_2dc, value->s32_2dc + (value->s32_2e0 * 0x400), &frame.slot_3c);
  frame.slot_40 = 0;
  frame.slot_20 = frame.slot_34;
  FUN_003acc78(GT_LOAD_P(void, value->voidptr_2e4), (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_2e4)) + (value->s32_2e8 * 4)), &frame.slot_40);
  value->u32_2ec = value->u32_2e4;
  FUN_00332018(GT_LOAD_P(u32, value->ptr_2f0), 0, ((value->s32_2f4 + 0x1fU) >> 5) << 2);
  value->u8_328 = 0;
  value->u32_8 = 0;
  value->u32_c = 0;
  return;
}
