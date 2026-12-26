/* GT PSP EBOOT 0x0032a930 - leaf helper */
#include "g2m_b12.h"
s32 gen_g2m_b12_0032a930(Arg0Object_b293d0 *object)
{
  u32 result;
  result = sceKernelCreateCallback_004769a8(object->u32_4, object->u32_8, object->u32_c);
  object->u32_0 = result;
  return result;
}
