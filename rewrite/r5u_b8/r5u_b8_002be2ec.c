/* GT PSP EBOOT 0x002be2ec - install sink and continue record iteration. */
#include "r5u_b8.h"

void r5u_b8_002be2ec(R5uB8State_002be23c *state, R5uB8Sink_002be23c *sink)
{
  GT_STORE_P(state->f_8 , sink);
  r5u_b8_002be23c(state);
}
