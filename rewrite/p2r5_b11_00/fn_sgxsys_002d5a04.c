/* GT PSP EBOOT 0x002d5a04 - leaf helper */
#include "p2r5_b11_00.h"
void fn_sgxsys_002d5a04(s32 value, u32 value2, void *value3, u32 value4, u32 value5)
{
  LocalView_p2r5_b11_00_002d5a04_ptr *object_ptr;
  LocalView_p2r5_b11_00_002d5a04_ptr2 *item_ptr;
  s32 result;
  item_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053c5e8)) + (value * 0x10));
  if (gen_data_0053c5dc == 0)
  {
    FUN_0a67_002d58f0(value2, value3, value4, value5);
  }
  else
    if (((s32) (((u32) item_ptr->s32_4))) < ((s32) gen_data_0053c5ec))
  {
    object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b11_00_002d5a04_ptr, item_ptr->ptr_0)) + (item_ptr->s32_8 * 0x10));
    object_ptr->u32_c = value5;
    GT_STORE_P(object_ptr->ptr_4 , value3);
    object_ptr->u32_0 = value2;
    object_ptr->u32_8 = value4;
    FUN_002e7808();
    result = GenSrem(item_ptr->s32_8 + 1, gen_data_0053c5ec);
    if (gen_data_0053c5ec == 0)
    {
      GenTrap();
    }
    item_ptr->s32_4 = item_ptr->s32_4 + 1;
    item_ptr->s32_8 = result;
    FUN_002e782c();
  }
  else
    if ((gen_data_004dbb3c & 1) != 0)
  {
    fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048c85c, 0x58c, gen_str_0048ca34);
  }
  return;
}
