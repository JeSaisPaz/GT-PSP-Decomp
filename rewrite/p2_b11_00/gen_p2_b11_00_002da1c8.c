/* GT PSP EBOOT 0x002da1c8 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002da1c8(void)
{
  LocalView_p2_b11_00_002da1c8_ptr *object_ptr;
  LocalView_p2_b11_00_002da1c8_tmp *item_ptr;
  FUN_002e7808();
  item_ptr = 0;
  if ((-1) < (*((s32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053c67c)) + 8))))
  {
    item_ptr = (LocalView_p2_b11_00_002da1c8_tmp *) GT_LOAD_P(void, gen_ptr_0053c67c);
  }
  while (item_ptr != 0)
  {
    FUN_002d4db4(((void *) item_ptr) + 0x56, &item_ptr->u16_3c);
    item_ptr->u8_8c = item_ptr->u8_8c | item_ptr->u8_8a;
    object_ptr = ((void *) item_ptr) + 4;
    item_ptr->u8_8d = item_ptr->u8_8b;
    item_ptr->f32_f8 = GenAddF(item_ptr->f32_f8, item_ptr->f32_f4);
    item_ptr->u16_3c = 0;
    item_ptr->u8_8a = 0;
    item_ptr->u32_f4 = GenBitsF32((u32) 0);
    item_ptr = GT_LOAD_P(LocalView_p2_b11_00_002da1c8_tmp, object_ptr->ptr_0);
    if (GT_LOAD_P(LocalView_p2_b11_00_002da1c8_tmp, object_ptr->ptr_0)->s32_8 < 0)
    {
      item_ptr = 0;
    }
  }

  FUN_002e782c();
  return;
}
