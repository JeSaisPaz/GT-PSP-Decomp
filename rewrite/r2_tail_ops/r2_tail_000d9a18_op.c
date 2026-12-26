/* GT PSP EBOOT 0x000d9a18 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"

u32 r2_tail_000d9a18_op(GenObj_t15_arg0_a89b85 *arg)
{
  GenFrame_000d9a18 frame;
  u8 index;
  s32 status;
  GenObj_t15_000d9a18_ptr *item;
  if (GT_LOAD_P(GenObj_t15_GenObjNest_000d9a18_1, arg->f_130)->f_f == '\0')
  {
    status = r2_fn_a_000e0aa8(GT_LOAD_P(void, arg->f_640_ptr));
    if (status == 0)
    {
      return 1;
    }
    status = r2_fn_000e0a30(GT_LOAD_P(void, arg->f_640_ptr));
    if (status != 0)
    {
      return 1;
    }
    status = r2_fn_a_000d60bc(arg);
    if ((status != 0) && ((status = r2_fn_b_000d22fc((((void *)( arg))) + 4, 0), status == 0)))
    {
      index = GT_LOAD_P(GenObj_t15_GenObjNest_000d9a18_1, arg->f_130)->f_12;
      status = r2_fn_000e2f94(GT_LOAD_P(void, arg->f_640_ptr), 0xffffffff);
      if (status < (((s32)( (index - 1)))))
      {
        return 3;
      }
      if ((arg->f_5c0 == '\0') && ((status = r2_fn_000e2f94(GT_LOAD_P(void, arg->f_640_ptr), 0xffffffff), status < 2)))
      {
        return 1;
      }
    }
    status = r2_fn_000d9984(arg, 0);
    if ((-1) < status)
    {
      item = (((void *)( GT_LOAD_P(void, arg->f_644_ptr)))) + (status * 0xd0);
      r2_fn_000d1d54((((void *)( arg))) + 4, &frame.f_20, &frame.f_1e, frame.f_1c);
      if ((((s32)( (((u32)( frame.f_20)))))) < item->f_0)
      {
        return 2;
      }
      if ((((s32)( (((u32)( frame.f_1e)))))) < item->f_8)
      {
        return 2;
      }
      if ((((s32)( (((u32)( frame.f_1c[0])))))) < item->f_10)
      {
        return 2;
      }
    }
  }
  return 0;
}
