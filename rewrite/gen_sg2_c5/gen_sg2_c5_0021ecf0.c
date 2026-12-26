/* GT PSP EBOOT 0x0021ecf0 - leaf helper */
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

void gen_sg2_c5_0021ecf0(u8 *object, u32 value2, s32 value3, GenObj_sg2_c5_arg3_97ae5c *object4, u32 value5, s32 value6)
{
  GenFrame_0021ecf0 frame;
  void *handle;
  s32 state;
  float *handle2;
  GenObj_sg2_c5_0021ecf0_ptr *entry;
  float fvalue;
  (void) value2;
  frame.f_3c[0] = 0.0f;
  frame.f_3c[1] = 0.0f;
  frame.f_3c[2] = 0.0f;
  frame.f_3c[3] = 0.0f;
  frame.f_3c[4] = 0.0f;
  handle = gen_callee_cb1b50_002b82b8(value5);
  if (handle != 0)
  {
    state = gen_callee_221c2d_002b8608(handle, frame.f_3c);
    if (state != 0)
    {
      if (value3 < 1)
      {
        gen_callee_3d8a37_00283eec(&frame.f_40, GenBitsF32(*((u32 *) (((u8 *) frame.f_3c) + value6))));
        if (((void *) object) != (&frame.f_40))
        {
          gen_callee_a4acde_00257ad8(object, frame.f_40);
        }
        gen_callee_3403e7_002579ec(&frame.f_40);
      }
      else
      {
        entry = GT_LOAD_P(GenObj_sg2_c5_0021ecf0_ptr, object4->f_0);
        if (entry == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a6a48);
          state = 0;
        }
        else
        {
          (void) state;
        }
        fvalue = (float) GT_LOAD_FN(GenVfn_0021ecf0_1, GT_LOAD_P(GenVt_0021ecf0_ptr, entry->f_0)->f_54)(entry);
        handle2 = (float *) (((u8 *) frame.f_3c) + value6);
        if (fvalue != (*handle2))
        {
          *handle2 = fvalue;
          gen_callee_445ec6_002b7e30(handle, frame.f_3c);
        }
      }
    }
  }
  return;
}
