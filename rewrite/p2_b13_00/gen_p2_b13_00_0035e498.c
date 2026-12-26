/* GT PSP EBOOT 0x0035e498 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_0035e498(u8 *value, u32 value2, u32 value3)
{
  u8 *aux_ptr;
  u8 *temp_ptr;
  temp_ptr = (u8 *) GT_LOAD_P(void, gen_ptr_004dce54);
  aux_ptr = (u8 *) GT_LOAD_P(void, gen_ptr_004dce08);
  *((u32 *) (value + (-0x18))) = gt_u32_from_ptr((const void *) gen_func_0035e450);
  *((u32 *) (value + (-0x50))) = value2;
  *((u32 *) (value + (-0x4c))) = value3;
  GT_STORE_P(*((GT_PTR32(u8) *) (value + (-0x48))), aux_ptr);
  GT_STORE_P(*((GT_PTR32(u8) *) (value + (-0x44))), temp_ptr);
  *((u32 *) (value + (-0x20))) = 0x432b2b00;
  *((u32 *) (value + (-0x1c))) = 0x474e5543;
  FUN_003718a4(value + (-0x20), value2, value3, gt_u32_from_ptr((const void *) (value + (-0x50))));
  FUN_0035e198(value + (-0x20));
  FUN_0036059c();
}
