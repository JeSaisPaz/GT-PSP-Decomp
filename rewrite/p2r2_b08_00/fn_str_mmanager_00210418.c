/* GT PSP EBOOT 0x00210418 - leaf helper */
#include "p2r2_b08_00.h"
void fn_str_mmanager_00210418(Arg0Object_d84f03 *value)
{
  Frame_00210418 frame;
  s32 result;
  LocalView_p2r2_b08_00_00210418_ptr *object_ptr;
  void *aux_ptr;
  aux_ptr = ((void *) value) + 0x18;
  value->u8_10c = 1;
  value->u32_108 = 0;
  FUN_00324c74(((void *) value) + 0xd8);
  FUN_0032a224(GT_LOAD_P(u32, value->ptr_104));
  FUN_0032a28c(GT_LOAD_P(u32, value->ptr_104));
  FUN_001c5c34(frame.slot_20);
  result = frame.slot_20[0];
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_004a5a60);
  }
  object_ptr = FUN_d37e_001c0fd4(result);
  object_ptr->u8_1b4 = 1;
  FUN_0031847c();
  FUN_70d5_00216a24(aux_ptr, 0);
  FUN_002bc090(aux_ptr);
  FUN_002bc0d8(aux_ptr);
  GT_LOAD_FN(Vcall_00210418_1, GT_LOAD_P(Vtable_00210418_ptr, object_ptr->ptr_0)->ptr_128)(object_ptr);
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_004a5a60);
  }
  fn_str_projects_001c1e4c(frame.slot_20[0]);
  FUN_4202_002579ec(frame.slot_20);
  return;
}
