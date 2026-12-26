/* GT PSP EBOOT 0x002f2ea8 - leaf helper */
#include "p2_b11_00.h"
u32 gen_p2_b11_00_002f2ea8(Arg0Object_5e4fdd *value, void *value2)
{
  u16 count;
  u32 index;
  LocalView_p2_b11_00_002f2ea8_tmp3 *object_ptr;
  count = value->u16_14;
  object_ptr = GT_LOAD_P(LocalView_p2_b11_00_002f2ea8_tmp3, value->ptr_18);
  for (index = 0; index < count; index++)
  {
    if (FUN_aae9_00331fd8(value2, GT_LOAD_P(void, object_ptr->voidptr_94)) == 0)
    {
      return index;
    }
    object_ptr = ((void *) object_ptr) + 0x98;
  }
  return 0xffffffff;
}
