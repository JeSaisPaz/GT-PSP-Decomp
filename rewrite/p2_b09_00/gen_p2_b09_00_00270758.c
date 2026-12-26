/* GT PSP EBOOT 0x00270758 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_00270758(Arg0Object_7b0146 *value, u32 value2, s32 *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  s32 state;
  LocalView_p2_b09_00_00270758_ptr *object_ptr;
  (void) value2;
  if ((*object3) == 0)
  {
    state = 0;
    if (object3 == ((void *) (&value->ptr_14)))
    {
      return;
    }
  }
  else
  {
    if ((GT_LOAD_P(LocalView_p2_b09_00_00270758_ptr, value->ptr_14) != 0) && ((state = GT_LOAD_FN(Vcall_00270758_1, GT_LOAD_P(Vtable_00270758_obj1, ((LocalView_p2_b09_00_00270758_obj1 *) GT_LOAD_P(LocalView_p2_b09_00_00270758_ptr, value->ptr_14))->ptr_0)->ptr_28)(((LocalView_p2_b09_00_00270758_obj1 *) GT_LOAD_P(LocalView_p2_b09_00_00270758_ptr, value->ptr_14)), gt_ptr_from_u32(value2), object3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10), state != 0)))
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00270758_ptr, value->ptr_14);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004acc20);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00270758_ptr, object_ptr->ptr_0);
      }
      GT_LOAD_FN(Vcall_00270758_2, GT_LOAD_P(Vtable_00270758_ptr, object_ptr->ptr_0)->ptr_64)(object_ptr, object3);
      return;
    }
    if (object3 == ((void *) (&value->ptr_14)))
    {
      return;
    }
    state = (s32) (__UINTPTR_TYPE__) *object3;
  }
  FUN_8cdc_00257ad8(&value->ptr_14, state);
  return;
}
