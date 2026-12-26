/* GT PSP EBOOT 0x00217a98 - leaf helper */
#include "p2r2_b08_00.h"
void fn_str_mvoucher_00217a98(s32 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_00217a98 frame;
  s32 *aux_ptr;
  u32 result;
  u8 *temp_ptr;
  u32 *call_ptr;
  Vtable_00217a98_tmp2 *object_ptr;
  if (0 < value3)
  {
    FUN_00294c1c(&frame.slot_34, 2);
    FUN_00290da0(&frame.slot_30, value4);
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r2_b08_00_00217a98_obj1, frame.slot_30);
    if (GT_LOAD_P(LocalView_p2r2_b08_00_00217a98_obj1, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a6110);
    }
    object_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r2_b08_00_00217a98_obj1, frame.slot_30)))[0]);
    frame.slot_2c = GT_LOAD_FN(Vcall_00217a98_2, object_ptr->ptr_dc)(aux_ptr, 0);
    if (GT_LOAD_P(LocalView_p2r2_b08_00_00217a98_obj1, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a6110);
    }
    frame.slot_28 = GT_LOAD_FN(Vcall_00217a98_1, GT_LOAD_P(Vtable_00217a98_obj1, GT_LOAD_P(LocalView_p2r2_b08_00_00217a98_obj1, frame.slot_30)->ptr_0)->ptr_d8)(GT_LOAD_P(LocalView_p2r2_b08_00_00217a98_obj1, frame.slot_30));
    frame.slot_24 = 0;
    FUN_70d5_00217570(&frame.slot_38, value2);
    if (frame.slot_38 == 0)
    {
      FUN_00257b7c(gen_str_004a6104);
    }
    result = FUN_e041_002173cc(frame.slot_38);
    FUN_4202_002579ec(&frame.slot_38);
    call_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00217a98_1, frame.slot_34)->voidptr_14);
    result = FUN_002173b8(result, &frame.slot_2c);
    FUN_00281b1c(&frame.slot_3c, result);
    if (call_ptr != (&frame.slot_3c))
    {
      FUN_00257ad8(call_ptr, frame.slot_3c);
    }
    FUN_002579ec(&frame.slot_3c);
    temp_ptr = ((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00217a98_1, frame.slot_34)->voidptr_14)) + 4;
    FUN_00281b1c(&frame.slot_40, frame.slot_24);
    if (((void *) temp_ptr) != (&frame.slot_40))
    {
      FUN_00257ad8(temp_ptr, frame.slot_40);
    }
    FUN_002579ec(&frame.slot_40);
    if (((void *) object) != (&frame.slot_34))
    {
      FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00217a98_1, frame.slot_34));
    }
    FUN_002579ec(&frame.slot_30);
    FUN_002579ec(&frame.slot_34);
  }
  return;
}
