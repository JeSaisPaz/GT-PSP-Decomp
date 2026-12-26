/* GT PSP EBOOT 0x003322f0 - leaf helper */
#include "gen_bulk2_2c_t.h"

s32 gen_2c_t_003322f0(GenObj_2c_t_arg0_9eba0d *object)
{
  s8 word;
  u32 offset;
  s8 *handle;
  s32 word2;
  handle = GT_LOAD_P(void, object->f_0);
  word2 = 0;
  word = *handle;
  while (offset = (((s32) word) - 0x30U) & 0xff, ((s32) (__INTPTR_TYPE__) offset) < 10)
  {
    handle = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) handle)))))))))))) + 1;
    word2 = offset + (word2 * 10);
    word = *handle;
  }

  GT_STORE_P(object->f_0 , handle);
  return word2;
}
