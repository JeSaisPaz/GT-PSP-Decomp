/* GT PSP EBOOT 0x00282f58 - leaf helper */
#include "r5_up30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 fn_str_hfunctionobject_00282f58(GenObj_up30_arg0_5c4f79 *value, GenObj_up30_arg1_bcca14 *object2)
{
  GenObj_up30_arg0_5c4f79 *entry;
  entry = GT_LOAD_P(GenObj_up30_arg0_5c4f79, object2->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004ad8b4);
  }
  return (u8) (value->f_14 == entry->f_14);
}
