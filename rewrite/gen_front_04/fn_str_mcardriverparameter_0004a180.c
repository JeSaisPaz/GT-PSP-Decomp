/* GT PSP EBOOT 0x0004a180 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *fn_str_mcardriverparameter_0004a180(u8 *object, u32 value2, s32 value3, GenObj_front_04_arg3_e2e302 *object4)
{
  GenFrame_0004a180 frame;
  void *handle;
  s32 state;
  GenObj_front_04_0004a180_ptr *entry;
  (void) value2;
  gen_callee_233c0a_00049660(frame.f_2c, gt_ptr_from_u32(value2));
  if (frame.f_2c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00499198);
  }
  handle = gen_callee_082a60_000493d8(frame.f_2c[0]);
  gen_callee_5725f3_002579ec(frame.f_2c);
  if (value3 < 1)
  {
    handle = gen_callee_a274db_00092fdc(handle);
    gen_callee_6e05c0_00281b1c(&frame.f_30, handle);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    return gt_ptr_from_u32(gen_callee_3403e7_002579ec(&frame.f_30));
  }
  else
  {
    entry = GT_LOAD_P(GenObj_front_04_0004a180_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499158);
    }
    state = GT_LOAD_FN(GenVfn_0004a180_1, GT_LOAD_P(GenVt_0004a180_ptr, entry->f_0)->f_3c)(entry);
    return gen_callee_7d156d_00092fec(handle, state != 0);
  }
}
