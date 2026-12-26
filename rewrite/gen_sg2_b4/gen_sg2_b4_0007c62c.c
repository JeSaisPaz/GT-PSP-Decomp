/* GT PSP EBOOT 0x0007c62c - leaf helper */
#include "gen_sg2_b4.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b4_0007c62c(GenObj_sg2_b4_arg0_f639ac *value, GenObj_sg2_b4_arg1_3f36b3 *object2)
{
  GenFrame_0007c62c frame;
  s32 state;
  GenObj_sg2_b4_0007c62c_ptr *entry;
  GenObj_sg2_b4_0007c62c_tmp2 *entry2;
  u32 result;
  s32 state2;
  entry2 = (void *) GT_LOAD_P(GenObj_sg2_b4_0007c62c_ptr, value->f_c);
  result = value->f_8;
  if ((entry2->f_38 << 0x1e) < 0)
  {
    state = gen_callee_72e781_00067120(gt_ptr_from_u32(result));
    if (state != 0)
    {
      return;
    }
    state = gen_callee_001723_00067aec(result);
    if (state != 0)
    {
      return;
    }
    entry2->f_38_u32 = entry2->f_38_u32 & 0xfffffffd;
  }
  if ((GT_LOAD_P(GenObj_sg2_b4_0007c62c_ptr, value->f_c)->f_30 != 0) && ((state2 = gen_callee_40014e_000f8080(gt_ptr_from_u32(*((u32 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0xc)))) + 0x30)))), state2 != 0)))
  {
    state2 = GT_LOAD_FN(GenVfn_0007c62c_1, GT_LOAD_P(GenVt_0007c62c_object2, object2->f_0)->f_24)(object2);
    state = gen_callee_6bc677_00067038(value->f_8, 0);
    if ((state2 != 0) && (state != 0))
    {
      gen_callee_b20c02_00083074(frame.f_30, state);
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_0007c62c_ptr, value->f_c)->f_30_ptr);
      GT_LOAD_FN(GenVfn_0007c62c_2, GT_LOAD_P(GenVt_0007c62c_ptr, entry->f_0)->f_c)(entry, state2, (GenObj_sg2_b4_GenObjNest_0007c62c_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0007c62c_ptr, value->f_c)) + 32), frame.f_30);
    }
  }
  return;
}
