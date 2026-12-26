/* GT PSP EBOOT 0x0005e2cc - leaf helper */
#include "p2r6_b01_00.h"
u32 p2r6_p2r6_b01_00_0005e2cc(Arg0Object_963dd5 *object)
{
  u8 word;
  s32 offset;
  LocalView_p2r6_b01_00_0005e2cc_ptr *object_ptr;
  LocalView_p2r6_b01_00_0005e2cc_tmp2 *item_ptr;
  LocalView_p2r6_b01_00_0005e2cc_tmp3 *node_ptr;
  s32 delta;
  s32 distance;
  distance = 900;
  do
  {
    offset = FUN_00316844();
    if (offset != 0)
      break;
    offset = FUN_000d0c9c(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r6_b01_00_0005e2cc_tmp2, object->ptr_0)->voidptr_5ac) + 4);
    item_ptr = GT_LOAD_P(LocalView_p2r6_b01_00_0005e2cc_tmp2, object->ptr_0);
    if (offset == 0)
    {
      object_ptr = GT_LOAD_P(LocalView_p2r6_b01_00_0005e2cc_ptr, item_ptr->ptr_3f50);
    }
    else
    {
      if (((u8) GT_LOAD_P(LocalView_p2r6_b01_00_NestedView_0005e2cc_2, item_ptr->ptr_5ac)->s8_5bc) == '\0')
        break;
      object_ptr = GT_LOAD_P(LocalView_p2r6_b01_00_0005e2cc_ptr, item_ptr->ptr_3f50);
    }
    offset = 0;
    if (object_ptr->s32_4 < 1)
    {
      return 1;
    }
    word = 0;
    delta = 0;
    do
    {
      node_ptr = (LocalView_p2r6_b01_00_0005e2cc_tmp3 *) (((u8 *) GT_LOAD_P(LocalView_p2r6_b01_00_0005e2cc_tmp3, object_ptr->ptr_0)) + delta);
      if (node_ptr->s32_4c == 1)
      {
        if (object_ptr->s32_10 == (-1))
        {
          item_ptr = FUN_000594cc(node_ptr);
          if (item_ptr == 0)
          {
            item_ptr = GT_LOAD_P(LocalView_p2r6_b01_00_0005e2cc_tmp2, object->ptr_0);
          }
          else
          {
            GT_LOAD_P(LocalView_p2r6_b01_00_0005e2cc_ptr, GT_LOAD_P(LocalView_p2r6_b01_00_0005e2cc_tmp2, object->ptr_0)->ptr_3f50)->u32_10 = node_ptr->u32_1c;
            item_ptr = GT_LOAD_P(LocalView_p2r6_b01_00_0005e2cc_tmp2, object->ptr_0);
          }
        }
      }
      else
      {
        word = 1;
        if (node_ptr->s32_4c == 3)
        {
          return 0;
        }
      }
      object_ptr = GT_LOAD_P(LocalView_p2r6_b01_00_0005e2cc_ptr, item_ptr->ptr_3f50);
      offset = offset + 1;
      delta = delta + 0x188;
    }
    while (offset < object_ptr->s32_4);
    if (!word)
    {
      return 1;
    }
    distance = distance + (-1);
    sceKernelDelayThread_0032a2b8(100000);
  }
  while (distance != 0);
  for (distance = 3; distance != 0; distance = distance + (-1))
  {
  }

  return 0;
}
