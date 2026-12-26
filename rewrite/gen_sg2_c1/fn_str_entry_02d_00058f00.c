/* GT PSP EBOOT 0x00058f00 - leaf helper */
#include "gen_sg2_c1.h"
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

u32 fn_str_entry_02d_00058f00(GenObj_sg2_c1_arg0_a2a383 *object)
{
  GenFrame_00058f00 frame;
  s32 state;
  u32 result;
  GenObj_sg2_c1_00058f00_ptr *entry;
  GenObj_sg2_c1_00058f00_tmp3 *entry2;
  s32 offset;
  s32 offset2;
  entry = GT_LOAD_P(GenObj_sg2_c1_00058f00_ptr, object->f_0);
  if (0 < entry->f_4)
  {
    offset = 0;
    offset2 = 0;
    do
    {
      entry2 = (GenObj_sg2_c1_00058f00_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_00058f00_tmp3, entry->f_0)) + offset2);
      if (entry2->f_16 == '\0')
      {
        entry2 = (void *) GT_LOAD_P(void, entry->f_4_ptr);
      }
      else
        if (((u8) entry2->f_17) == '\0')
      {
        if (entry2->f_4 == '\0')
        {
          gen_callee_140fe2_00333640(frame.f_30, gen_str_0049b57c, offset);
          gen_callee_2b8d23_00059480(entry2, frame.f_30);
        }
        state = gen_callee_4d8b10_0005e150(GT_LOAD_P(s32, object->f_4), offset);
        if (state == 0)
        {
          gen_callee_e835b1_000595e0(entry2);
          entry = GT_LOAD_P(GenObj_sg2_c1_00058f00_ptr, object->f_0);
        }
        else
        {
          entry = GT_LOAD_P(GenObj_sg2_c1_00058f00_ptr, object->f_0);
        }
        entry2 = (void *) GT_LOAD_P(void, entry->f_4_ptr);
      }
      else
      {
        entry2 = (void *) GT_LOAD_P(void, entry->f_4_ptr);
      }
      offset = offset + 1;
      offset2 = offset2 + 0x188;
    }
    while (((s32) (__INTPTR_TYPE__) offset) < ((s32) (__INTPTR_TYPE__) entry2));
  }
  gen_callee_1bd57e_0032a2b8(0x493e0);
  result = gen_callee_e94487_0005e2cc(GT_LOAD_P(s32, object->f_4));
  gen_callee_dfde80_0005a6e0(GT_LOAD_P(s32, object->f_4), 0, GT_LOAD_P(GenObj_sg2_c1_00058f00_ptr, object->f_0)->f_10);
  return result;
}
