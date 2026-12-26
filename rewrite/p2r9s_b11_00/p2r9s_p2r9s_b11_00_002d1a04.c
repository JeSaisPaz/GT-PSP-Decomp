/* GT PSP EBOOT 0x002d1a04 - leaf helper */
#include "p2r9s_b11_00.h"
#include "../include/gt_fpu.h"
void p2r9s_p2r9s_b11_00_002d1a04(Arg0Object_bbc322 *value, s32 value2)
{
  LocalView_p2r9s_b11_00_002d1a04_tmp *object_ptr;
  s32 state;
  float value_f;
  object_ptr = ((void *) value) + (value2 * 0x10);
  state = GT_LOAD_P(LocalView_p2r9s_b11_00_NestedView_002d1a04_1, object_ptr->ptr_4)->s32_4;
  if (state < 0)
  {
    return;
  }
  value_f = object_ptr->f32_10;
  FUN_002dc520(GenMulF(value_f, value->f32_104), state);
  FUN_002dc620(GenMulF(value_f, value->f32_108), state);
  GT_LOAD_FN(FnPtr_002d1a04_gen_ptr_004dba84, gen_ptr_004dba84)(GenMulF(value->f32_30, 0.25f), state);
  fn_str_setpitch_002dc6b8(GenMulF(object_ptr->f32_c, value->f32_38), state);
  return;
}
