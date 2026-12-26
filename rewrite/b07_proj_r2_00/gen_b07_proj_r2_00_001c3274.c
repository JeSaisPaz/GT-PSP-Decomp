/* GT PSP EBOOT 0x001c3274 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c3274(void *object1, void *object2)
{
  u32 *aux_ptr;
  u32 word;
  aux_ptr = FUN_e85b_001c3128(object1, object2);
  word = 0;
  if (aux_ptr != 0)
  {
    word = *aux_ptr;
  }
  return word;
}
