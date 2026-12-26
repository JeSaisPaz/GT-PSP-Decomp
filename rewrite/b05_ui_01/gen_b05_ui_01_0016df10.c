/* GT PSP EBOOT 0x0016df10 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_0016df10(u32 value, Arg1Object_420e97 *object2, float fvalue3)
{
  Frame_0016df10 frame;
  s32 state;
  u32 result;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_20 , frame.slot_2f);
  GT_STORE_P(frame.slot_28 , gen_arru8_00570fdc);
  frame.slot_24 = 0xffffffff;
  GT_STORE_P(frame.slot_2c , gen_tbl_004c99c0);
  GT_LOAD_FN(Vcall_0016df10_1, GT_LOAD_P(Vtable_0016df10_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_2c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_28) + (-0xc));
  GT_STORE_P(frame.slot_2c , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_30);
  }
  result = 3;
  if (frame.slot_2f[0] == '\0')
  {
    result = 0;
  }
  FUN_001626f8(value, result);
  return;
}
