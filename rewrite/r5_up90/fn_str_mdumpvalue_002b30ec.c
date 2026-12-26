/* GT PSP EBOOT 0x002b30ec - leaf helper */
#include "r5_up90.h"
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

void fn_str_mdumpvalue_002b30ec(GenObj_up90_arg0_245ce5 *source, GenObj_up90_arg1_ee24b6 *source_object)
{
  s32 byte_position;
  GenObj_up90_002b30ec_tmp2 *node;
  node = GT_LOAD_P(GenObj_up90_002b30ec_tmp2, source_object->f_0);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004b0274);
  }
  node->f_10 = 1;
  node = (void *) GT_LOAD_P(void, source->f_18_ptr);
  if (node == GT_LOAD_P(void, source->f_1c))
  {
    callee_00437bb8(((void *) source) + 0x14, node, source_object);
    return;
  }
  byte_position = 0;
  if (node != 0)
  {
    callee_002b2f6c(node, source_object);
    byte_position = source->f_18;
  }
  source->f_18 = byte_position + 4;
  return;
}
