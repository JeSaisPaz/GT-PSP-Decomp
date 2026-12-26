/* GT PSP EBOOT 0x000fa308 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000fa308(Arg0Object_d400fc *object)
{
  FUN_003304e0(((void *) object) + 0x10);
  object->u8_b = 0;
  FUN_0015e75c((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + 0x10));
  FUN_f1a2_00332018((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + 0x44), 0, 0x20);
  FUN_0033057c(((void *) object) + 0x10);
  return;
}
