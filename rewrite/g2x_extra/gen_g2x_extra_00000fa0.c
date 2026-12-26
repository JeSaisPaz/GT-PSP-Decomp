/* GT PSP EBOOT 0x00000fa0 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00000fa0(s32 value, s32 value2)
{
  u32 *aux_ptr;
  aux_ptr = GT_LOAD_P(void, gen_ptr_00570f44);
  if ((value == 1) && (value2 == 0xffff))
  {
    GT_STORE_P(gen_ptr_00570f44 , (void *) gen_arru8_004ddf18);
    GT_STORE_P(gen_ptr_004ddf18 , aux_ptr);
    GT_STORE_P(gen_ptr_004ddf1c , (void *) gen_arru8_0056518c);
  }
  return;
}
