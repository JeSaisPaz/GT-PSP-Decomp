/* GT PSP EBOOT 0x001366bc - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

float gen_r2_sample_001366bc(void *object1, u32 value2)
{
  s8 state;
  GenObj_r2_sample_001366bc_tmp *entry;
  float fvalue;
  entry = gen_callee_00151300(object1, value2);
  state = ((u8) entry->f_e9);
  if ((((((state == '\x01') || (state == '\n')) || (state == '\v')) || ((state == '\x02') || (state == '\x03'))) || ((state == '\x04') || ((state == '\x06') || (state == '\r')))) || ((state == '\x0e') || ((entry->f_e8 != '\x02') || ((fvalue = -entry->f_e4, fvalue < 0.5f)))))
  {
    fvalue = 0.0f;
  }
  return fvalue;
}
