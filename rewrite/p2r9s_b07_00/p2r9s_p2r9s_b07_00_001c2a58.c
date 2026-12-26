/* GT PSP EBOOT 0x001c2a58 - leaf helper */
#include "p2r9s_b07_00.h"
u32 p2r9s_p2r9s_b07_00_001c2a58(Arg0Object_caafb3 *object, u32 value2, u32 value3, float fvalue4)
{
  (void) fvalue4;
  (void) value3;
  (void) value2;
  u32 *aux_ptr;
  aux_ptr = (void *) (&object->ptr_240);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c9338);
  if ((aux_ptr != 0) && (((void *) aux_ptr) != (((void *) object) + 0x4d0)))
  {
    ((u32 (*)(void *, void *, void *, float)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b07_00_NestedView_001c2a58_1, object->ptr_240)->voidptr_0))))(aux_ptr, ((void *) object) + 0x4d0, gt_ptr_from_u32(value3), fvalue4);
  }
  FUN_0031eaf0(((void *) object) + 0x208);
  return FUN_00174b04(object);
}
