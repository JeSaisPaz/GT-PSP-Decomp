/* GT PSP EBOOT 0x00344814 - leaf helper */
#include "gen_bulk2_33_b.h"

u32 gen_33_b_00344814(GenObj_33_b_arg0_f843bd *object, u32 value2)
{
  GenObj_33_b_00344814_tmp *entry;
  u32 result;
  entry = GT_LOAD_P(GenObj_33_b_00344814_tmp, object->f_0);
  if (entry == 0)
  {
    return 0;
  }
  result = gen_callee_00373c14(value2, ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) entry))))))))))))) + 0x10, entry->f_c, 0x10, gen_code_0034480c);
  return result;
}
