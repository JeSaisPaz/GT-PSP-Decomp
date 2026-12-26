/* GT PSP EBOOT 0x00005650 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_00005650(s32 *object)
{
  s32 state;
  GenObj_front_00005650_ptr *entry;
  if ((gen_u8_004de910 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_004de910), state != 0)))
  {
    gen_data_004de918 = gen_callee_00009b48();
    gen_data_004de91c = gen_callee_00005aec();
    gen_data_004de920 = gen_callee_000075cc();
    gen_callee_00360494(gen_arru8_004de910);
  }
  if (gen_data_004de918 != 0)
  {
    state = *object;
    entry = (void *) gen_arru32_004de918;
    while (1)
    {
      if (state == 0)
      {
        gen_callee_00257b7c(gen_str_00494110);
      }
      gen_callee_00278c30(state, entry->f_0);
      if (entry->f_4 == 0)
        break;
      state = *object;
      entry = (void *) (&entry->f_4);
    }

  }
  gen_callee_00005738(object);
  gen_callee_00005730(object);
  return gen_callee_00005980(object);
}
