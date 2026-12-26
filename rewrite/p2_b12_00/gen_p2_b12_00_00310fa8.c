/* GT PSP EBOOT 0x00310fa8 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_00310fa8(Arg0Object_1b3b6a *value, void *object2, void *object3, void *object4)
{
  FUN_00310d28(value, object2, object3, object4);
  GT_STORE_P(value->ptr_ac , value);
  GT_STORE_P(value->ptr_a8 , (void *) GT_LOAD_P(void, gen_ptr_00573350));
  GT_STORE_P(gen_ptr_00573350 , &value->s32_a8);
  return;
}
