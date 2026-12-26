/* GT PSP EBOOT 0x00000fe8 - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_00000fe8(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_data_004ddf28 = gt_u32_from_ptr((const void *) gen_func_00125ad0);
    GT_STORE_P(gen_ptr_004ddf20 , GT_LOAD_P(void, gen_ptr_00570f48));
    GT_STORE_P(gen_ptr_00570f48 , (void *) gen_arru8_004ddf20);
    GT_STORE_P(gen_ptr_004ddf24 , (void *) gen_arru8_004ddf20);
  }
  return;
}
