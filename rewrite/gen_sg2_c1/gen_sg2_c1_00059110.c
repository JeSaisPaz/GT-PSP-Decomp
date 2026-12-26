/* GT PSP EBOOT 0x00059110 - leaf helper */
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

void gen_sg2_c1_00059110(GenObj_sg2_c1_arg0_cedc63 *object, u32 value2)
{
  u32 result;
  s32 state;
  GenObj_sg2_c1_00059110_ptr *entry;
  void *handle;
  GenObj_sg2_c1_00059110_tmp4 *entry2;
  s32 state2;
  s32 offset;
  s32 state3;
  s32 offset2;
  s32 offset3;
  entry = GT_LOAD_P(GenObj_sg2_c1_00059110_ptr, object->f_0);
  if (0 < entry->f_4)
  {
    offset3 = 0;
    offset2 = 0;
    do
    {
      entry2 = (GenObj_sg2_c1_00059110_tmp4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_00059110_tmp4, entry->f_0)) + offset2);
      if (entry2->f_16 == '\0')
      {
        entry2 = (void *) GT_LOAD_P(void, entry->f_4_ptr);
      }
      else
      {
        state2 = entry2->f_1c;
        if (state2 == (-1))
        {
          entry2 = (void *) GT_LOAD_P(void, entry->f_4_ptr);
        }
        else
        {
          handle = GT_LOAD_P(s32, object->f_4);
          result = gen_callee_358018_0005954c(entry2, value2);
          gen_callee_6b0c8d_0005ac80(handle, state2, result);
          offset = 0;
          do
          {
            state = gen_callee_890e69_0005956c(entry2, offset);
            state3 = offset + 1;
            if (state != 0)
            {
              gen_callee_2b4296_0005ad58(GT_LOAD_P(s32, object->f_4), state2, offset, state);
            }
            offset = state3;
          }
          while (state3 != 2);
          entry = GT_LOAD_P(GenObj_sg2_c1_00059110_ptr, object->f_0);
          entry2 = (void *) GT_LOAD_P(void, entry->f_4_ptr);
          value2 = 2;
        }
      }
      offset3 = offset3 + 1;
      offset2 = offset2 + 0x188;
    }
    while (((s32) (((u32) offset3))) < ((s32) (((u32)(__INTPTR_TYPE__) entry2))));
  }
  return;
}
