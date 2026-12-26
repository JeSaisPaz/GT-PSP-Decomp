/* GT PSP EBOOT 0x003427dc - leaf helper */
#include "g2m_b13.h"
s32 gen_g2m_b13_003427dc(u32 value, Arg1Object_8df593 *object2)
{
  (void) value;
  if (object2->u8_32 == '\0')
  {
    return sceNetAdhocPtpClose_00476e00(object2->u32_0, 0);
  }
  return sceNetAdhocPdpDelete_00476e20(object2->u32_0, 0);
}
