/* GT PSP EBOOT 0x00333d8c - leaf helper */
#include "gen_bulk2_2c_t.h"

void gen_2c_t_00333d8c(GenObj_2c_t_arg0_339e38 *value, GenObj_2c_t_arg1_9eba0d *object2)
{
  u8 word;
  s32 word2;
  s32 state;
  s32 offset;
  s32 state2;
  state = value->f_10;
  if (0 < state)
  {
    word = 0;
    offset = 0;
    do
    {
      word2 = offset + 7;
      if (!word)
      {
        word2 = offset;
      }
      state2 = offset + 1;
      if (((((s32) ((u32) (*((u8 *) (((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) GT_LOAD_P(void, object2->f_0))))))))))))) + (word2 >> 3)))))) >> (GenSrem(offset, 8) & 0x1fU)) & 1U) != 0)
      {
        gen_callee_00333c24(value, object2, offset);
        state = value->f_10;
      }
      word = state2 < 0;
      offset = state2;
    }
    while (state2 < state);
  }
  return;
}
