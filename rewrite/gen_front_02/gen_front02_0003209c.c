/* GT PSP EBOOT 0x0003209c - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_0003209c(u8 *object, u32 value2, s32 value3, GenObj_front02_arg3_b600c9 *object4)
{
  GenFrame_0003209c frame;
  GenObj_front02_0003209c_ptr *entry;
  float fvalue;
  (void) value2;
  if (value3 < 1)
  {
    fvalue = gen_callee_0010cc60();
    gen_callee2_00283eec(frame.f_20, fvalue);
    if (((void *) object) != frame.f_20)
    {
      gen_callee3_00257ad8(object, frame.f_20[0]);
    }
    gen_callee_002579ec(frame.f_20);
  }
  else
  {
    entry = GT_LOAD_P(GenObj_front02_0003209c_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00497798);
    }
    fvalue = GT_LOAD_FN(GenVfn_0003209c_1, GT_LOAD_P(GenVt_0003209c_ptr, entry->f_0)->f_54)(entry);
    gen_callee_0010cc3c(fvalue);
  }
  return;
}
