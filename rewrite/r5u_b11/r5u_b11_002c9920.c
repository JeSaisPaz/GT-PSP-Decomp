/* GT PSP EBOOT 0x002c9920 - decode audio access units and fill the audio packet ring. */
#include "r5u_b11.h"

void r5u_b11_002c9920(R5uB11Ctx_002c9920 *ctx, R5uB11Audio_002c9920 *mpeg)
{
  R5uB11AudioPacket_002c9920 packet;
  R5uB11Ring2_002c9920 *ring;
  R5uB11Au_002c9920 *au;
  u32 data_flag;
  u32 au_out;
  u32 chunk_index;
  s32 result;
  s32 timestamp;
  s32 push_result;
  u8 error_retry;
  u8 keep_running;

  data_flag = 1;
  for (;;)
  {
    r5u_callee_003304e0(mpeg->f_80);
    if (mpeg->f_d4 == 0)
    {
      r5u_callee_0033057c(mpeg->f_80);
      return;
    }
    r5u_callee_0033057c(mpeg->f_80);
    if (mpeg->f_cc == 0)
    {
      ring = GT_LOAD_P(R5uB11Ring2_002c9920, mpeg->f_ac);
      r5u_callee_003304e0(ring->f_164);
      error_retry = ctx->f_304;
      result = sceMpegGetAtracAu(mpeg->f_b0, mpeg->f_bc, GT_LOAD_P(R5uB11Au_002c9920, mpeg->f_b8), &au_out);
      r5u_callee_0033057c(ring->f_164);
      if (result != 0)
      {
        if (result != -0x7f9e7fff)
        {
          mpeg->f_d4 = 0;
          goto bottom_delay;
        }
        if (error_retry == 0)
        {
          r5u_callee_002c986c(ctx, mpeg);
        }
        else
        {
          sceKernelDelayThread(10000);
          mpeg->f_c9 = 1;
        }
        continue;
      }
      timestamp = GT_LOAD_P(R5uB11Au_002c9920, mpeg->f_b8)->f_4;
      if (timestamp == -1)
      {
        timestamp = (s32)mpeg->f_c4 + 0x1053;
      }
      mpeg->f_c4 = (u32)timestamp;
      result = r5u_callee_002c8d54(ctx, mpeg, packet.data, &data_flag);
      if (result != 0)
      {
        mpeg->f_d4 = 0;
        goto bottom_delay;
      }
      packet.f_2000 = 0x2000;
      packet.f_2004 = mpeg->f_c4;
      data_flag = 0;
      push_result = r5u_callee_00320580(mpeg->f_a8);
      if (push_result == -1)
      {
        mpeg->f_d4 = 0;
        goto bottom_delay;
      }
      r5u_callee_0032040c(mpeg->f_a8, packet.data, 1);
      goto bottom_delay;
    }
    else if (mpeg->f_cc == 1)
    {
      chunk_index = 0;
      for (;;)
      {
        ring = GT_LOAD_P(R5uB11Ring2_002c9920, mpeg->f_ac);
        r5u_callee_003304e0(ring->f_164);
        error_retry = ctx->f_304;
        keep_running = mpeg->f_d4;
        result = sceMpegGetPcmAu(mpeg->f_b0, mpeg->f_bc, GT_LOAD_P(R5uB11Au_002c9920, mpeg->f_b8), &au_out);
        r5u_callee_0033057c(ring->f_164);
        if (keep_running == 0)
        {
          return;
        }
        if (result != 0)
        {
          if (result != -0x7f9e7fff)
          {
            mpeg->f_d4 = 0;
            goto bottom_delay;
          }
          if (error_retry == 0)
          {
            r5u_callee_002c986c(ctx, mpeg);
          }
          else
          {
            sceKernelDelayThread(10000);
            mpeg->f_c9 = 1;
          }
          continue;
        }
        au = GT_LOAD_P(R5uB11Au_002c9920, mpeg->f_b8);
        timestamp = au->f_4;
        chunk_index = chunk_index + 1;
        if (timestamp == -1)
        {
          timestamp = (s32)mpeg->f_c4 + 0xa3;
        }
        mpeg->f_c4 = (u32)timestamp;
        r5u_callee_00375a88(packet.data + ((s32) ((chunk_index - 1) * 0x140)), GT_LOAD_P(u8, au->f_10), au->f_14);
        sceKernelDelayThread(5000);
        if (((s32) chunk_index) > 15)
        {
          packet.f_2000 = 0x1400;
          packet.f_2004 = mpeg->f_c4;
          push_result = r5u_callee_00320580(mpeg->f_a8);
          if (push_result == -1)
          {
            mpeg->f_d4 = 0;
            goto bottom_delay;
          }
          r5u_callee_0032040c(mpeg->f_a8, packet.data, 1);
          goto bottom_delay;
        }
      }
    }
bottom_delay:
    sceKernelDelayThread(20000);
  }
}
