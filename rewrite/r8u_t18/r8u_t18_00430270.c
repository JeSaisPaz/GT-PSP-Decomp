/* GT PSP EBOOT 0x00430270 - leaf helper */
#include "r8u_t18.h"

void r8u_t18_00430270(u32 value, u32 value2, GenObj_t18_arg2_89dbc6 *object3)
{
  GenFrame_00430270 frame;
  s32 state;
  GenObj_t18_00430270_ptr *entry;
  s32 offset;
  (void) value;
  entry = GT_LOAD_P(GenObj_t18_00430270_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004af0b8);
  }
  state = GT_LOAD_FN(GenVfn_00430270_1, GT_LOAD_P(GenVt_00430270_ptr, entry->f_0)->f_7c)(entry);
  gen_callee_0042da00(value2, state);
  if (state != 0)
  {
    entry = GT_LOAD_P(GenObj_t18_00430270_ptr, object3->f_0);
    offset = 0;
    while (1)
    {
      if (entry == 0)
      {
        gen_callee_00257b7c(gen_str_004af0b8);
      }
      GT_LOAD_FN(GenVfn_00430270_2, GT_LOAD_P(GenVt_00430270_ptr, entry->f_0)->f_84)(frame.f_30, entry, offset);
      gen_callee_00430248(value2, frame.f_30);
      gen_callee_002579ec(frame.f_30);
      if (state == (offset + 1))
        break;
      entry = GT_LOAD_P(GenObj_t18_00430270_ptr, object3->f_0);
      offset = offset + 1;
    }

  }
  return;
}
