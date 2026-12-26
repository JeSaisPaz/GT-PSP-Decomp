/* GT PSP EBOOT 0x0021b174 - leaf helper */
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

void gen_sg2_b6_0021b174(u32 value, s32 value2, GenObj_sg2_b6_arg2_1baae0 *object3)
{
  GenFrame_0021b174 frame;
  u32 result;
  GT_PTR32(s32) *handle;
  void *handle2;
  s32 *handle3;
  GenVt_0021b174_object3 *entry;
  (void) value;
  if (0 < value2)
  {
    handle2 = GT_LOAD_P(void, *((GT_PTR32(void) *) object3));
    if (handle2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6480);
    }
    result = gen_callee_815aec_0027ced0();
    handle2 = gen_callee_2796d8_00272f20(handle2, result);
    if (handle2 != 0)
    {
      gen_callee_0dcdde_00267a34(frame.f_30, object3);
      handle2 = gen_callee_7d5ccc_00267e64(frame.f_30, gen_str_004a6624);
      if (handle2 != 0)
      {
        handle2 = gen_callee_7d5ccc_00267e64(frame.f_30, gen_arru8_004a662c);
        if (handle2 != 0)
        {
          gen_callee_eedbb6_00272aac(&frame.f_2c, gen_arrs32_004f2ed8);
          handle = gen_callee_b63ae2_00267be8(frame.f_30, gen_arru8_004a662c);
          if (((void *) (&frame.f_2c)) == handle)
          {
          }
          else
          {
            gen_callee_1a9d02_00257ad8(&frame.f_2c, GT_LOAD_P(GenObj_sg2_b6_arg2_1baae0, *handle));
          }
          if (GT_LOAD_P(GenObj_sg2_b6_arg2_1baae0, frame.f_2c) == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004a6480);
            handle2 = 0;
          }
          entry = GT_LOAD_P(GenVt_0021b174_object3, *((GT_PTR32(GenVt_0021b174_object3) *) GT_LOAD_P(void, frame.f_2c)));
          handle2 = (void *) GT_LOAD_FN(GenVfn_0021b174_1, entry->f_dc)(GT_LOAD_P(GenObj_sg2_b6_arg2_1baae0, frame.f_2c), 0);
          if (handle2 != 0)
          {
            gen_callee_781644_00355adc(handle2);
          }
          gen_callee_eedbb6_00272aac(frame.f_28, gen_arrs32_004f2ed8);
          handle = gen_callee_b63ae2_00267be8(frame.f_30, gen_str_004a6624);
          handle3 = GT_LOAD_P(s32, frame.f_28[0]);
          if (frame.f_28 != handle)
          {
            gen_callee_1a9d02_00257ad8(frame.f_28, GT_LOAD_P(s32, *handle));
            handle3 = GT_LOAD_P(s32, frame.f_28[0]);
          }
          if (handle3 == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004a6480);
            handle2 = 0;
          }
          entry = GT_LOAD_P(GenVt_0021b174_object3, *((GT_PTR32(GenVt_0021b174_object3) *) handle3));
          handle2 = (void *) GT_LOAD_FN(GenVfn_0021b174_1, entry->f_dc)(handle3, 0);
          if (handle2 != 0)
          {
            gen_callee_71fe5d_002f35a0(handle2);
            gen_callee_8db338_00331254(handle2);
          }
          gen_callee_3403e7_002579ec(frame.f_28);
          gen_callee_3403e7_002579ec(&frame.f_2c);
        }
      }
      gen_callee_3403e7_002579ec(frame.f_30);
    }
  }
  return;
}
