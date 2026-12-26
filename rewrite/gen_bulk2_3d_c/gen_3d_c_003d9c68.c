/* GT PSP EBOOT 0x003d9c68 - destroy each non-empty entry in a range */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003d9c68(GenObj_3d_c_arg0_eb104c *first, void *end_raw)
{
  u8 release_context[16];
  u32 *first_field;
  while ((void *)first != end_raw)
  {
    gen_callee_003d97d8(first->f_4, first->f_8, release_context);
    first_field = &first->f_4;
    first = (void *)((u8 *)first + 0x10);
    if (*first_field != 0)
    {
      gen_callee_00331254(*first_field);
    }
  }
  return;
}
