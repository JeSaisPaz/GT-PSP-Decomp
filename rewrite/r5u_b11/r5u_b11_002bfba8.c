/* GT PSP EBOOT 0x002bfba8 - polling loop that feeds captured frames to the director. */
#include "r5u_b11.h"

void r5u_b11_002bfba8(R5uB11Sched_002bfba8 *sched)
{
  R5uB11Ctx_002bfba8 ctx;
  char buffer[388];
  float fvalue;
  s32 state;
  s32 result;

  state = 0;
  r5u_callee_002beedc(&ctx);
  fvalue = sched->f_c;
  for (;;)
  {
    for (;;)
    {
      if (sched->f_5 != 0)
      {
        r5u_callee_002beeec(&ctx);
        return;
      }
      if (r5u_callee_00329e00() == 0)
      {
        break;
      }
      sceKernelDelayThread(1000000);
    }
    result = sched->f_8;
    if (result >= 0)
    {
      sched->f_8 = -1;
      switch (result)
      {
        case 0:
          r5u_callee_002beeec(&ctx);
          state = 0;
          break;
        case 1:
          if (state != 1)
          {
            if (state != 2 && sched->f_ca8 != 0)
            {
              r5u_callee_002bf91c(sched);
            }
            goto feed_frame;
          }
          break;
        case 2:
          r5u_callee_002bef5c(&ctx);
          state = 2;
          break;
        case 3:
          r5u_callee_002beeec(&ctx);
          r5u_callee_002bf91c(sched);
feed_frame:
          state = r5u_callee_002bfa98(sched, buffer, 0x180);
          if (state == 0)
          {
            state = 1;
          }
          else
          {
            r5u_callee_002bf38c(&ctx, buffer, 0, 0.0f, fvalue);
            state = 1;
          }
          break;
        case 5:
          state = 3;
          r5u_callee_002bef90(&ctx, sched->f_10);
          break;
      }
    }
    if (r5u_callee_002befe0(&ctx) == 0)
    {
      if (state == 1)
      {
        r5u_callee_002beeec(&ctx);
        if (r5u_callee_002bf91c(sched) == 0)
        {
          sceKernelDelayThread(1000000);
        }
        else
        {
          if (r5u_callee_002bfa98(sched, buffer, 0x180) != 0)
          {
            r5u_callee_002bf38c(&ctx, buffer, 0, 0.0f, fvalue);
          }
        }
      }
      else if (state == 3)
      {
        r5u_callee_002beeec(&ctx);
        state = 0;
      }
    }
    else if (fvalue != sched->f_c)
    {
      fvalue = sched->f_c;
      r5u_callee_002befb8(&ctx, fvalue);
    }
    sceKernelDelayThread(50000);
  }
}
