/* GT PSP EBOOT 0x004758fc - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_004758fc(Arg0Object_b93b79 *object)
{
  u8 *aux_ptr;
  s32 offset;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d8314);
  GT_STORE_P(object->ptr_ac , (void *) gen_tbl_004d8328);
  FUN_004746b4(((void *) object) + 8);
  aux_ptr = GT_LOAD_P(void, gen_ptr_004d8300);
  offset = *((s32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_004d82fc)) + (-0xc)));
  GT_STORE_P(object->voidptr_0 , (void *) GT_LOAD_P(void, gen_ptr_004d82fc));
  GT_STORE_P(*((GT_PTR32(u8) *) (((u8 *) object) + offset)), aux_ptr);
  object->u32_4 = 0;
  GT_STORE_P(object->ptr_ac , (void *) gen_tbl_004d7088);
  FUN_0036143c(&object->voidptr_ac);
  FUN_00360654(object);
  return;
}
