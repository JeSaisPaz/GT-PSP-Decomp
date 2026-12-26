/* GT PSP EBOOT 0x00013ebc - leaf helper */
#include "gen_sg2_b1.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void *gen_sg2_b1_00013ebc(u32 value, GenObj_sg2_b1_arg1_f03fae *object2)
{
  void *handle;
  void *handle2;
  GenObj_sg2_b1_00013ebc_ptr *entry;
  (void) value;
  handle = gen_callee_631754_00013a54(value);
  entry = GT_LOAD_P(GenObj_sg2_b1_00013ebc_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00494d34);
  }
  handle2 = (void *) GT_LOAD_FN(GenVfn_00013ebc_1, GT_LOAD_P(GenVt_00013ebc_ptr, entry->f_0)->f_dc)(entry, 0);
  return gen_callee_73a5a9_00013c2c(handle, handle2);
}
