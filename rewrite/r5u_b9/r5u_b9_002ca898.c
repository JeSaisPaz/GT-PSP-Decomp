/* GT PSP EBOOT 0x002ca898 - wait for MPEG ring buffer while playback flags allow it. */
#include "r5u_b9.h"

u32 r5u_b9_002ca898(R5uB9Mpeg_002ca898 *mpeg)
{
  for (;;)
  {
    u8 c304;
    u8 leave;
    s32 no_space;

    r5u_callee_003304e0(mpeg->f_164);
    c304 = mpeg->f_304;
    leave = mpeg->f_306;
    no_space = 1;
    if (mpeg->f_305 == 0)
    {
      leave = 1;
    }
    else if (leave == 0)
    {
      no_space = (sceMpegRingbufferAvailableSize(mpeg->f_1c0) == 0);
    }
    r5u_callee_0033057c(mpeg->f_164);
    if (leave != 0)
    {
      break;
    }
    if (no_space != 0 || c304 != 0)
    {
      sceKernelDelayThread(5000);
    }
    else
    {
      r5u_callee_002ca7a8(mpeg);
    }
  }
  return r5u_callee_002ca768(mpeg);
}
