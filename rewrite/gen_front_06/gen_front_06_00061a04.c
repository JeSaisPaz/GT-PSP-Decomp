/* GT PSP EBOOT 0x00061a04 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00061a04(GenObj_front_06_arg0_1f2f9e *object, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6)
{
  s32 offset;
  s32 state;
  u32 result;
  GenObj_front_06_00061a04_tmp4 *entry;
  s32 offset2;
  entry = ((void *) GT_LOAD_P(GenObj_front_06_00061a04_tmp4, object->f_0)) + 0x3f80;
  state = gen_callee_b26dc8_0008d608(entry);
  result = 0;
  if (state != 0)
  {
    state = gen_callee_81b7e9_0008d544(entry);
    result = 0;
    if (state != 0)
    {
      result = gen_callee_ea86a0_0008d5c8(entry);
      state = gen_callee_b0d1f1_0008bde4(result);
      if (state < 3)
      {
        state = 3;
      }
      entry = GT_LOAD_P(GenObj_front_06_00061a04_tmp4, object->f_0);
      if (value2 == 0)
      {
        value2 = entry->f_68;
      }
      if (value3 == 0)
      {
        value3 = entry->f_6c;
      }
      if (value4 == 0)
      {
        value4 = entry->f_70;
      }
      if (value5 == 0)
      {
        value5 = entry->f_74;
      }
      if (value6 == 0)
      {
        value6 = entry->f_88;
      }
      value3 = state * value3;
      offset2 = entry->f_78;
      result = entry->f_84;
      offset = entry->f_7c * state;
      gen_callee_f0675e_000606e4(object, state, value3, value4, offset, entry->f_80);
      gen_callee_ec1525_000619d0(object, state, value5, result);
      gen_callee_8976df_0005f5cc(object, value2 - value3, offset2 - offset);
      gen_callee_f65d74_0005f8a8(object, value6);
      gen_callee_c8f494_000d48a8(GT_LOAD_P(GenObj_front_06_00061a04_tmp4, object->f_0)->f_5ac, value2 - value3, value3, value4, value5, value6, state);
      gen_callee_7aef6e_0008e1d8(((void *) GT_LOAD_P(GenObj_front_06_00061a04_tmp4, object->f_0)) + 0x3f80);
      result = 1;
    }
  }
  return result;
}
