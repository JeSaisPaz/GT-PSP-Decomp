/* GT PSP EBOOT 0x0028ff44 - leaf helper */
#include "gen_bulk2_26_d.h"

void fn_str_hbytestream_0028ff44(u32 value, u32 value2, s32 value3, GenObj_26_d_arg3_7d97c8 *object4)
{
  GenFrame_0028ff44 frame;
  s32 state;
  GenObj_26_d_0028ff44_ptr *entry;
  (void) value;
  if (value3 == 0)
  {
    gen_callee_0028fc88(frame.f_1c, gt_ptr_from_u32(value2));
    if (frame.f_1c[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004ae0fc);
    }
    gen_callee_0028fdd4(frame.f_1c[0]);
    gen_callee2_002579ec(frame.f_1c);
  }
  else
    if (value3 == 1)
  {
    entry = GT_LOAD_P(GenObj_26_d_0028ff44_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae08c);
      state = 0;
    }
    else
    {
      (void) state;
    }
    state = GT_LOAD_FN(GenVfn_0028ff44_1, GT_LOAD_P(GenVt_0028ff44_ptr, entry->f_0)->f_d4)(entry);
    if (state != 0)
    {
      gen_callee2_0028fc88(&frame.f_20, value2);
      if (frame.f_20 == 0)
      {
        gen_callee_00257b7c(gen_str_004ae0fc);
      }
      gen_callee_0028fcc8(frame.f_20, object4);
      gen_callee2_002579ec(&frame.f_20);
    }
  }
  return;
}
