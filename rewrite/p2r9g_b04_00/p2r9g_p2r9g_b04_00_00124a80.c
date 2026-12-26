/* GT PSP EBOOT 0x00124a80 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00124a80(Arg0Object_a216e3 *value, u32 value2, u32 value3)
{
  Frame_00124a80 frame;
  s8 state;
  u8 status;
  u8 result;
  LocalView_p2r9g_b04_00_00124a80_ptr *object_ptr;
  s32 *aux_ptr;
  s32 mode;
  LocalView_p2r9g_b04_00_00124a80_ptr3 *item_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b04_00_00124a80_tmp3 *node_ptr;
  node_ptr = 0;
  value->u8_1fc4 = 0;
  FUN_00121d10(((void *) value) + 0x1fd4);
  FUN_00123f9c(value, value2);
  FUN_001237e8(value, value2);
  FUN_001243ac(value, value2);
  do
  {
    object_ptr = (void *) FUN_0012378c(value, node_ptr);
    aux_ptr = (void *) FUN_00123120(value);
    if ((((void *) aux_ptr) == object_ptr) || ((mode = GT_LOAD_FN(Vcall_00124a80_1, GT_LOAD_P(Vtable_00124a80_ptr, object_ptr->ptr_0)->ptr_34)(object_ptr), mode == 1)))
    {
      temp_ptr = (void *) FUN_0012378c(value, node_ptr);
      FUN_00122ae0(temp_ptr, value2, value3, value->u32_1fb0);
    }
    node_ptr = ((void *) node_ptr) + 1;
  }
  while (node_ptr != ((void *) ((__INTPTR_TYPE__) 0xc)));
  FUN_001242e0(value);
  node_ptr = (void *) FUN_00123120(value);
  state = ((u8) node_ptr->s8_c0);
  status = value->u8_1fc5;
  value->u8_1fc5 = 0;
  value->u8_1fc4 = (status != '\0') || (state != '\0');
  if (value->s32_1fb8 == 10)
  {
    FUN_001169e0(&frame.slot_44, ((void *) value) + 0x1b20);
    value->f32_20e4 = GenBitsF32((u32) frame.slot_44);
    value->f32_20f0 = GenBitsF32((u32) frame.slot_38);
    value->f32_20e8 = GenBitsF32((u32) frame.slot_40);
    value->f32_20ec = GenBitsF32((u32) frame.slot_3c);
    FUN_001168c4(&frame.slot_54, ((void *) value) + 0x1b20);
    value->f32_20f4 = GenBitsF32((u32) frame.slot_54);
    value->f32_2100 = GenBitsF32((u32) frame.slot_48);
    value->f32_20f8 = GenBitsF32((u32) frame.slot_50);
    value->f32_20fc = GenBitsF32((u32) frame.slot_4c);
  }
  else
  {
    node_ptr = (void *) FUN_001235a8(value);
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) node_ptr)))
    {
      object_ptr = (void *) FUN_78d2_000d8d90(value2, node_ptr);
      if (object_ptr != 0)
      {
        item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00124a80_2, GT_LOAD_P(Vtable_00124a80_ptr, object_ptr->ptr_0)->ptr_38)(object_ptr));
        value->f32_20e4 = GenBitsF32((u32) item_ptr->u32_0);
        value->f32_20e8 = GenBitsF32((u32) item_ptr->u32_4);
        value->f32_20ec = GenBitsF32((u32) item_ptr->u32_8);
        value->f32_20f0 = GenBitsF32((u32) item_ptr->u32_c);
      }
      value->f32_20f4 = GenBitsF32((u32) 0);
      value->f32_2100 = GenBitsF32((u32) 0x3f800000);
      value->f32_20f8 = GenBitsF32((u32) 0);
      value->f32_20fc = GenBitsF32((u32) 0);
    }
  }
  FUN_00124880(value, ((void *) value) + 0x2058);
  if (value->u8_1fc4 != '\0')
  {
    temp_ptr = (void *) FUN_00123128(value);
    GT_STORE_P(value->ptr_215c , (void *) temp_ptr);
  }
  FUN_001239b4(value, &frame.slot_34);
  frame.slot_60 = frame.slot_34;
  frame.slot_5c = frame.slot_30;
  frame.slot_58 = frame.slot_2c;
  if ((((value->u8_2114 == '\0') || (frame.slot_34 != value->f32_2118)) || (frame.slot_30 != value->f32_211c)) || (frame.slot_2c != value->f32_2120))
  {
    value->f32_2118 = frame.slot_34;
    value->f32_2120 = frame.slot_2c;
    value->f32_211c = frame.slot_30;
    result = FUN_000d756c(value2, ((void *) value) + 0x2124, &frame.slot_60);
    value->u8_2114 = result;
  }
  return;
}
