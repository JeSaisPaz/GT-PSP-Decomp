/* GT PSP EBOOT 0x0007ac04 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_interior_0007ac04(GenObj_front_06_arg0_bace90 *value, s8 *object2)
{
  GenFrame_0007ac04 frame;
  u8 word;
  s8 state;
  s32 offset;
  s8 *handle;
  value->f_50 = 1;
  value->f_51 = 0;
  if (object2 != 0)
  {
    offset = 0;
    while (1)
    {
      while (1)
      {
        handle = ((void *) object2) + offset;
        state = *handle;
        if (((state == ' ') || (state == ',')) || (state == '\0'))
          break;
        offset = offset + 1;
      }

      word = 0 < offset;
      if (0x1f < offset)
      {
        offset = 0x1f;
      }
      if (word)
      {
        gen_callee_aa5a2e_00378830(frame.f_50, object2, offset);
        frame.f_50[offset] = 0;
        offset = gen_callee_02250e_003778c4(frame.f_50, gen_arru8_0049c398);
        if (offset == 0)
        {
          value->f_50 = 0;
        }
        offset = gen_callee_02250e_003778c4(frame.f_50, gen_str_0049c39c);
        if (offset == 0)
        {
          value->f_51 = 1;
          state = *handle;
        }
        else
        {
          state = *handle;
        }
      }
      object2 = ((void *) handle) + 1;
      if (state == '\0')
        break;
      offset = 0;
    }

  }
  return;
}
