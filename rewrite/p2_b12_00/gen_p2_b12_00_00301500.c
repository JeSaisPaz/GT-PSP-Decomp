/* GT PSP EBOOT 0x00301500 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_00301500(Arg0Object_b4f97c *value)
{
  LocalView_p2_b12_00_00301500_tmp *object_ptr;
  LocalView_p2_b12_00_00301500_ptr *item_ptr;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2_b12_00_00301500_tmp, value->ptr_24);
  object_ptr = 0;
  if ((-1) < value->s16_1c)
  {
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b12_00_00301500_tmp, value->ptr_24)->voidptr_0) + (value->s16_1c * 0xf0);
  }
  while (1)
  {
    if (object_ptr == 0)
    {
      return;
    }
    FUN_00301444(object_ptr);
    if (object_ptr->s16_e8 < 0)
      break;
    object_ptr = (LocalView_p2_b12_00_00301500_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2_b12_00_00301500_tmp, item_ptr->ptr_0)) + (object_ptr->s16_e8 * 0xf0));
  }

  return;
}
