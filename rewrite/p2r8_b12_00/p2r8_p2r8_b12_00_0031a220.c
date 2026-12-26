/* GT PSP EBOOT 0x0031a220 - leaf helper */
#include "p2r8_b12_00.h"
void p2r8_p2r8_b12_00_0031a220(s8 value)
{
  LocalView_p2r8_b12_00_0031a220_tmp *object_ptr;
  LocalView_p2r8_b12_00_0031a220_ptr *item_ptr;
  if (GT_LOAD_P(void, gen_ptr_005733e8) != 0)
  {
    object_ptr = (LocalView_p2r8_b12_00_0031a220_tmp *) gt_ptr_from_u32(((u32 *) GT_LOAD_P(void, gen_ptr_005733e8))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_005733e8);
    while (1)
    {
      if (((u8) object_ptr->s8_10) == (u8) value)
      {
        FUN_0031a14c(object_ptr);
        item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031a220_ptr, item_ptr->ptr_0);
      }
      else
      {
        item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031a220_ptr, item_ptr->ptr_0);
      }
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031a220_tmp, item_ptr->ptr_4);
    }

  }
  return;
}
