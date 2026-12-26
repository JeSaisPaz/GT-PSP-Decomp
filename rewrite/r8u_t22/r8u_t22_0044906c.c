/* GT PSP EBOOT 0x0044906c - leaf helper */
#include "r8u_t22.h"

void *r8u_t22_0044906c(GenObj_t22_arg0_9b69ff *value)
{
  GenObj_t22_0044906c_ptr *entry;
  u32 word;
  entry = gen_callee_0035e344(0x10);
  GT_STORE_P(entry->f_0 , gen_tbl_004d52c8);
  word = value->f_c;
  entry->f_8 = value->f_8;
  entry->f_c = word;
  return entry;
}
