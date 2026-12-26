/* GT PSP EBOOT 0x00342ed8 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

s32 gen_33_a_nt_00342ed8(GenObj_33_a_nt_arg0_a3991e *object, u16 value2)
{
  s32 state;
  GenObj_33_a_nt_00342ed8_ptr *entry;
  s32 word;
  u8 *base = (u8 *) object;
  u8 *entry_base;
  word = -1;
  if (((*(u8 *) (void *) &object->f_8c) != 0) && ((state = gen_callee_00476e10(base + 0x70, value2, 0x2000, 0), (-1) < state)))
  {
    entry = GT_LOAD_FN(GenVfn_00342ed8_1, GT_LOAD_P(GenVt_00342ed8_object, object->f_0)->f_a0)(object, 0);
    entry->f_0 = state;
    entry_base = (u8 *) entry;
    gen_callee2_0033b8c0(entry_base + 4, base + 0x70);
    gen_callee_0033ba3c(entry_base + 4, value2);
    entry->f_30 = 1;
    entry->f_32 = 1;
    gen_callee_00342904(object, entry);
    word = entry->f_0;
  }
  return word;
}
