/* GT PSP EBOOT 0x00353938 - leaf helper */
#include "g3_missing.h"
#include "../include/gt_fpu.h"
void gen_g3_missing_00353938(float value_f, Arg1Object_21bb94 *value2, s32 value3, s32 value4)
{
  u32 value = gt_fpu_bits(value_f);
  u32 *aux_ptr;
  aux_ptr = (void *) GT_LOAD_P(void, value2->voidptr_5c);
  *aux_ptr = (((value4 * 3) + value3) * 0x1000000) | (value >> 8);
  GT_STORE_P(value2->ptr_5c , (u32 *) (((u8 *) aux_ptr) + 4));
  return;
}
