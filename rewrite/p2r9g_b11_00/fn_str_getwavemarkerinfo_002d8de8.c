/* GT PSP EBOOT 0x002d8de8 - leaf helper */
#include "p2r9g_b11_00.h"
u32 fn_str_getwavemarkerinfo_002d8de8(u32 value, s32 value2, s32 value3, Arg3Object_20387f *object4)
{
  LocalView_p2r9g_b11_00_002d8de8_tmp *object_ptr;
  LocalView_p2r9g_b11_00_002d8de8_tmp2 *item_ptr;
  Arg3Object_20387f *node_ptr;
  object_ptr = (void *) fn_sgxres_002d7278(value, gen_str_0048cfbc);
  if (object_ptr != 0)
  {
    if (object_ptr->s32_28 == 0)
    {
      return 0;
    }
    if (value2 < 0)
    {
      return 0;
    }
    if ((object_ptr->s32_30 + (-1)) < value2)
    {
      return 0;
    }
    if (value3 < 0)
    {
      return 0;
    }
    item_ptr = (LocalView_p2r9g_b11_00_002d8de8_tmp2 *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_28)) + (value2 * 8));
    if (value3 <= (item_ptr->s32_8 + (-1)))
    {
      node_ptr = (void *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object_ptr->voidptr_14))) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(Arg3Object_20387f, item_ptr->ptr_c))))) + (value3 * 0xc)));
      if (object4 != 0)
      {
        object4->s32_0 = object_ptr->s32_14 + node_ptr->s32_0;
        object4->s32_4 = node_ptr->s32_4;
        object4->s32_8 = node_ptr->s32_8;
      }
      return 1;
    }
  }
  return 0;
}
