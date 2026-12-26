/* GT PSP EBOOT 0x003f513c - leaf helper */
#include "gen_bulk2_3d_k.h"

void gen_3d_k_003f513c(u32 value, GenObj_3d_k_arg1_2b8b0c *value2)
{
  void *handle;
  while (value2 != 0)
  {
    gen_3d_k_003f513c(value, GT_LOAD_P(void, value2->f_c));
    handle = GT_LOAD_P(void, value2->f_8);
    gen_callee_00257c54(value2, 0x18, 4);
    value2 = handle;
  }

  return;
}
