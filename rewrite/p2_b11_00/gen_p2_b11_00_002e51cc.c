/* GT PSP EBOOT 0x002e51cc - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002e51cc(Arg0Object_71b63f *value)
{
  LocalView_p2_b11_00_002e51cc_ptr *object_ptr;
  u32 result;
  LocalView_p2_b11_00_002e51cc_tmp2 *item_ptr;
  item_ptr = 0;
  if ((-1) < GT_LOAD_P(LocalView_p2_b11_00_002e51cc_tmp2, value->ptr_1c)->s32_8)
  {
    item_ptr = GT_LOAD_P(LocalView_p2_b11_00_002e51cc_tmp2, value->ptr_1c);
  }
  while (item_ptr != 0)
  {
    result = FUN_002e4eac(item_ptr);
    value->u32_c = value->u32_c | (result & 0x160);
    object_ptr = ((void *) item_ptr) + 4;
    item_ptr->u16_5c = ((s16) item_ptr->u16_5c) | ((s16) GT_LOAD_P(LocalView_p2_b11_00_NestedView_002e51cc_2, value->ptr_10)->u16_70);
    item_ptr = GT_LOAD_P(LocalView_p2_b11_00_002e51cc_tmp2, object_ptr->ptr_0);
    if (GT_LOAD_P(LocalView_p2_b11_00_002e51cc_tmp2, object_ptr->ptr_0)->s32_8 < 0)
    {
      item_ptr = 0;
    }
  }

  return;
}
