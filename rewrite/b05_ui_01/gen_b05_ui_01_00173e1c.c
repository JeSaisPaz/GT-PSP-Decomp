/* GT PSP EBOOT 0x00173e1c - leaf helper */
#include "b05_ui_01.h"
u32 gen_b05_ui_01_00173e1c(Arg0Object_ec92e6 *value)
{
  FUN_003304e0(((void *) value) + 0x20);
  value->u8_1b5 = GT_LOAD_P(void, value->voidptr_18) != (&value->s32_18);
  FUN_0033057c(((void *) value) + 0x20);
  return FUN_00324c74(((void *) value) + 0x48);
}
