/* GT PSP EBOOT 0x001c3cd4 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c3cd4(Arg0Object_c0ea49 *value, Arg1Object_7a6581 *object2)
{
  Frame_001c3cd4 frame;
  s32 *aux_ptr;
  u32 result;
  s32 state;
  s32 status;
  Vtable_001c3cd4_object2 *object_ptr;
  status = object2->s32_0;
  if (status == 0)
  {
    FUN_00257b7c(gen_str_004a25f4);
  }
  FUN_0028e3f4(frame.slot_34, status);
  FUN_001b73a8(&frame.slot_30, frame.slot_34);
  FUN_002579ec(frame.slot_34);
  if (GT_LOAD_P(LocalView_b07_proj_r2_00_001c3cd4_obj1, frame.slot_30) != 0)
  {
    status = object2->s32_0;
    if (status == 0)
    {
      FUN_00257b7c(gen_str_004a25f4);
    }
    result = FUN_6e44_00277db0(status);
    FUN_d690_00381eb8(frame.slot_2c, result, &frame.slot_3d);
    aux_ptr = (void *) GT_LOAD_P(LocalView_b07_proj_r2_00_001c3cd4_obj1, frame.slot_30);
    if (GT_LOAD_P(LocalView_b07_proj_r2_00_001c3cd4_obj1, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a2444);
    }
    object_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_b07_proj_r2_00_001c3cd4_obj1, frame.slot_30)))[0]);
    GT_LOAD_FN(Vcall_001c3cd4_1, object_ptr->ptr_108)(aux_ptr, frame.slot_2c);
    status = value->s32_40;
    if (status == 0)
    {
      FUN_00257b7c(gen_str_004a2384);
      state = object2->s32_0;
    }
    else
    {
      state = object2->s32_0;
    }
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004a25f4);
    }
    result = FUN_00277cc0(state);
    thunk_FUN_1a9a_00257a78(frame.slot_38, &frame.slot_30);
    FUN_003fca44(status, result, frame.slot_38);
    FUN_002579ec(frame.slot_38);
    FUN_00381eb8(&frame.slot_3c, gen_arru8_00488c2c, &frame.slot_3e);
    FUN_001c39f0(value, 0x21, GT_LOAD_P(LocalView_b07_proj_r2_00_001c3cd4_obj1, frame.slot_30), &frame.slot_3c);
    if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((status = FUN_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), status < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_3f);
    }
    if (((GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((status = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), status < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), &frame.slot_40);
    }
  }
  FUN_002579ec(&frame.slot_30);
  return;
}
