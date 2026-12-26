/* GT PSP EBOOT 0x00327a34 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_00327a34(Arg0Object_038901 *value, u8 *value2)
{
  void *aux_ptr;
  aux_ptr = GT_LOAD_P(u8, value->ptr_44);
  GT_STORE_P(value->ptr_44 , (void *) (((u8 *) aux_ptr) + 8));
  FUN_32b2_00375bac((void *) (((u8 *) aux_ptr) + 8), aux_ptr, (value2 - ((u8 *) aux_ptr)) & 0xfffffff8);
  value->s32_48 = value->s32_48 + (-1);
  return;
}
