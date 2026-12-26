/* GT PSP EBOOT 0x0037db0c - leaf helper */
#include "p2_b13_01.h"
s32 gen_p2_b13_01_0037db0c(Arg1Object_339e38 *value, Arg1Object_339e38 *value2)
{
  u32 *aux_ptr;
  s32 offset;
  u32 *temp_ptr;
  s32 state;
  offset = value2->s32_10;
  state = value->s32_10 - offset;
  if (state == 0)
  {
    aux_ptr = (void *) (((u8 *) (((void *) value2) + (offset * 4))) + 0x14);
    temp_ptr = (u32 *) (((u8 *) (((void *) value) + 0x14)) + (offset * 4));
    do
    {
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-4));
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-4));
      if ((*temp_ptr) != (*aux_ptr))
      {
        state = -1;
        if ((*aux_ptr) <= (*temp_ptr))
        {
          state = 1;
        }
        return state;
      }
      state = 0;
    }
    while ((((void *) value) + 0x14) < ((void *) temp_ptr));
  }
  return state;
}
