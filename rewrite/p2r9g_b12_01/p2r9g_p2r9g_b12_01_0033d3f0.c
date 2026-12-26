/* GT PSP EBOOT 0x0033d3f0 - leaf helper */
#include "p2r9g_b12_01.h"
void p2r9g_p2r9g_b12_01_0033d3f0(Arg0Object_66b80f *value, u32 value2, u32 value3, Arg3Object_57eefa *value4, s32 value5, u32 value6, u32 value7, u32 value8)
{
  LocalView_p2r9g_b12_01_0033d3f0_tmp *object_ptr;
  u32 offset;
  void *cursor;
  void *aux_ptr;
  u32 delta;
  u32 state;
  void *temp_ptr;
  u64 result;
  u64 call_result;
  (void) value3;
  (void) value6;
  if (((value5 == 0x20) && ((object_ptr = (void *) FUN_0033b098(((void *) value) + 0x8dc, value2, value7, value8), object_ptr != 0))) && (((u8) object_ptr->s8_4) != '\0'))
  {
    result = GT_LOAD_FN(Vcall_0033d3f0_1, GT_LOAD_P(Vtable_0033d3f0_obj1, ((LocalView_p2r9g_b12_01_0033d3f0_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_1c)(((LocalView_p2r9g_b12_01_0033d3f0_obj1 *) GT_LOAD_P(void, value->voidptr_b0)));
    object_ptr = (LocalView_p2r9g_b12_01_0033d3f0_tmp *) ((__INTPTR_TYPE__) ((s32) (((u64) result) >> 0x20)));
    offset = value4->u32_8 - ((s32) result);
    cursor = (LocalView_p2r9g_b12_01_0033d3f0_tmp *) ((__INTPTR_TYPE__) ((GT_LOAD_P(u8, value4->ptr_c) - ((u8 *) object_ptr)) - ((u32) (value4->u32_8 < offset))));
    delta = ((s32) ((__INTPTR_TYPE__) cursor)) >> 0x1f;
    offset = delta ^ offset;
    state = offset - delta;
    offset = (u32) (offset < state);
    temp_ptr = (void *) ((__INTPTR_TYPE__) (((delta ^ ((u32) ((__UINTPTR_TYPE__) cursor))) - delta) - offset));
    FUN_0033aa3c(value->u32_930, offset, state, temp_ptr);
    call_result = FUN_0033aa88(value->u32_930, 0x14);
    aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) (((u64) call_result) >> 0x20)));
    if ((temp_ptr <= aux_ptr) && ((aux_ptr != temp_ptr) || (state <= ((u32) call_result))))
    {
      offset = value4->u32_10 - ((s32) result);
      cursor = (void *) (GT_LOAD_P(void, value4->voidptr_18) + (s32) offset);
      object_ptr = (LocalView_p2r9g_b12_01_0033d3f0_tmp *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033d3f0_tmp, value4->ptr_1c)) + ((u32) (cursor < GT_LOAD_P(void, value4->voidptr_18)))) + ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033d3f0_tmp, value4->ptr_14)) - ((u8 *) object_ptr)) - ((u32) (value4->u32_10 < offset))));
      offset = -(((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x1f);
      cursor = (s32) offset + cursor;
      object_ptr = gt_ptr_from_u32(gt_u32_from_ptr((void *) object_ptr) + ((u32) (((u32) ((__UINTPTR_TYPE__) cursor)) < offset)));
      GT_STORE_P(value->voidptr_920 , (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) object_ptr)) * (-0x80000000)) | (((u32) ((__UINTPTR_TYPE__) cursor)) >> 1))));
      GT_STORE_P(value->voidptr_924 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 1)));
    }
  }
  return;
}
