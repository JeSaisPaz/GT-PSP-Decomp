/* GT PSP EBOOT 0x000135b8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_entrymax_000135b8(s32 *object)
{
  GenFrame_000135b8 frame;
  s32 state;
  GenObj_front_000135b8_ptr *entry;
  if ((gen_u8_004dea30 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_004dea30), state != 0)))
  {
    gen_data_004dea38 = gen_callee_00049394();
    gen_data_004dea3c = gen_callee_000546b4();
    gen_data_004dea40 = gen_callee_00050634();
    gen_data_004dea44 = gen_callee_00048458();
    gen_data_004dea48 = gen_callee_000252d0();
    gen_data_004dea4c = gen_callee_0002062c();
    gen_data_004dea50 = gen_callee_000310a0();
    gen_data_004dea54 = gen_callee_00042e0c();
    gen_data_004dea58 = gen_callee_00041754();
    gen_data_004dea5c = gen_callee_000405f0();
    gen_data_004dea60 = gen_callee_0003f3c0();
    gen_data_004dea64 = gen_callee_0003d738();
    gen_data_004dea68 = gen_callee_00031934();
    gen_data_004dea6c = gen_callee_000333f4();
    gen_data_004dea70 = gen_callee_00034d64();
    gen_data_004dea74 = gen_callee_00016768();
    gen_data_004dea78 = gen_callee_00013918();
    gen_callee_00360494(gen_arru8_004dea30);
  }
  if (gen_data_004dea38 != 0)
  {
    state = *object;
    entry = (void *) gen_arru32_004dea38;
    while (1)
    {
      if (state == 0)
      {
        gen_callee_00257b7c(gen_str_00494c78);
      }
      gen_callee_00278c30(state, entry->f_0);
      if (entry->f_4 == 0)
        break;
      state = *object;
      entry = (void *) (&entry->f_4);
    }

  }
  state = *object;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_00494c78);
  }
  gen_callee_000364d8(frame.f_28);
  gen_callee2_00278e50(state, frame.f_28);
  gen_callee2_002579ec(frame.f_28);
  gen_callee_0001e22c(object);
  gen_callee_0001e920(object);
  gen_callee_0001fbbc(object);
  gen_callee_000501f0(object);
  gen_callee_00024d74(object);
  gen_callee_00030670(object);
  gen_callee_00030a8c(object);
  gen_callee_000574cc(object);
  gen_callee_000575f8(object);
  gen_callee_00057724(object);
  gen_callee_00057850(object);
  gen_callee_000573a0(object);
  gen_callee_000552d0(object);
  gen_callee_000553fc(object);
  gen_callee_000551a4(object);
  gen_callee_000567e8(object);
  gen_callee_00056914(object);
  gen_callee_00056a40(object);
  gen_callee_00056b6c(object);
  gen_callee_00056c98(object);
  gen_callee_00056dc4(object);
  gen_callee_0005701c(object);
  gen_callee_00057274(object);
  gen_callee_00057148(object);
  gen_callee_00056590(object);
  gen_callee_00056464(object);
  gen_callee_00056338(object);
  gen_callee_00055d5c(object);
  gen_callee_00055e88(object);
  gen_callee_0005620c(object);
  gen_callee_00055fb4(object);
  gen_callee_000560e0(object);
  gen_callee_00055c30(object);
  gen_callee_000558ac(object);
  gen_callee_000559d8(object);
  gen_callee_00055b04(object);
  gen_callee_00055780(object);
  gen_callee_00055654(object);
  gen_callee_00055528(object);
  gen_callee_00055078(object);
  gen_callee_00054f4c(object);
  gen_callee_00054e20(object);
  state = *object;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_00494c78);
  }
  gen_callee_00281b1c(frame.f_2c, 4);
  gen_callee_00382e98(state, gen_str_00494c80, frame.f_2c);
  gen_callee2_002579ec(frame.f_2c);
  state = *object;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_00494c78);
  }
  gen_callee_00281b1c(frame.f_30, 2);
  gen_callee_00382e98(state, gen_str_00494c8c, frame.f_30);
  gen_callee2_002579ec(frame.f_30);
  gen_callee_0001d3bc(object);
  gen_callee_0001bdec(object);
  return gen_callee_0001cc98(object);
}
