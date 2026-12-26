/* GT PSP EBOOT 0x002b9268 - leaf helper */
#include "g2m_b10.h"
u32 gen_g2m_b10_002b9268(Arg0Object_da1f94 *value, void *value2)
{
  FUN_003304e0(((void *) value) + 0x3c);
  FUN_00375a88((void *) (((u8 *) GT_LOAD_P(void, value->voidptr_30)) + (value->s32_24 * value->s32_34)), value2, value->s32_34);
  FUN_00320a8c(((void *) value) + 0x20, 1);
  FUN_0033057c(((void *) value) + 0x3c);
  return 1;
}
