/* GT PSP EBOOT 0x004420c4 - leaf helper */
#include "r8u_t20.h"

float r8u_t20_004420c4(void *value)
{
  float fvalue;
  fvalue = (float) gen_callee_003b7e94(value, value);
  return r8u_sqrt(fvalue);
}
