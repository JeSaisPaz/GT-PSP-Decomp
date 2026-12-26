/* GT PSP EBOOT 0x001b039c - leaf helper */
#include "p2_b06_00.h"
u32 fn_str_mmanager_001b039c(u32 value, Arg1Object_12fe1f *object2)
{
  Frame_001b039c frame;
  s32 state;
  u32 *aux_ptr;
  FUN_001ff87c(&frame.slot_38);
  GT_STORE_P(frame.slot_30 , gen_arru8_00570fdc);
  frame.slot_2c = 0xffffffff;
  GT_STORE_P(frame.slot_34 , gen_tbl_004cad90);
  GT_STORE_P(frame.slot_28 , (void *) (&frame.slot_38));
  GT_LOAD_FN(Vcall_001b039c_2, GT_LOAD_P(Vtable_001b039c_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_34);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_30) + (-0xc));
  GT_STORE_P(frame.slot_34 , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_30) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_40);
  }
  FUN_001af96c(value, &frame.slot_38);
  FUN_00162040(value, 2);
  if (GT_LOAD_P(LocalView_p2_b06_00_001b039c_obj1, frame.slot_38) == 0)
  {
    FUN_00257b7c(gen_str_004a1670);
  }
  GT_LOAD_FN(Vcall_001b039c_1, GT_LOAD_P(Vtable_001b039c_obj1, GT_LOAD_P(LocalView_p2_b06_00_001b039c_obj1, frame.slot_38)->ptr_0)->ptr_12c)(GT_LOAD_P(LocalView_p2_b06_00_001b039c_obj1, frame.slot_38));
  FUN_001c5c34(&frame.slot_3c);
  if (frame.slot_3c == 0)
  {
    FUN_00257b7c(gen_str_004a16dc);
  }
  fn_str_mcomposite_001c4294(frame.slot_3c, &frame.slot_38);
  FUN_4202_002579ec(&frame.slot_3c);
  return FUN_002579ec(&frame.slot_38);
}
