/* GT PSP EBOOT 0x00476710 - leaf helper */
#include "g2m_b17.h"
u32 gen_g2m_b17_00476710(Arg0Object_9eba0d *object)
{
  return FUN_00476730(((u8 *) object) + (*((s32 *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (-0xc)))));
}
