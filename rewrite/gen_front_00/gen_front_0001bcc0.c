/* GT PSP EBOOT 0x0001bcc0 - leaf helper */
#include "gen_front_00.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0001bcc0(u32 value, s32 value2, GenObj_front_arg2_cd6097 *object3)
{
  GenFrame_0001bcc0 frame;
  u32 result;
  GenObj_front_0001bcc0_ptr *entry;
  (void) value;
  if (2 < value2)
  {
    entry = GT_LOAD_P(GenObj_front_0001bcc0_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00495294);
    }
    result = GT_LOAD_FN(GenVfn_0001bcc0_1, GT_LOAD_P(GenVt_0001bcc0_ptr, entry->f_0)->f_3c)(entry);
    entry = GT_LOAD_P(GenObj_front_0001bcc0_ptr, object3->f_4);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00495294);
    }
    frame.f_20 = GT_LOAD_FN(GenVfn_0001bcc0_1, GT_LOAD_P(GenVt_0001bcc0_ptr, entry->f_0)->f_50)(entry);
    entry = GT_LOAD_P(GenObj_front_0001bcc0_ptr, object3->f_8);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00495294);
    }
    frame.f_18 = gt_fpu_bits(GT_LOAD_FN(GenVfn_0001bcc0_1_f, GT_LOAD_P(GenVt_0001bcc0_ptr, entry->f_0)->f_54)(entry));
    frame.f_14 = result;
    gen_callee_0001bb28(result, &frame.f_20);
  }
  return;
}
