/* GT PSP EBOOT 0x002b6b9c - leaf helper */
#include "r5_up94.h"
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

u32 r5_up94_002b6b9c(GenObj_up94_arg0_78e49d *source, GenObj_up94_arg1_eb2664 *input)
{
  void *data_ptr;
  data_ptr = ((void *) source) + 0x14;
  callee_209f0e_00330888(data_ptr);
  if (input->f_10 == '\0')
  {
    input->f_10 = 1;
    if (GT_LOAD_P(GenObj_up94_arg1_eb2664, source->f_48) == 0)
    {
      GT_STORE_P(source->f_44_ptr1 , input);
    }
    else
    {
      GT_STORE_P(GT_LOAD_P(GenObj_up94_arg1_eb2664, source->f_48)->f_4 , input);
    }
    GT_STORE_P(source->f_48_ptr1 , input);
    callee_00324be8(data_ptr);
  }
  return callee_a00204_00330b24(data_ptr);
}
