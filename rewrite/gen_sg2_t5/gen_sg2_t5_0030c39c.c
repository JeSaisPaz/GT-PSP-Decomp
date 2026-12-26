/* GT PSP EBOOT 0x0030c39c - leaf helper */
#include "gen_sg2_t5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void gen_sg2_t5_0030c39c(GenObj_sg2_t5_arg0_906a28 *object)
{
  u32 result;
  GenObj_sg2_t5_0030c39c_tmp2 *entry;
  result = GT_LOAD_FN(GenVfn_0030c39c_1, GT_LOAD_P(GenVt_0030c39c_object, object->f_0)->f_10)(object);
  entry = gen_callee_b2a667_00317900(((void *) object) + 0x94, result);
  GT_STORE_P(object->f_90_ptr1 , entry);
  GT_STORE_P(entry->f_8_ptr1 , object);
  GT_STORE_P(GT_LOAD_P(GenObj_sg2_t5_0030c39c_tmp2, object->f_90)->f_4_ptr2 , (void *) gen_func_0030c2d0);
  return;
}
