/* GT PSP EBOOT 0x001c5f24 - leaf helper */
#include "b07_proj_r2_00.h"
u32 fn_str_mproject_001c5f24(Arg0Object_8b7d3d *value, Arg1Object_e6c6ef *object2, void *value3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  Frame_001c5f24 frame;
  s32 state;
  s32 *aux_ptr;
  u32 word;
  FUN_00381eb8(&frame.slot_2c, gen_str_004a2680, frame.slot_2e);
  fn_str_basic_string_substr_87fd_001c4818(frame.slot_28, value3, &frame.slot_2c);
  if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), &frame.slot_2f);
  }
  word = 0;
  sceKernelGetSystemTimeWide_af41_0032a05c();
  FUN_001c443c(value);
  state = fn_str_mmanager_001c5ce4(frame.slot_28, object2);
  if (state != 0)
  {
    state = value->s32_3c;
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004a2384);
    }
    FUN_00278e50(state, object2);
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001c5f24_object2, object2->ptr_0);
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004a2378);
    }
    FUN_001b07ec(state, frame.slot_28);
    aux_ptr = GT_LOAD_P(void, object2->voidptr_0);
    if (aux_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2378);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) *aux_ptr;
    }
    GT_LOAD_FN(Vcall_001c5f24_1, ((Vtable_001c5f24_object2 *) gt_ptr_from_u32(state))->ptr_12c)(aux_ptr);
    aux_ptr = GT_LOAD_P(void, object2->voidptr_0);
    if (aux_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2378);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) *aux_ptr;
    }
    word = 1;
    GT_LOAD_FN(Vcall_001c5f24_1, ((Vtable_001c5f24_object2 *) gt_ptr_from_u32(state))->ptr_130)(aux_ptr);
    if (value4 != '\0')
    {
      object2 = GT_LOAD_P(void, object2->voidptr_0);
      if (object2 == 0)
      {
        FUN_00257b7c(gen_str_004a2378);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001c5f24_object2, object2->ptr_0);
      }
      word = 1;
      GT_LOAD_FN(Vcall_001c5f24_2, ((Vtable_001c5f24_object2 *) gt_ptr_from_u32(state))->ptr_150)(object2, value);
    }
  }
  FUN_001c43a4(value);
  sceKernelGetSystemTimeWide_af41_0032a05c();
  if (((GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_28[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc), &frame.slot_30);
  }
  return word;
}
