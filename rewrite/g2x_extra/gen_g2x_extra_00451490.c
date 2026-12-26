/* GT PSP EBOOT 0x00451490 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00451490(Arg0Object_2c03e6 *object)
{
  u8 *aux_ptr;
  u8 *temp_ptr;
  u8 *call_ptr;
  s32 offset;
  s32 delta;
  u8 *object_bytes = (u8 *) object;
  call_ptr = GT_LOAD_P(void, gen_ptr_004d70f0);
  temp_ptr = GT_LOAD_P(void, gen_ptr_004d70e8);
  aux_ptr = GT_LOAD_P(void, gen_ptr_004d70e4);
  offset = *((s32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_004d70ec)) + (-0xc)));
  delta = *((s32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_004d70e4)) + (-0xc)));
  GT_STORE_P(object->voidptr_8 , (void *) GT_LOAD_P(void, gen_ptr_004d70ec));
  GT_STORE_P(*((GT_PTR32(u8) *) ((object_bytes + offset) + 8)), call_ptr);
  object->u32_4 = 0;
  GT_STORE_P(object->ptr_0 , (void *) aux_ptr);
  GT_STORE_P(*((GT_PTR32(u8) *) (object_bytes + delta)), temp_ptr);
  GT_STORE_P(object->ptr_c , (void *) gen_tbl_004d7088);
  FUN_0036143c(&object->voidptr_c);
  FUN_00360654(object);
  return;
}
