/* GT PSP EBOOT 0x00032014 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_00032014(u8 *object, u32 value2, s32 value3, GenObj_front02_arg3_f7f6be *object4)
{
  GenFrame_00032014 frame;
  GenObj_front02_00032014_ptr *entry;
  float fvalue;
  (void) value2;
  if (value3 < 1)
  {
    fvalue = gen_callee_0010cc48();
    gen_callee2_00283eec(frame.f_20, fvalue);
    if (((void *) object) != frame.f_20)
    {
      gen_callee3_00257ad8(object, frame.f_20[0]);
    }
    gen_callee_002579ec(frame.f_20);
  }
  else
  {
    entry = GT_LOAD_P(GenObj_front02_00032014_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00497798);
    }
    fvalue = GT_LOAD_FN(GenVfn_00032014_1, GT_LOAD_P(GenVt_00032014_ptr, entry->f_0)->f_54)(entry);
    gen_callee_0010cc54(fvalue);
  }
  return;
}
