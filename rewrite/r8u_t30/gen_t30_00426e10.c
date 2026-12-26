/* GT PSP EBOOT 0x00426e10 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_00426e10(u32 value, GenObj_t30_arg1_2b8b0c *value2)
{
  void *handle;
  while (value2 != 0)
  {
    gen_t30_00426e10(value, (void *) GT_LOAD_P(void, value2->f_c));
    handle = GT_LOAD_P(void, value2->f_8);
    gen_callee3_002579ec(((void *) value2) + 0x14);
    gen_callee_00265d68(((void *) value2) + 0x10);
    gen_callee_00257c54(value2, 0x18, 4);
    value2 = handle;
  }

  return;
}
