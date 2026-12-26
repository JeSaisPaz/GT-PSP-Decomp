/* GT PSP EBOOT 0x00031218 - leaf helper */
#include "gen_sg2_c1.h"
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

void *fn_str_morganizer_00031218(GenObj_sg2_c1_arg0_69b8b7 *value)
{
  void *handle;
  s32 state;
  float fvalue;
  float fvalue2;
  handle = (void *) 1;
  if ((value->f_60 & 0x40000) != 0)
  {
    state = value->f_7c;
    if (state == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00497580);
    }
    handle = gen_callee_f66162_000254d0(state);
    gen_callee_a5bd18_0005b068(value->f_84, handle, value->f_81);
    fvalue = (float) gen_callee_266980_0005b07c(handle);
    fvalue2 = 1.0f;
    fvalue = GenSubF(1.0f, fvalue);
    if (value->f_78 != 0)
    {
      gen_callee_4cf5b6_00163538(fvalue, gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0x78))));
    }
    handle = 0;
    if (value->f_80 == '\0')
    {
      if (value->f_81 == '\0')
      {
        handle = (void *) 1;
        if (!((fvalue2) <= (fvalue)))
        {
          handle = 0;
        }
      }
      else
      {
        handle = (void *) 1;
        if (!((fvalue) <= (0.0f)))
        {
          handle = 0;
        }
      }
    }
  }
  return handle;
}
