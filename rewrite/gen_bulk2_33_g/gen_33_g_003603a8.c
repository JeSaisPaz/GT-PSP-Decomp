/* GT PSP EBOOT 0x003603a8 - leaf helper */
#include "gen_bulk2_33_g.h"

u32 gen_33_g_003603a8(GenObj_33_g_arg0_30506e *object)
{
  s8 offset;
  GenObj_33_g_003603a8_ptr *entry;
  if (object->f_0 != '\0')
  {
    return 0;
  }
  offset = object->f_1;
  object->f_1 = offset + '\x01';
  if (offset != '\0')
  {
    entry = gen_callee_0035de98(4);
    GT_STORE_P(entry->f_0 , gen_tbl_004d80d0);
    gen_callee_0035e498(entry, gen_tbl_004d8098, gt_u32_from_ptr((const void *)gen_func_00360364));
  }
  return 1;
}
