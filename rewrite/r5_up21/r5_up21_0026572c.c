/* GT PSP EBOOT 0x0026572c - leaf helper */
#include "r5_up21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up21_0026572c(GenObj_up21_arg1_8b3fb7 *source_object, GenObj_up21_arg1_8b3fb7 *target_object)
{
  void *data_ptr;
  data_ptr = GT_LOAD_P(void, target_object->f_0);
  GT_STORE_P(source_object->f_0_ptr1 , data_ptr);
  if (data_ptr == 0)
  {
    return;
  }
  callee_00265638(data_ptr);
  return;
}
