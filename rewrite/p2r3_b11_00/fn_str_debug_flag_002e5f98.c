/* GT PSP EBOOT 0x002e5f98 - leaf helper */
#include "p2r3_b11_00.h"
u32 fn_str_debug_flag_002e5f98(void)
{
  u32 word;
  LocalView_p2r3_b11_00_002e5f98_ptr2 *object_ptr;
  LocalView_p2r3_b11_00_002e5f98_ptr2 *item_ptr;
  s32 offset;
  s32 delta;
  gen_data_0053dac4 = 1;
  delta = 0;
  offset = 0;
  GT_STORE_P(gen_ptr_0053dac8 , 0);
  gen_data_0053dacc = 0;
  if (GT_LOAD_P(void, gen_ptr_004dc8ac) != 0)
  {
    item_ptr = (void *) gen_tbl_004dc8ac;
    do
    {
      item_ptr = ((void *) item_ptr) + 8;
      gen_data_0053dacc = gen_data_0053dacc + 1;
      delta = delta + 1;
      offset = delta * 8;
    }
    while (GT_LOAD_P(void, item_ptr->voidptr_0) != 0);
  }
  GT_STORE_P(gen_ptr_0053dac8 , (GT_PTR32(void) *) fn_sgxsys_35d9_002d44b4(offset, 1));
  if (GT_LOAD_P(void, gen_ptr_0053dac8) == 0)
  {
    FUN_af41_002e60a4();
    word = 0;
  }
  else
  {
    offset = 0;
    if (GT_LOAD_P(void, gen_ptr_004dc8ac) != 0)
    {
      delta = 0;
      item_ptr = (void *) gen_tbl_004dc8ac;
      do
      {
        offset = offset + 1;
        object_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053dac8)) + delta);
        GT_STORE_P(object_ptr->ptr_0 , GT_LOAD_P(void, item_ptr->voidptr_0));
        delta = offset * 8;
        GT_STORE_P(object_ptr->ptr_4 , GT_LOAD_P(void, item_ptr->voidptr_4));
        item_ptr = (LocalView_p2r3_b11_00_002e5f98_ptr2 *) (((u8 *) gen_tbl_004dc8ac) + (offset * 8));
      }
      while (GT_LOAD_P(u8, gen_tbl_004dc8ac[offset * 2]) != 0);
    }
    FUN_003763bc(GT_LOAD_P(void, gen_ptr_0053dac8), gen_data_0053dacc, 8, gt_u32_from_ptr((const void *)gen_func_002e5f78));
    word = 1;
  }
  return word;
}
