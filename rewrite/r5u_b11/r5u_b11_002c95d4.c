/* GT PSP EBOOT 0x002c95d4 - decode a video access unit and append it to the frame ring. */
#include "r5u_b11.h"

void r5u_b11_002c95d4(R5uB11Ctx_002c95d4 *ctx, R5uB11Mpeg_002c95d4 *mpeg)
{
  R5uB11Ring_002c95d4 *ring;
  R5uB11ApSlot_002c95d4 *slot;
  u32 au_out;
  s32 au_result;
  s32 timestamp;
  s32 out_values[3];
  s32 out_result;
  u8 error_retry;

  for (;;)
  {
    for (;;)
    {
      r5u_callee_003304e0(mpeg->f_84);
      if (mpeg->f_e8 == 0)
      {
        r5u_callee_0033057c(mpeg->f_84);
        return;
      }
      r5u_callee_0033057c(mpeg->f_84);
      r5u_callee_003304e0(GT_LOAD_P(R5uB11AuState_002c95d4, mpeg->f_b0)->f_164);
      error_retry = ctx->f_304;
      au_result = sceMpegGetAvcAu(mpeg->f_b4, mpeg->f_c0, GT_LOAD_P(R5uB11Au_002c95d4, mpeg->f_bc), &au_out);
      r5u_callee_0033057c(GT_LOAD_P(R5uB11AuState_002c95d4, mpeg->f_b0)->f_164);
      if (au_result != 0)
      {
        break;
      }
      timestamp = GT_LOAD_P(R5uB11Au_002c95d4, mpeg->f_bc)->f_4;
      if (timestamp == -1)
      {
        timestamp = (s32)mpeg->f_d4 + 0xbbb;
      }
      mpeg->f_d4 = (u32)timestamp;
      out_result = r5u_callee_002c8d34(ctx, mpeg, GT_LOAD_P(void, mpeg->f_dc), out_values);
      if (out_result != 0)
      {
        goto stop;
      }
      if (out_values[0] != 0)
      {
        r5u_callee_00330888(mpeg);
        ring = GT_LOAD_P(R5uB11Ring_002c95d4, mpeg->f_ac);
        if (ring->f_18 == ring->f_c)
        {
          r5u_callee_00330b2c(mpeg);
          r5u_callee_003304e0(mpeg->f_84);
          if (mpeg->f_e8 == 0)
          {
            r5u_callee_0033057c(mpeg->f_84);
            r5u_callee_00330b24(mpeg);
            return;
          }
          r5u_callee_0033057c(mpeg->f_84);
          ring = GT_LOAD_P(R5uB11Ring_002c95d4, mpeg->f_ac);
        }
        slot = (R5uB11ApSlot_002c95d4 *)(GT_LOAD_P(u8, ring->f_10) + (ring->f_4 * (s32)ring->f_14));
        r5u_callee_00375a88(GT_LOAD_P(u8, slot->f_0), GT_LOAD_P(void, mpeg->f_dc), ctx->f_518 * 0x22000u);
        slot->f_8 = (u32)timestamp;
        slot->f_c = mpeg->f_d8;
        mpeg->f_d8 = mpeg->f_d8 + 1;
        r5u_callee_00320a8c(ring, 1);
        r5u_callee_00330b24(mpeg);
      }
      sceKernelDelayThread(2000);
    }
    if (au_result != -0x7f9e7fff)
    {
      break;
    }
    if (error_retry == 0)
    {
      r5u_callee_002c94a8(ctx, mpeg);
    }
    else
    {
      sceKernelDelayThread(10000);
      mpeg->f_e1 = 1;
    }
  }
stop:
  mpeg->f_e8 = 0;
}
