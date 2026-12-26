/* GT PSP EBOOT 0x002282b4 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_002282b4(s32 *object)
{
  GenFrame_002282b4 frame;
  s32 state;
  void *handle;
  GenObj_save_22_002282b4_ptr *entry;
  if ((gen_u8_004f25a0 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_004f25a0), state != 0)))
  {
    gen_data_004f25b8 = gen_callee_92bdd3_002403e0();
    gen_data_004f25bc = gen_callee_139b73_0023fc90();
    gen_data_004f25c0 = gen_callee_ce996d_0023cad0();
    gen_data_004f25c4 = gen_callee_4cd97d_0023cadc();
    gen_data_004f25c8 = gen_callee_c3f2d9_0023a9a4();
    gen_data_004f25cc = gen_callee_edaf44_002396cc();
    gen_data_004f25d0 = gen_callee_a19ebf_002362cc();
    gen_data_004f25d4 = gen_callee_eb79dd_002358b0();
    gen_data_004f25d8 = gen_callee_a6aa90_00234a2c();
    gen_data_004f25dc = gen_callee_9a0511_00233d0c();
    gen_data_004f25e0 = gen_callee_31f3d7_00230d34();
    gen_data_004f25e4 = gen_callee_1fea10_0022f09c();
    gen_data_004f25e8 = gen_callee_c9a5d4_0022e264();
    gen_data_004f25ec = gen_callee_f54301_00238b38();
    gen_data_004f25f0 = gen_callee_012ed4_00230088();
    gen_data_004f25f4 = gen_callee_71393a_00229da0();
    gen_data_004f25f8 = gen_callee_c44807_00229108();
    gen_data_004f25fc = gen_callee_083569_0022dcbc();
    gen_data_004f2600 = gen_callee_d403f5_00232d2c();
    gen_callee_a3228d_00360494(gen_arru8_004f25a0);
  }
  if (gen_data_004f25b8 != 0)
  {
    state = *object;
    entry = (void *) gen_arru32_004f25b8;
    while (1)
    {
      if (state == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a80d0);
      }
      gen_callee_c66c85_00278c30(state, entry->f_0);
      if (entry->f_4 == 0)
        break;
      state = *object;
      entry = (void *) (&entry->f_4);
    }

  }
  handle = gen_callee_e769c8_00228248();
  gen_callee_e1af08_0029f040(handle, object);
  gen_callee_6f2076_002463a0(object);
  gen_callee_17c3c0_00243388(object);
  gen_callee_13afbe_00242dcc(object);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a80d0);
  }
  gen_callee_5d3863_00228594(frame.f_24);
  gen_callee_60f547_00278e50(state, frame.f_24);
  gen_callee_3403e7_002579ec(frame.f_24);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a80d0);
  }
  gen_callee_98cb6d_00239394(frame.f_28);
  gen_callee_60f547_00278e50(state, frame.f_28);
  gen_callee_3403e7_002579ec(frame.f_28);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a80d0);
  }
  gen_callee_4c0776_0022cac8(frame.f_2c);
  gen_callee_60f547_00278e50(state, frame.f_2c);
  gen_callee_3403e7_002579ec(frame.f_2c);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a80d0);
  }
  gen_callee_0e935e_00229068(frame.f_30);
  gen_callee_60f547_00278e50(state, frame.f_30);
  gen_callee_3403e7_002579ec(frame.f_30);
  gen_callee_33b5bc_00242340(object);
  gen_callee_3ea3f5_00242b74(object);
  gen_callee_87fb7c_0024291c(object);
  gen_callee_c8acd5_00242a48(object);
  gen_callee_3fe4e6_00242ca0(object);
  gen_callee_f79b2b_002419e0(object);
  gen_callee_6ed7be_00241b0c(object);
  gen_callee_d34beb_00241c38(object);
  gen_callee_c2b818_00241d64(object);
  gen_callee_5562bd_00241e90(object);
  gen_callee_4d4073_00241fbc(object);
  gen_callee_6f7fd6_002420e8(object);
  gen_callee_d026d6_002418b4(object);
  gen_callee_5effdf_00242214(object);
  gen_callee_a1ae50_00241404(object);
  gen_callee_151b60_00241788(object);
  gen_callee_70f0b8_00241530(object);
  return gen_callee_773011_0024165c(object);
}
