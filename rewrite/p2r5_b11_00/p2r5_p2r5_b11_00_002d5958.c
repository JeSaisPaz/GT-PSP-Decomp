/* GT PSP EBOOT 0x002d5958 - leaf helper */
#include "p2r5_b11_00.h"
void p2r5_p2r5_b11_00_002d5958(s32 value)
{
  s32 result;
  LocalView_p2r5_b11_00_002d5958_ptr *object_ptr;
  LocalView_p2r5_b11_00_002d5958_ptr2 *item_ptr;
  item_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053c5e8)) + (value * 0x10));
  if (0 < item_ptr->s32_4)
  {
    result = item_ptr->s32_c;
    while (1)
    {
      object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b11_00_002d5958_ptr, item_ptr->ptr_0)) + (result * 0x10));
      FUN_002d58f0(object_ptr->u32_0, GT_LOAD_FN(GenCode, object_ptr->ptr_4), object_ptr->u32_8, object_ptr->u32_c);
      FUN_002e7808();
      result = GenSrem(item_ptr->s32_c + 1, gen_data_0053c5ec);
      if (gen_data_0053c5ec == 0)
      {
        GenTrap();
      }
      item_ptr->s32_4 = item_ptr->s32_4 + (-1);
      item_ptr->s32_c = result;
      FUN_002e782c();
      if (item_ptr->s32_4 < 1)
        break;
      result = item_ptr->s32_c;
    }

  }
  return;
}
