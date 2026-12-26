/* GT PSP EBOOT 0x001ea2e4 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001ea2e4(Arg0Object_dcd841 *value, u32 value2)
{
  Frame_001ea2e4 frame;
  u32 result;
  u8 *cursor;
  FUN_001dc288(value, value2);
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_238)) + (-0xc)))) == 0)
  {
    cursor = GT_LOAD_P(void, value->voidptr_23c);
  }
  else
    if ((GT_LOAD_P(void, value->voidptr_240) == 0) || ((cursor = (void *) GT_LOAD_FN(Vcall_001ea2e4_1, GT_LOAD_P(Vtable_001ea2e4_obj1, ((LocalView_b07_proj_r2_02_001ea2e4_obj1 *) GT_LOAD_P(void, value->voidptr_240))->ptr_0)->ptr_28)(((LocalView_b07_proj_r2_02_001ea2e4_obj1 *) GT_LOAD_P(void, value->voidptr_240))), cursor == 0)))
  {
    result = FUN_192f_001b94dc(value);
    fn_str_colorbuffer_9aa3_001a10a0(frame.slot_1c, result, &value->voidptr_238, 0, 0, 1);
    if (((void *) (&value->voidptr_240)) != frame.slot_1c)
    {
      FUN_8cdc_00257ad8(&value->voidptr_240, frame.slot_1c[0]);
    }
    FUN_002579ec(frame.slot_1c);
    cursor = GT_LOAD_P(void, value->voidptr_23c);
  }
  else
  {
    cursor = GT_LOAD_P(void, value->voidptr_23c);
  }
  if (((*((s32 *) (cursor + (-0xc)))) != 0) && ((GT_LOAD_P(void, value->voidptr_244) == 0) || ((cursor = (void *) GT_LOAD_FN(Vcall_001ea2e4_1, GT_LOAD_P(Vtable_001ea2e4_obj2, ((LocalView_b07_proj_r2_02_001ea2e4_obj2 *) GT_LOAD_P(void, value->voidptr_244))->ptr_0)->ptr_28)(((LocalView_b07_proj_r2_02_001ea2e4_obj2 *) GT_LOAD_P(void, value->voidptr_244))), cursor == 0))))
  {
    result = FUN_192f_001b94dc(value);
    fn_str_colorbuffer_001a10a0(&frame.slot_20, result, &value->s32_23c, 0, 0, 1);
    if (((void *) (&value->voidptr_244)) != (&frame.slot_20))
    {
      FUN_70d5_00257ad8(&value->voidptr_244, frame.slot_20);
    }
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
