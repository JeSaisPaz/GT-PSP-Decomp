/* GT PSP EBOOT 0x0016044c - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_0016044c(u8 *object, s32 value2, Arg2Object_48c402 *object3)
{
  Frame_0016044c frame;
  LocalView_b05_ui_r2_00_0016044c_tmp *object_ptr;
  u32 result;
  LocalView_b05_ui_r2_00_0016044c_ptr *item_ptr;
  u32 call_result;
  object_ptr = (LocalView_b05_ui_r2_00_0016044c_tmp *) GT_LOAD_P(void, gen_ptr_004fbaac);
  call_result = *((u32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_004fbaac)) + 0x18));
  if (0 < value2)
  {
    item_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_0016044c_ptr, object3->ptr_0);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049e30c);
    }
    result = GT_LOAD_FN(Vcall_0016044c_1, GT_LOAD_P(Vtable_0016044c_ptr, item_ptr->ptr_0)->ptr_3c)(item_ptr);
    object_ptr->u32_18 = result;
  }
  FUN_00281b1c(frame.slot_30, call_result);
  if (((void *) object) != frame.slot_30)
  {
    FUN_8cdc_00257ad8(object, frame.slot_30[0]);
  }
  return FUN_002579ec(frame.slot_30);
}
