/* GT PSP EBOOT 0x00290758 - leaf helper */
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

GenObj_up76_arg0_533107 *r5_up76_00290758(GenObj_up76_arg0_533107 *source, GenObj_up76_arg1_1ca715 *input)
{
  s32 status;
  void *data_ptr;
  if (((void *) source) != input)
  {
    callee_002741d4(source, input);
    if (source->f_14 != 0)
    {
      callee_8940b3_00331254(source->f_14);
    }
    status = input->f_1c;
    data_ptr = GT_LOAD_P(void, input->f_20);
    source->f_14_u32 = 0;
    source->f_18 = status;
    source->f_1c = status;
    GT_STORE_P(source->f_20_ptr1 , data_ptr);
    if (status != 0)
    {
      data_ptr = callee_0c38ea_00331840(data_ptr, status);
      GT_STORE_P(source->f_14_ptr3 , data_ptr);
      if (input->f_14 != 0)
      {
        callee_f5a33f_00375a88(data_ptr, GT_LOAD_P(void, input->f_14_ptr), input->f_1c_u32);
      }
    }
  }
  return source;
}
