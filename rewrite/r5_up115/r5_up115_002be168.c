/* GT PSP EBOOT 0x002be168 - leaf helper */
#include "r5_up115.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

GenObj_up115_arg0_e55832 *r5_up115_002be168(GenObj_up115_arg0_e55832 *source_object, void *source)
{
  void *data_ptr;
  GenObj_up115_002be168_ptr *node;
  data_ptr = callee_0035e344(0x44);
  callee_7034eb_002bdeac(data_ptr, source);
  GT_STORE_P(source_object->f_0_ptr1 , data_ptr);
  node = callee_0035e344(0x10);
  node->f_4 = 1;
  GT_STORE_P(node->f_c_ptr1 , data_ptr);
  GT_STORE_P(node->f_0 , gen_tbl_004d25d8);
  node->f_8 = 1;
  GT_STORE_P(source_object->f_4_ptr1 , node);
  callee_aceece_0038a380(&source_object->f_4, data_ptr, data_ptr);
  return source_object;
}
