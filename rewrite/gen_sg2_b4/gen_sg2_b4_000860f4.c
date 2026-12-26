/* GT PSP EBOOT 0x000860f4 - leaf helper */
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

void gen_sg2_b4_000860f4(GenObj_sg2_b4_arg0_5428b9 *object, u32 value2, GenObj_sg2_b4_arg2_c0601a *object3, u32 value4)
{
  GenFrame_000860f4 frame;
  s32 state;
  GenObj_sg2_b4_000860f4_ptr *entry;
  state = GT_LOAD_FN(GenVfn_000860f4_1, GT_LOAD_P(GenVt_000860f4_object3, object3->f_0)->f_78)(object3, gt_ptr_from_u32(value2), object3);
  if (state != 0)
  {
    GT_STORE_P(frame.f_90 , GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_000860f4_ptr, object->f_0)->f_0_ptr1));
    frame.f_8c = 0;
    frame.f_94 = ((u32 *) GT_LOAD_P(GenObj_sg2_b4_000860f4_ptr, object->f_0))[1];
    frame.f_a0 = gen_data_00485a74;
    frame.f_9c = gen_data_00485a78;
    frame.f_98 = 0;
    gen_callee_cf8af0_003a6464(&frame.f_60, value2, object3, value4, &frame.f_a0);
    frame.f_88 = frame.f_60;
    frame.f_84 = frame.f_5c;
    frame.f_80 = frame.f_58;
    frame.f_7c = frame.f_54;
    frame.f_78 = frame.f_50;
    gen_callee_e78e70_003a693c(&frame.f_40, &frame.f_90, &frame.f_98, &frame.f_88);
    frame.f_74 = frame.f_40;
    frame.f_70 = frame.f_3c;
    frame.f_6c = frame.f_38;
    frame.f_68 = frame.f_34;
    frame.f_64 = frame.f_30;
  }
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_000860f4_ptr, object->f_0)->f_10_ptr1);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000860f4_2, GT_LOAD_P(GenVt_000860f4_ptr, entry->f_0)->f_8)(entry, value2, object3, value4);
  return;
}
