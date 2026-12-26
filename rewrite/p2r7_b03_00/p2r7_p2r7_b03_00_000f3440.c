/* GT PSP EBOOT 0x000f3440 - leaf helper */
#include "p2r7_b03_00.h"
void p2r7_p2r7_b03_00_000f3440(Arg0Object_d4b105 *value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  u8 *gen_arru32_004d9798_bytes = (u8 *) gen_arru32_004d9798;
  LocalView_p2r7_b03_00_000f3440_ptr *object_ptr;
  void *aux_ptr;
  aux_ptr = (void *) GT_LOAD_P(u8, gen_tbl_004d9794[((u32) value->u8_100) * 2]);
  if (aux_ptr == 0)
  {
    return;
  }
  object_ptr = ((void *) value) + (((s32) (*((u32 *) (gen_arru32_004d9798_bytes + (((u32) value->u8_100) * 8))))) >> 1);
  if (((*((u32 *) (gen_arru32_004d9798_bytes + (((u32) value->u8_100) * 8)))) & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, object_ptr->voidptr_0), aux_ptr);
  }
  ((FnPtr_000f3440_ptr2_0) aux_ptr)(object_ptr, value2, value3);
  return;
}
