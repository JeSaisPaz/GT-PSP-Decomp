/* GT PSP EBOOT 0x003fada4 - leaf helper */
#include "gen_bulk2_3d_l.h"

void gen_3d_l_003fada4(u32 value, GenObj_3d_l_arg1_2b8b0c *value2)
{
  void *handle;
  while (value2 != 0)
  {
    gen_3d_l_003fada4(value, GT_LOAD_P(void, value2->f_c));
    handle = GT_LOAD_P(void, value2->f_8);
    gen_callee_002579ec(((void *) value2) + 0x14);
    gen_callee_00265d68(((void *) value2) + 0x10);
    gen_callee_00257c54(value2, 0x18, 4);
    value2 = handle;
  }

  return;
}
