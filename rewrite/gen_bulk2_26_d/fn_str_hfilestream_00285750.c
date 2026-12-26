/* GT PSP EBOOT 0x00285750 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 fn_str_hfilestream_00285750(u32 *object, u32 value2, s32 value3, GenObj_26_d_arg3_afb961 *object4)
{
  GenFrame_00285750 frame;
  u32 result;
  s32 state;
  GenObj_26_d_00285750_ptr *entry;
  (void) value2;
  if (value3 == 2)
  {
    gen_callee_002850dc(&frame.f_34, gt_ptr_from_u32(value2));
    if (frame.f_34 == 0)
    {
      gen_callee_00257b7c(gen_str_004ada54);
      entry = GT_LOAD_P(GenObj_26_d_00285750_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_26_d_00285750_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ad9dc);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00285750_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00285750_1, GT_LOAD_P(GenVt_00285750_ptr, entry->f_0)->f_c)(&frame.f_38, entry);
    entry = GT_LOAD_P(GenObj_26_d_00285750_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ad9dc);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00285750_ptr, entry->f_0);
    }
    result = GT_LOAD_FN(GenVfn_00285750_2, GT_LOAD_P(GenVt_00285750_ptr, entry->f_0)->f_3c)(entry);
    result = gen_callee_0028517c(frame.f_34, &frame.f_38, result);
    gen_callee2_00293a6c(frame.f_30, result);
    if (object != frame.f_30)
    {
      gen_callee_00257ad8(object, frame.f_30[0]);
    }
    gen_callee_002579ec(frame.f_30);
    if (((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_38) + (-0xc), frame.f_40);
    }
    return gen_callee2_002579ec(&frame.f_34);
  }
  else
  {
    gen_callee2_00293a6c(&frame.f_3c, 0);
    if (object != (&frame.f_3c))
    {
      gen_callee_00257ad8(object, frame.f_3c);
    }
    return gen_callee_002579ec(&frame.f_3c);
  }
}
