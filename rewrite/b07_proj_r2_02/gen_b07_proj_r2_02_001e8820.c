/* GT PSP EBOOT 0x001e8820 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e8820(Arg0Object_5e6f33 *value, void *value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  Frame_001e8820 frame;
  s32 offset;
  void *aux_ptr;
  LocalView_b07_proj_r2_02_001e8820_ptr *object_ptr;
  frame.slot_18 = value3;
  frame.slot_14 = value4;
  frame.slot_10 = value5;
  frame.slot_c = value6;
  frame.slot_8 = value7;
  frame.slot_4 = value8;
  if ((value->u8_24 != '\0') && ((offset = 0, 0 < value->s32_20)))
  {
    do
    {
      aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001e8820_ptr, value->ptr_10);
      offset = offset + 1;
      if (aux_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a3cd0);
      }
      FUN_0026dab8(aux_ptr, 9);
      value->s32_28 = value->s32_28 + 1;
    }
    while (offset < value->s32_20);
  }
  offset = FUN_003335c8(frame.slot_24c, 0x200, value2, &frame.slot_18);
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001e8820_ptr, value->ptr_10);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a3cd0);
  }
  GT_LOAD_FN(Vcall_001e8820_1, GT_LOAD_P(Vtable_001e8820_ptr, object_ptr->ptr_0)->ptr_10c)(object_ptr, frame.slot_24c, offset);
  value->s32_28 = offset + value->s32_28;
  offset = FUN_9c7e_00331f60(value2);
  value->u8_24 = (*((s8 *) ((((u8 *) value2) + offset) + (-1)))) == '\n';
  return;
}
