/* GT PSP EBOOT 0x00475fa4 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_00475fa4(Arg0Object_6dd02b *object)
{
  u8 *aux_ptr;
  s32 offset;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d8374);
  GT_STORE_P(object->ptr_a8 , (void *) gen_tbl_004d8388);
  FUN_004746b4(((void *) object) + 4);
  aux_ptr = GT_LOAD_P(void, gen_ptr_004d8360);
  offset = *((s32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_004d835c)) + (-0xc)));
  GT_STORE_P(object->voidptr_0 , (void *) GT_LOAD_P(void, gen_ptr_004d835c));
  GT_STORE_P(*((GT_PTR32(u8) *) (((u8 *) object) + offset)), aux_ptr);
  GT_STORE_P(object->ptr_a8 , (void *) gen_tbl_004d7088);
  FUN_0036143c(&object->voidptr_a8);
  FUN_00360654(object);
  return;
}
