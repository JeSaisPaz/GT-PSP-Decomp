/* GT PSP EBOOT 0x001c2ab4 - leaf helper */
#include "p2r9s_b07_00.h"
void p2r9s_p2r9s_b07_00_001c2ab4(Arg0Object_3da884 *object, u32 value2, u32 value3)
{
  (void) value3;
  (void) value2;
  u32 *aux_ptr;
  aux_ptr = (void *) (&object->ptr_240);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c9338);
  if ((aux_ptr != 0) && (((void *) aux_ptr) != (((void *) object) + 0x4d0)))
  {
    ((u32 (*)(void *, void *, void *)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b07_00_NestedView_001c2ab4_1, object->ptr_240)->voidptr_0))))(aux_ptr, ((void *) object) + 0x4d0, gt_ptr_from_u32(value3));
  }
  FUN_0031eaf0(((void *) object) + 0x208);
  FUN_00174b04(object);
  thunk_FUN_00331254(object, 0x4d0, 4);
  return;
}
