/* GT PSP EBOOT 0x0031b414 - leaf helper */
#include "p2r8_b12_00.h"
void p2r8_p2r8_b12_00_0031b414(Arg0Object_1935c4 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) (&object->s32_20));
  object->s32_4 = 0;
  thunk_FUN_00330d24(((void *) object) + 8);
  GT_STORE_P(object->ptr_10 , (void *) (&object->s32_20));
  object->s32_14 = 0;
  thunk_FUN_00330d24(((void *) object) + 0x18);
  object->s32_20 = 0;
  object->s32_24 = 0;
  thunk_FUN_00330d24(((void *) object) + 0x28);
  return;
}
