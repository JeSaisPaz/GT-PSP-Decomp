/* GT PSP EBOOT 0x002906c4 - leaf helper */
#include "r5_up76.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up76_002906c4(GenObj_up76_arg0_8a40ff *source_object, GenObj_up76_arg1_1ca715 *source)
{
  s32 status;
  void *data_ptr;
  callee_002742d8(source_object, source);
  status = source->f_1c;
  data_ptr = GT_LOAD_P(void, source->f_20);
  GT_STORE_P(source_object->f_0 , gen_tbl_004ba0e0);
  source_object->f_14 = 0;
  source_object->f_18 = status;
  source_object->f_1c = status;
  GT_STORE_P(source_object->f_20_ptr1 , data_ptr);
  if (status != 0)
  {
    data_ptr = callee_0c38ea_00331840(data_ptr, status);
    GT_STORE_P(source_object->f_14_ptr2 , data_ptr);
    if (source->f_14 != 0)
    {
      callee_f5a33f_00375a88(data_ptr, GT_LOAD_P(void, source->f_14_ptr), source->f_1c_u32);
      return;
    }
  }
  return;
}
