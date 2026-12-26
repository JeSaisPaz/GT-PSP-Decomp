/* GT PSP EBOOT 0x0024a01c - leaf helper */
#include "p2_b09_00.h"
u64 gen_p2_b09_00_0024a01c(u32 value, Arg1Object_8c0040 *object2)
{
  u32 word;
  s32 offset;
  u8 *aux_ptr;
  s32 delta;
  (void) value;
  aux_ptr = GT_LOAD_P(void, object2->voidptr_0);
  word = 0;
  delta = 3;
  do
  {
    offset = (s32) ((s16) ((*aux_ptr) - 0x30));
    if (9 < (u32) ((*aux_ptr) - 0x30))
    {
      offset = 0;
    }
    aux_ptr = aux_ptr + 1;
    delta = delta + (-1);
    GT_STORE_P(object2->ptr_0 , aux_ptr);
    word = (offset + (word * 10)) & 0xffff;
  }
  while (delta != 0);
  return (((u64) 2) << 32) | ((u32) word);
}
