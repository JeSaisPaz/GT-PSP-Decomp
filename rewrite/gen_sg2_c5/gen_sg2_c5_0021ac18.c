/* GT PSP EBOOT 0x0021ac18 - leaf helper */
#include "gen_sg2_c5.h"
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

void *gen_sg2_c5_0021ac18(GenObj_sg2_c5_arg0_927ea5 *value, s32 value2, GenObj_sg2_c5_arg2_f6e147 *object3, s32 *object4, GenObj_sg2_c5_arg2_f6e147 *object5, s32 *object6)
{
  s32 offset;
  void *handle;
  object3->f_0 = 0;
  *object4 = 0;
  object5->f_0 = 0;
  *object6 = 0;
  offset = gen_callee_934bca_002f2ce8(value);
  handle = 0;
  if (offset != 0)
  {
    offset = 0;
    if (value->f_20 != 0)
    {
      offset = value2 - value->f_20;
    }
    value2 = value2 - offset;
    *object4 = value2;
    handle = gen_callee_11d721_003275e0(value2);
    GT_STORE_P(object3->f_0_ptr2 , (void *) handle);
    gen_callee_f5a33f_00375a88(handle, value, *object4);
    handle = (void *) 1;
    if (offset != 0)
    {
      handle = gen_callee_e663e8_00355ac8(offset);
      GT_STORE_P(object5->f_0_ptr2 , (void *) handle);
      *object6 = offset;
      gen_callee_50e2f2_00375a88(GT_LOAD_P(void, object5->f_0_ptr1), ((void *) value) + value2, offset);
      handle = (void *) 1;
    }
  }
  return handle;
}
