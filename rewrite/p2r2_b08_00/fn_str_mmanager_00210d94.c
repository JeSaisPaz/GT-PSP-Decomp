/* GT PSP EBOOT 0x00210d94 - leaf helper */
#include "p2r2_b08_00.h"
void fn_str_mmanager_00210d94(Arg0Object_ece457 *value)
{
  Frame_00210d94 frame;
  s32 state;
  LocalView_p2r2_b08_00_00210d94_ptr *object_ptr;
  void *aux_ptr;
  u32 result;
  s32 *temp_ptr;
  FUN_001c5c34(&frame.slot_c4);
  state = frame.slot_c4;
  if (frame.slot_c4 == 0)
  {
    FUN_00257b7c(gen_str_004a5a60);
  }
  FUN_001c0cc4(state, ((void *) value) + 0x10d);
  state = frame.slot_c4;
  if (frame.slot_c4 == 0)
  {
    FUN_00257b7c(gen_str_004a5a60);
  }
  FUN_00381eb8(&frame.slot_c8, gen_str_004a5b30, &frame.slot_cd);
  FUN_001c1d04(frame.slot_c0, state, &frame.slot_c8);
  if (((GT_LOAD_P(u8, frame.slot_c8) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_c8) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_c8) + (-0xc), &frame.slot_cf);
  }
  if (frame.slot_c0[0] == 0)
  {
    FUN_0033367c(frame.slot_ac, 0x80, gen_str_004a5b40, ((void *) value) + 0x10d);
    state = frame.slot_c4;
    if (frame.slot_c4 == 0)
    {
      FUN_00257b7c(gen_str_004a5a60);
    }
    FUN_00381eb8(&frame.slot_cc, frame.slot_ac, &frame.slot_ce);
    fn_str_mproject_cddf_001c5f24(state, frame.slot_c0, &frame.slot_cc, 1);
    if (((GT_LOAD_P(u8, frame.slot_cc) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_cc) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_cc) + (-0xc), &frame.slot_d0);
    }
  }
  state = frame.slot_c4;
  if (frame.slot_c4 == 0)
  {
    FUN_00257b7c(gen_str_004a5a60);
  }
  fn_str_projects_001c2370(state);
  if (frame.slot_c4 == 0)
  {
    FUN_00257b7c(gen_str_004a5a60);
  }
  object_ptr = FUN_7699_001c0fd4(frame.slot_c4);
  GT_LOAD_FN(Vcall_00210d94_1, GT_LOAD_P(Vtable_00210d94_ptr, object_ptr->ptr_0)->ptr_124)(object_ptr);
  FUN_002cc018(((void *) value) + 0x18);
  FUN_6c6e_00216a24(((void *) value) + 0x18, object_ptr);
  frame.slot_c0[2] = 0x10000;
  GT_STORE_P(frame.slot_b4 , (GenCode ) (void *) gen_func_00210d6c);
  frame.slot_c0[1] = 0;
  GT_STORE_P(frame.slot_b0 , value);
  aux_ptr = FUN_c601_0032a314(1, 5);
  result = FUN_192f_0032a134(aux_ptr);
  temp_ptr = fn_str_pdi_08d_0032a7dc((s32 *) (((u8 *) frame.slot_c0) + 12), (s32 *) (((u8 *) frame.slot_c0) + 4), result);
  GT_STORE_P(value->ptr_104 , temp_ptr);
  FUN_0032a214(temp_ptr);
  FUN_4202_002579ec(frame.slot_c0);
  FUN_4202_002579ec(&frame.slot_c4);
  return;
}
