/* GT PSP EBOOT 0x0023ef54 - leaf helper */
#include "gen_sg2_c6.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void fn_str_mdomnodelist_0023ef54(s32 value, void *value2, s32 *object3)
{
  GenFrame_0023ef54 frame;
  GenObj_sg2_c6_0023ef54_tmp *entry;
  u64 result;
  if ((*object3) == 0)
  {
    gen_callee_70f6e5_0041842c(value + 0x14, value2);
  }
  else
  {
    entry = gen_callee_393e19_00417b98(value + 0x14, value2);
    if ((value + 0x18) == ((u32)(__INTPTR_TYPE__) entry))
    {
      gen_callee_e13846_0023d0c8(&frame.f_4c);
      if (frame.f_4c == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bcc);
      }
      gen_callee_ed2bf9_0023d3b0(frame.f_4c, object3);
      gen_callee_87e217_00384f44(&frame.f_40, value2);
      gen_callee_ea4f6d_0023cc44(frame.f_3c, &frame.f_4c);
      result = gen_callee_65b50e_00417f48(value + 0x14, &frame.f_40);
      frame.f_48 = (u32) result;
      frame.f_2c = (((u32) frame.f_2c) & 4294967040u) | ((((u32) ((u8) (((u64) result) >> 0x20))) & 255) << 0);
      frame.f_44 = (u8) frame.f_2c;
      frame.f_30 = frame.f_48;
      frame.f_2c = (s32) (((u64) result) >> 0x20);
      gen_callee_3403e7_002579ec(frame.f_3c);
      if ((((void *) (((GenObj_sg2_c6_0023ef54_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c6_0023ef54_tmp, frame.f_40) + (-0xc))))) != gen_arru8_00570fd0) && ((entry = gen_callee_4bdea5_0035c804(((GenObj_sg2_c6_0023ef54_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c6_0023ef54_tmp, frame.f_40) + (-4))), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
      {
        gen_callee_dfb6e0_0038142c(((GenObj_sg2_c6_0023ef54_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c6_0023ef54_tmp, frame.f_40) + (-0xc))), frame.f_50);
      }
      gen_callee_5725f3_002579ec(&frame.f_4c);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_sg2_c6_0023ef54_tmp, entry->f_14);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bcc);
      }
      gen_callee_e41546_0023d3b0(entry, object3);
    }
  }
  return;
}
