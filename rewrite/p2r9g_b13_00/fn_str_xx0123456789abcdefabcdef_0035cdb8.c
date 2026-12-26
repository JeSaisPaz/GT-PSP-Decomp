/* GT PSP EBOOT 0x0035cdb8 - leaf helper */
#include "p2r9g_b13_00.h"
void fn_str_xx0123456789abcdefabcdef_0035cdb8(Arg0Object_7d2183 *value)
{
  u32 index;
  const u8 *aux_ptr;
  LocalView_p2r9g_b13_00_0035cdb8_tmp *object_ptr;
  LocalView_p2r9g_b13_00_0035cdb8_ptr2 *item_ptr;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035cdb8_ptr2, value->ptr_8);
  if (item_ptr == 0)
  {
    item_ptr = (void *) FUN_0035e344(0x68);
    item_ptr->u8_24 = 0;
    item_ptr->u8_25 = 0;
    GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004d7ad8);
    item_ptr->u32_4 = 0;
    GT_STORE_P(item_ptr->ptr_8 , 0);
    item_ptr->u32_c = 0;
    item_ptr->u8_10 = 0;
    item_ptr->u32_14 = 0;
    item_ptr->u32_18 = 0;
    item_ptr->u32_1c = 0;
    item_ptr->u32_20 = 0;
    item_ptr->u8_64 = 0;
    GT_STORE_P(value->ptr_8 , (void *) item_ptr);
  }
  item_ptr->u8_24 = 0x2e;
  item_ptr->u8_25 = 0x2c;
  GT_STORE_P(item_ptr->ptr_8 , gen_arru8_00491dfc);
  item_ptr->u32_c = 0;
  item_ptr->u8_10 = 0;
  aux_ptr = (const u8 *) GT_LOAD_P(void, gen_ptr_004dce10);
  for (index = 0; index < 0x24; ++index)
  {
    item_ptr->unused_26[index] = aux_ptr[index];
  }
  aux_ptr = (const u8 *) GT_LOAD_P(void, gen_ptr_004dce14);
  for (index = 0; index < 0x1a; ++index)
  {
    item_ptr->unused_26[0x24 + index] = aux_ptr[index];
  }
  object_ptr = (void *) item_ptr;
  GT_STORE_P(object_ptr->ptr_14 , gen_arru8_004b1980);
  object_ptr->u32_20 = 5;
  object_ptr->u32_18 = 4;
  GT_STORE_P(object_ptr->ptr_1c , gen_str_004b1988);
  return;
}
