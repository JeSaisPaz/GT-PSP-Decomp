/* GT PSP EBOOT 0x0026d370 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_0026d370(u8 *object, u32 value2, s32 value3, Arg3Object_26e74e *value4)
{
  Frame_0026d370 frame;
  u32 result;
  s32 state;
  s32 status;
  u32 call_result;
  LocalView_p2_b09_00_0026d370_ptr *object_ptr;
  Vtable_0026d370_tmp4 *item_ptr;
  if (value3 == 3)
  {
    thunk_FUN_6c6e_00272abc(frame.slot_38, value4);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026d370_ptr, value4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac98c);
      state = 0;
    }
    else
    {
      (void) state;
    }
    result = GT_LOAD_FN(Vcall_0026d370_2, GT_LOAD_P(Vtable_0026d370_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026d370_ptr, value4->ptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac98c);
    }
    state = GT_LOAD_FN(Vcall_0026d370_2, GT_LOAD_P(Vtable_0026d370_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    call_result = 0;
    if (state != 0)
    {
      status = FUN_2dd3_0036061c(state, 0);
      FUN_0026de70(&frame.slot_3c, value2);
      if (GT_LOAD_P(LocalView_p2_b09_00_0026d370_obj1, frame.slot_3c) == 0)
      {
        FUN_00257b7c(gen_str_004ac9f4);
      }
      item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2_b09_00_0026d370_obj1, frame.slot_3c)))[0]);
      call_result = GT_LOAD_FN(Vcall_0026d370_1, item_ptr->ptr_110)(GT_LOAD_P(LocalView_p2_b09_00_0026d370_obj1, frame.slot_3c), status, state);
      FUN_002579ec(&frame.slot_3c);
      if (GT_LOAD_P(LocalView_p2_b09_00_NestedView_0026d370_1, frame.slot_38[0]) == 0)
      {
        FUN_00257b7c(gen_str_004ac98c);
        state = 0;
      }
      else
      {
        state = GT_LOAD_P(LocalView_p2_b09_00_NestedView_0026d370_1, frame.slot_38[0])->u32_0;
      }
      GT_LOAD_FN(Vcall_0026d370_3, GT_LOAD_P(Vtable_0026d370_ptr, object_ptr->ptr_0)->ptr_e0)(GT_LOAD_P(LocalView_p2_b09_00_NestedView_0026d370_1, frame.slot_38[0]), result, status, call_result);
      if (status != 0)
      {
        thunk_FUN_0670_0035dfc0(status, call_result);
      }
    }
    FUN_00281b1c(&frame.slot_40, call_result);
    if (((void *) object) != (&frame.slot_40))
    {
      FUN_00257ad8(object, frame.slot_40);
    }
    FUN_002579ec(&frame.slot_40);
    FUN_002579ec(frame.slot_38);
  }
  return;
}
