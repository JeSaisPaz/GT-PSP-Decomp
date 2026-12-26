/* GT PSP EBOOT 0x0009619c - leaf helper */
#include "gen_sg2_c5.h"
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

u32 gen_sg2_c5_0009619c(float fvalue, GenObj_sg2_c5_arg1_3cd306 *value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  GenObj_sg2_c5_0009619c_tmp *entry;
  GenObj_sg2_c5_0009619c_tmp2 *entry2;
  GenObj_sg2_c5_0009619c_tmp3 *entry3;
  float *handle;
  float fvalue2;
  if (value2->f_8ec == '\0')
  {
    if (value3 == '\0')
    {
      entry = GT_LOAD_P(GenObj_sg2_c5_0009619c_tmp, value2->f_20);
    }
    else
    {
      if (value2->f_b08 != '\0')
      {
        return (u32) value2->f_b09;
      }
      entry = GT_LOAD_P(GenObj_sg2_c5_0009619c_tmp, value2->f_20);
    }
    entry3 = 0;
    if (entry != 0)
    {
      entry3 = GT_LOAD_P(GenObj_sg2_c5_0009619c_tmp3, entry->f_8);
    }
    handle = (void *) GT_LOAD_P(void, entry3->f_30_ptr);
    entry2 = 0;
    if (handle != 0)
    {
      entry = GT_LOAD_P(GenObj_sg2_c5_0009619c_tmp, value2->f_20);
      if (entry != 0)
      {
        entry2 = (void *) GT_LOAD_P(GenObj_sg2_c5_0009619c_tmp3, entry->f_8);
      }
      if (entry2->f_10 < 6)
      {
        entry2 = 0;
      }
      else
      {
        entry3 = 0;
        if (entry != 0)
        {
          entry3 = GT_LOAD_P(GenObj_sg2_c5_0009619c_tmp3, entry->f_8);
        }
        if (entry3->f_30 == (-0xf0))
        {
          entry2 = 0;
        }
        else
        {
          fvalue2 = (float) gen_callee_10ef30_00350288((float *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + 4));
          value2->f_b09 = GenMulF(GenMulF(GenMulF(fvalue2, *handle), gen_fdata_004defe0), fvalue) < 1.0f;
          if (value3 != '\0')
          {
            value2->f_b08_u8 = 1;
          }
          entry2 = (GenObj_sg2_c5_0009619c_tmp2 *)(__INTPTR_TYPE__) ((u32) value2->f_b09);
        }
      }
    }
  }
  else
  {
    entry2 = 0;
  }
  return (u32)(__INTPTR_TYPE__) entry2;
}
