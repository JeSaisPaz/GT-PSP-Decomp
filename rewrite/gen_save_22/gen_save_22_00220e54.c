/* GT PSP EBOOT 0x00220e54 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00220e54(GenObj_save_22_arg0_9870e3 *value)
{
  GenFrame_00220e54 frame;
  void *handle;
  s32 state;
  u32 *handle2;
  if (value->f_58 != 0)
  {
    gen_callee_82330e_0021f838(value);
    GT_STORE_P(frame.f_4c , gen_arru8_00570fdc);
    GT_STORE_P(frame.f_50 , gen_arru8_00570fdc);
    handle = gen_callee_f40ee8_002b7b60(GT_LOAD_P(void, value->f_58_ptr));
    gen_callee_fedb89_00381eb8(&frame.f_48, handle, frame.f_5b);
    gen_callee_ed6479_00385124(&frame.f_54, ((void *) value) + 0x64, &frame.f_48);
    gen_callee_4782e4_003815e0(&frame.f_50, &frame.f_54);
    if (((GT_LOAD_P(u8, frame.f_54) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_54) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_54) + (-0xc), &frame.f_5c);
    }
    gen_callee_ed6479_00385124(&frame.f_58, ((void *) value) + 0x68, &frame.f_48);
    gen_callee_4782e4_003815e0(&frame.f_4c, &frame.f_58);
    if (((GT_LOAD_P(u8, frame.f_58) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_58) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_58) + (-0xc), &frame.f_5d);
    }
    GT_STORE_P(frame.f_30 , ((void *) value) + 0x10);
    GT_STORE_P(frame.f_34 , (void *) gen_func_002b530c);
    GT_STORE_P(frame.f_2c , (void *) gen_func_002b51d8);
    GT_STORE_P(frame.f_28 , GT_LOAD_P(void, frame.f_30));
    gen_callee_6dcb9d_002bc8d4(GT_LOAD_P(u8, frame.f_50), &frame.f_34);
    GT_STORE_P(frame.f_40 , ((void *) value) + 0x34);
    GT_STORE_P(frame.f_44 , (void *) gen_func_002b530c);
    GT_STORE_P(frame.f_3c , (void *) gen_func_002b51d8);
    GT_STORE_P(frame.f_38 , GT_LOAD_P(void, frame.f_40));
    gen_callee_6dcb9d_002bc8d4(GT_LOAD_P(u8, frame.f_4c), &frame.f_44);
    gen_callee_49c577_002bcb68();
    if (((GT_LOAD_P(u8, frame.f_48) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_48) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_48) + (-0xc), &frame.f_5e);
    }
    handle2 = ((void *) GT_LOAD_P(u8, frame.f_4c)) + (-0xc);
    if ((handle2 != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(u8, frame.f_4c)) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(handle2, &frame.f_5f);
    }
    handle2 = ((void *) GT_LOAD_P(u8, frame.f_50)) + (-0xc);
    if ((handle2 != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(u8, frame.f_50)) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(handle2, &frame.f_60);
    }
  }
  return;
}
