/* GT PSP EBOOT 0x002c59a4 - leaf helper */
#include "p3_alclean_05.h"
void *p3al_p3_alclean_05_002c59a4(s32 value, s32 value2)
{
  LocalView_p3_alclean_05_002c59a4_tmp *object_ptr;
  LocalView_p3_alclean_05_002c59a4_ptr *item_ptr;
  if (GT_LOAD_P(void, gen_ptr_004fc118) != 0)
  {
    object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_004fc118)));
    item_ptr = GT_LOAD_P(void, gen_ptr_004fc118);
    while (1)
    {
      if (object_ptr->s32_10 == value)
      {
        if (object_ptr->s32_14 == value2)
        {
          return object_ptr;
        }
        item_ptr = GT_LOAD_P(LocalView_p3_alclean_05_002c59a4_ptr, item_ptr->ptr_8);
      }
      else
      {
        item_ptr = GT_LOAD_P(LocalView_p3_alclean_05_002c59a4_ptr, item_ptr->ptr_8);
      }
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p3_alclean_05_002c59a4_tmp, item_ptr->ptr_0);
    }

  }
  return 0;
}
