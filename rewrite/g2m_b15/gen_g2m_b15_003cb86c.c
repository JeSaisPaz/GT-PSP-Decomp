/* GT PSP EBOOT 0x003cb86c - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003cb86c(Arg0Object_cf48a6 *object)
{
  void *aux_ptr;
  s32 offset;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c13f8);
  offset = ((s32) object->u32_10) >> 1;
  if ((object->u32_10 & 1) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
  }
  else
  {
    aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object->voidptr_c)) + (*((s32 *) (((u8 *) GT_LOAD_P(void, object->voidptr_8)) + offset))))));
  }
  ((FnPtr_003cb86c_ptr_0) aux_ptr)(object->u32_8 + offset);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c12e0);
  return;
}
