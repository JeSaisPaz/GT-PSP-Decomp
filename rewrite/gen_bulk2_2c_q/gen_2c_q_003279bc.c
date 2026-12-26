/* GT PSP EBOOT 0x003279bc - leaf helper */
#include "gen_bulk2_2c_q.h"

u32 gen_2c_q_003279bc(GenObj_2c_q_arg0_975b0a *value, u32 value2)
{
  u32 offset;
  u32 offset2;
  u32 offset3;
  u32 offset4;
  offset = 0;
  if (value->f_48 != 0)
  {
    offset3 = value->f_48;
    offset4 = 0;
    do
    {
      while (1)
      {
        offset2 = ((s32) (offset3 + offset4)) >> 1;
        offset = *((u32 *) (((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) GT_LOAD_P(void, value->f_44))))))))))))) + (offset2 * 8)));
        if (offset == value2)
        {
          return offset2;
        }
        offset = (u32) (offset < value2);
        if (offset2 == offset4)
          goto label_1;
        if (offset != 0)
          break;
        offset3 = offset2;
      }

      offset4 = offset2;
    }
    while (offset2 != offset3);
    label_1:
    offset = offset + offset2;

  }
  return ~offset;
}
