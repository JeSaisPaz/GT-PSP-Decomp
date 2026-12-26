/* GT PSP EBOOT 0x0032c538 - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0032c538(u8 *value, u32 value2, u32 value3, u32 value4, void *value5, s32 value6, u32 value7)
{
  s32 state;
  s32 *aux_ptr;
  s32 offset;
  LocalView_p2_b12_00_0032c538_ptr2 *temp_ptr;
  u32 word;
  LocalView_p2_b12_00_0032c538_ptr3 *call_ptr;
  LocalView_p2_b12_00_0032c538_ptr3 *object_ptr;
  LocalView_p2_b12_00_0032c538_ptr2 *item_ptr;
  (void) value2;
  word = 0;
  if (value6 < 0x401)
  {
    FUN_003304e0(value + 0x8fc);
    object_ptr = (LocalView_p2_b12_00_0032c538_ptr3 *) (0x12b0 + value);
    offset = 0;
    aux_ptr = (void *) (value + 0x16c0);
    item_ptr = (LocalView_p2_b12_00_0032c538_ptr2 *) (0x12b8 + value);
    do
    {
      state = *aux_ptr;
      offset = offset + 1;
      aux_ptr = (s32 *) (((u8 *) aux_ptr) + 1048);
      if (state == 0)
      {
        object_ptr->u32_c = 0;
        object_ptr->u32_8 = 0;
        FUN_f1a2_00332018(((void *) object_ptr) + 0x10, 0, 0x400);
        object_ptr->u32_8 = value3;
        object_ptr->u32_c = value4;
        word = 1;
        item_ptr->u32_408 = 0;
        item_ptr->u32_40c = 0;
        item_ptr->u32_410 = 0;
        FUN_33d3_00375a88(((void *) object_ptr) + 0x10, value5, value6);
        item_ptr->u32_40c = value7;
        item_ptr->s32_408 = value6;
        goto label_1;
      }
      object_ptr = ((void *) object_ptr) + 0x418;
      item_ptr = ((void *) item_ptr) + 0x418;
    }
    while (offset != 0x20);
    word = 0;
    label_1:
    FUN_73c9_0033057c(value + 0x8fc);

  }
  return word;
}
