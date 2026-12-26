/* GT PSP EBOOT 0x00265654 - leaf helper */
#include "r5_up21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up21_00265654(GenObj_up21_arg0_8b3fb7 *source_object, void *object2)
{
  void *data_ptr;
  data_ptr = callee_002a8af8(gen_arru8_004fb060, object2);
  GT_STORE_P(source_object->f_0_ptr1 , data_ptr);
  if (data_ptr == 0)
  {
    return;
  }
  callee_00265638(data_ptr);
  return;
}
