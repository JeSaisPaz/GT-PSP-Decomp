/* GT PSP EBOOT 0x001c6288 - leaf helper */
#include "p2r9g_b07_00.h"
void *p2r9g_p2r9g_b07_00_001c6288(Arg0Object_8b7d3d *value, Arg1Object_3f84e1 *object2, void *value3, void *value4)
{
  Frame_001c6288 frame;
  void *aux_ptr;
  s32 state;
  s32 status;
  LocalView_p2r9g_b07_00_001c6288_ptr *object_ptr;
  void *temp_ptr;
  fn_str_basic_string_substr_001c4818(&frame.slot_34, value3, value4);
  FUN_00265654(frame.slot_3c, &frame.slot_34);
  temp_ptr = (void *) FUN_00257c20(0x38, 4);
  FUN_0027a914(temp_ptr, frame.slot_3c);
  frame.slot_38 = (u32) ((__UINTPTR_TYPE__) temp_ptr);
  thunk_FUN_b3b3_00272ab4(frame.slot_30, &frame.slot_38);
  FUN_00265d68(frame.slot_3c);
  FUN_001c443c(value);
  state = fn_str_mmanager_001c5ce4(&frame.slot_34, object2);
  status = frame.slot_30[0];
  temp_ptr = 0;
  if (state != 0)
  {
    if (frame.slot_30[0] == 0)
    {
      FUN_00257b7c(gen_str_004a2384);
    }
    FUN_00278e50(status, object2);
    status = value->s32_3c;
    if (status == 0)
    {
      FUN_00257b7c(gen_str_004a2384);
    }
    FUN_c561_00278e50(status, frame.slot_30);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001c6288_ptr, object2->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2444);
      status = 0;
    }
    else
    {
      (void) status;
    }
    GT_LOAD_FN(Vcall_001c6288_1, GT_LOAD_P(Vtable_001c6288_ptr, object_ptr->ptr_0)->ptr_12c)(object_ptr);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001c6288_ptr, object2->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2444);
      status = 0;
    }
    else
    {
      (void) status;
    }
    GT_LOAD_FN(Vcall_001c6288_1, GT_LOAD_P(Vtable_001c6288_ptr, object_ptr->ptr_0)->ptr_130)(object_ptr);
    state = value->s32_3c;
    status = frame.slot_30[0];
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004a2384);
      status = frame.slot_30[0];
    }
    if (status == 0)
    {
      FUN_00257b7c(gen_str_004a2384);
    }
    temp_ptr = (void *) FUN_00277cc0(status);
    FUN_00279e18(state, temp_ptr);
    temp_ptr = (void *) ((__INTPTR_TYPE__) 1);
  }
  FUN_001c43a4(value);
  FUN_4202_002579ec(frame.slot_30);
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_34), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_34) + (-0xc), frame.slot_40);
  }
  return temp_ptr;
}
