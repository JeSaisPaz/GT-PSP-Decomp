/* GT PSP EBOOT 0x000f9fe0 - leaf helper */
#include "p2r6_b03_00.h"
void p2r6_p2r6_b03_00_000f9fe0(Arg0Object_708e79 *object)
{
  u8 *object_bytes = (u8 *) object;
  s32 *aux_ptr;
  if ((object != 0) && ((aux_ptr = (void *) GT_LOAD_P(Arg0Object_708e79, object->ptr_0), ((void *) aux_ptr) != object)))
  {
    GT_STORE_P(object->ptr_0 , object);
    object->s32_14 = (object_bytes - ((u8 *) aux_ptr)) + object->s32_14;
    object->s32_4 = (object_bytes - ((u8 *) aux_ptr)) + object->s32_4;
    object->s32_8 = (object_bytes - ((u8 *) aux_ptr)) + object->s32_8;
    object->s32_c = (object_bytes - ((u8 *) aux_ptr)) + object->s32_c;
    object->s32_10 = (object_bytes - ((u8 *) aux_ptr)) + object->s32_10;
  }
  return;
}
