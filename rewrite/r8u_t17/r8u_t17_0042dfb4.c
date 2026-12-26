/* GT PSP EBOOT 0x0042dfb4 - leaf helper */
#include "r8u_t17.h"

void *r8u_t17_0042dfb4(u32 value, GenObj_t17_arg1_66229b *value2, GenObj_t17_arg2_f98c70 *object3)
{
  u32 result;
  u32 result2;
  GenObj_t17_0042dfb4_ptr *entry;
  (void) value;
  entry = GT_LOAD_P(GenObj_t17_0042dfb4_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004af0b8);
  }
  result = GT_LOAD_FN(GenVfn_0042dfb4_1, GT_LOAD_P(GenVt_0042dfb4_ptr, entry->f_0)->f_d8)(entry);
  gen_callee_0042da00(value2, result);
  entry = GT_LOAD_P(GenObj_t17_0042dfb4_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004af0b8);
  }
  result2 = GT_LOAD_FN(GenVfn_0042dfb4_2, GT_LOAD_P(GenVt_0042dfb4_ptr, entry->f_0)->f_dc)(entry, 0);
  entry = GT_LOAD_P(GenObj_t17_0042dfb4_ptr, value2->f_4);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004af0b0);
  }
  return GT_LOAD_FN(GenVfn_0042dfb4_3, GT_LOAD_P(GenVt_0042dfb4_ptr, entry->f_0)->f_10c)(entry, result2, result);
}
