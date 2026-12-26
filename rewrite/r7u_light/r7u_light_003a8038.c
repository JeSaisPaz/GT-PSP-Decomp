/* GT PSP EBOOT 0x003a8038 - leaf helper */
#include "r7u_light.h"

float r7u_light_003a8038(void)
{
  float result;
#ifdef __mips__
  __asm__("lui $1, 0xbf80\n\tmtc1 $1, %0" : "=f"(result));
#else
  u32 bits = 0xbf800000u;
  __builtin_memcpy(&result, &bits, 4);
#endif
  return result;
}
