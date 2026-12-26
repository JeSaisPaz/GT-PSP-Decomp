/* GT PSP EBOOT 0x00288104 - leaf helper */
#include "r5_up36.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up36_00288104(GenObj_up36_arg0_fc02c3 *source, GenObj_up36_arg1_2de5d7 *source_object)
{
  u32 flags;
  GenObj_up36_00288104_tmp2 *node;
  node = GT_LOAD_P(GenObj_up36_00288104_tmp2, source_object->f_0);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004adc98);
  }
  flags = source->f_78;
  callee_003815e0(((void *) node) + 0x10, ((void *) source) + 0x74);
  node->f_14 = flags;
  return;
}
