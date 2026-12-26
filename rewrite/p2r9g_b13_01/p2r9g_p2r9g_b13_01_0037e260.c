/* GT PSP EBOOT 0x0037e260 - leaf helper */
#include "p2r9g_b13_01.h"
LocalView_p2r9g_b13_01_0037e260_ptr *p2r9g_p2r9g_b13_01_0037e260(Arg0Object_86066b *value, u32 value2)
{
  s32 offset;
  LocalView_p2r9g_b13_01_0037e260_ptr *object_ptr;
  LocalView_p2r9g_b13_01_0037e260_ptr2 *item_ptr;
  offset = value->s32_4c;
  if (offset == 0)
  {
    offset = FUN_00331e30(value, 4, 0x10);
    value->s32_4c = offset;
    if (offset != 0)
      goto label_1;
    label_2:
    object_ptr = 0;

  }
  else
  {
    label_1:
    item_ptr = (LocalView_p2r9g_b13_01_0037e260_ptr2 *) ((__INTPTR_TYPE__) (offset + (value2 * 4)));

    offset = 1 << (value2 & 0x1f);
    object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    if (object_ptr == 0)
    {
      object_ptr = (void *) FUN_5a88_00331e30(value, 1, (offset * 4) + 0x14);
      if (object_ptr == 0)
        goto label_2;
      object_ptr->u32_4 = value2;
      object_ptr->u32_8 = offset;
    }
    else
    {
      item_ptr->u32_0 = object_ptr->u32_0;
    }
    object_ptr->u32_10 = 0;
    object_ptr->u32_c = 0;
  }
  return object_ptr;
}
