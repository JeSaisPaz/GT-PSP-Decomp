/* GT PSP EBOOT 0x0021b328 - leaf helper */
#include "gen_sg2_b6.h"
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

void gen_sg2_b6_0021b328(u8 *object, s32 value2, GenObj_sg2_b6_arg2_af1fad *object3)
{
  GenFrame_0021b328 frame;
  void *handle;
  u32 result;
  u32 *handle2;
  s32 word;
  GenObj_sg2_b6_0021b328_ptr2 *entry;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_sg2_b6_0021b328_ptr2, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6480);
      word = 0;
    }
    else
    {
      (void) word;
    }
    handle = (void *) GT_LOAD_FN(GenVfn_0021b328_1, GT_LOAD_P(GenVt_0021b328_ptr2, entry->f_0)->f_dc)(entry, 0);
    entry = GT_LOAD_P(GenObj_sg2_b6_0021b328_ptr2, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6480);
    }
    result = GT_LOAD_FN(GenVfn_0021b328_2, GT_LOAD_P(GenVt_0021b328_ptr2, entry->f_0)->f_d8)(entry);
    GT_STORE_P(frame.f_4c , 0);
    frame.f_48 = 0;
    frame.f_44 = 0;
    frame.f_40 = 0;
    gen_callee_5b80e0_fixa93aea_0021ac18(handle, result, &frame.f_4c, &frame.f_48, &frame.f_44, &frame.f_40);
    handle = GT_LOAD_P(void, frame.f_4c);
    gen_callee_843cf6_fix614b70_002f371c(GT_LOAD_P(void, frame.f_4c), frame.f_44);
    gen_callee_94c56d_002f3b0c(handle, 0xffffffff);
    gen_callee_eedbb6_00272aac(&frame.f_3c, gen_arrs32_004f2ed8);
    gen_callee_ffb4f8_00240d9c(frame.f_30, handle, frame.f_48, 0);
    if ((&frame.f_3c) != frame.f_30)
    {
      gen_callee_421647_00257ad8(&frame.f_3c, frame.f_30[0]);
    }
    gen_callee_3403e7_002579ec(frame.f_30);
    gen_callee_eedbb6_00272aac(&frame.f_38, gen_arrs32_004f2ed8);
    gen_callee_f126fe_00240d9c(frame.f_30, frame.f_44, frame.f_40, 0);
    if ((&frame.f_38) != frame.f_30)
    {
      gen_callee_421647_00257ad8(&frame.f_38, frame.f_30[0]);
    }
    gen_callee_3403e7_002579ec(frame.f_30);
    gen_callee_5d08f7_00267a44(frame.f_34);
    handle2 = gen_callee_b63ae2_00267be8(frame.f_34, gen_str_004a6624);
    if (handle2 != (&frame.f_3c))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_3c);
    }
    handle2 = gen_callee_b63ae2_00267be8(frame.f_34, gen_arru8_004a662c);
    if (handle2 != (&frame.f_38))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_38);
    }
    gen_callee_0ea806_00272abc(&frame.f_50, frame.f_34);
    if (((void *) object) != (&frame.f_50))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_50);
    }
    gen_callee_3403e7_002579ec(&frame.f_50);
    gen_callee_3403e7_002579ec(frame.f_34);
    gen_callee_3403e7_002579ec(&frame.f_38);
    gen_callee_3403e7_002579ec(&frame.f_3c);
  }
  return;
}
