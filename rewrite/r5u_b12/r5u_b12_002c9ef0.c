/* GT PSP EBOOT 0x002c9ef0 - set up the PSMF/MPEG player streams from a PSMF source. */
#include "r5u_b12.h"

void r5u_b12_002c9ef0(R5uObj_002c9d14_value *self, void *source, void *param3)
{
  R5uObj_002c9d14_tmp *entry;
  R5uB12PsmfIo_002c9ef0 psmf_io;
  u8 psmf_init[64];
  u8 psmf_data[0x800];
  u32 stream_offset;
  s32 stream_size;
  u32 psmf_offset;
  u32 psmf_size;
  u32 video_info[2];
  s32 es_size;
  s32 es_out_size;
  u32 psmf_time_start;
  u32 psmf_time_end;
  s32 mode[2];
  s32 stream_type;
  s32 stream_info;
  s32 result;
  s32 video_count;
  s32 audio_count;
  s32 index;
  s32 total;
  s32 count0;
  s32 count15;
  void *stream;
  void *es_buf;
  void *alloc_buf;
  void *psmf_copy;
  void *au;
  u32 i;

  r5u_b12_callee_00308e58(psmf_init);
  r5u_b12_callee_002c9d14(self);
  result = r5u_b12_callee_003089ac((u8 *)self + 0x40, source, param3);
  if (result < 0)
  {
    return;
  }
  self->f_160_u8 = 1;
  GT_STORE_P(psmf_io.buf , psmf_data);
  psmf_io.size = 0x800;
  result = r5u_b12_callee_00308650((u8 *)self + 0x40, &psmf_io);
  if (result != 0x800)
  {
    goto fail_cleanup;
  }
  result = r5u_b12_imp_scePsmfVerifyPsmf_00476f88(psmf_data);
  if (result != 0)
  {
    goto fail_cleanup;
  }
  self->f_310 = r5u_b12_imp_sceMpegRingbufferQueryMemSize_00476dc8(0x400);
  GT_STORE_P(self->f_314_ptr , r5u_b12_callee_003275e0((u32)self->f_310));
  result = r5u_b12_imp_sceMpegRingbufferConstruct_00476d40(self->f_1c0_ringbuffer, 0x400,
      GT_LOAD_P(void, self->f_314_ptr), self->f_310, r5u_b12_callee_002c8db4, self);
  if (result != 0)
  {
    goto fail_cleanup;
  }
  self->f_308 = r5u_b12_imp_sceMpegQueryMemSize_00476db8(0);
  GT_STORE_P(self->f_30c_ptr , r5u_b12_callee_00331840(0x40, (u32)self->f_308));
  GT_STORE_P(self->f_244_ptr , (void *)self->f_240_mpeg_handle);
  result = r5u_b12_imp_sceMpegCreate_00476dd0(self->f_240_mpeg_handle, GT_LOAD_P(void, self->f_30c_ptr),
      self->f_308, self->f_1c0_ringbuffer, 0x200, 0, 0);
  if (result != 0)
  {
    goto fail_cleanup;
  }
  if (self->f_514 < 0)
  {
    goto fail_cleanup;
  }
  mode[0] = -1;
  mode[1] = self->f_514;
  result = r5u_b12_imp_sceMpegAvcDecodeMode_00476d90(GT_LOAD_P(void, self->f_244_ptr), mode);
  if (result != 0)
  {
    goto fail_cleanup;
  }
  stream_offset = 0;
  result = r5u_b12_imp_sceMpegQueryStreamOffset_00476d38(GT_LOAD_P(void, self->f_244_ptr), psmf_data, &stream_offset);
  if (result != 0)
  {
    goto fail_cleanup;
  }
  stream_size = 0;
  result = r5u_b12_imp_sceMpegQueryStreamSize_00476d68(psmf_data, &stream_size);
  if (result != 0)
  {
    goto fail_cleanup;
  }
  psmf_offset = 0;
  result = r5u_b12_imp_scePsmfQueryStreamOffset_00476f98(psmf_data, &psmf_offset);
  if (result != 0)
  {
    goto fail_cleanup;
  }
  psmf_size = 0;
  result = r5u_b12_imp_scePsmfQueryStreamSize_00476fb8(psmf_data, &psmf_size);
  if (result != 0)
  {
    goto fail_cleanup;
  }
  if (stream_offset != psmf_offset)
  {
    goto fail_cleanup;
  }
  if (stream_size != (s32)psmf_size)
  {
    goto fail_cleanup;
  }
  self->f_15c = stream_size;
  self->f_158 = stream_offset;
  self->f_318 = stream_offset;
  psmf_copy = r5u_b12_callee_00331da0(stream_offset);
  GT_STORE_P(self->f_31c_ptr , psmf_copy);
  for (i = 0; i < 0x800; i++)
  {
    ((u8 *)psmf_copy)[i] = psmf_data[i];
  }
  if (psmf_offset > 0x800)
  {
    GT_STORE_P(psmf_io.buf , (u8 *)psmf_copy + 0x800);
    psmf_io.size = (s32)(psmf_offset - 0x800);
    r5u_b12_callee_00308650((u8 *)self + 0x40, &psmf_io);
  }
  result = r5u_b12_imp_scePsmfSetPsmf_00476fd0(self->f_2c8_psmf_handle, psmf_copy);
  if (result != 0)
  {
    goto fail_cleanup;
  }
  r5u_b12_imp_scePsmfGetPsmfVersion_00476fe0(self->f_2c8_psmf_handle);
  psmf_time_start = 0;
  result = r5u_b12_imp_scePsmfGetPresentationStartTime_00476fa8(self->f_2c8_psmf_handle, &psmf_time_start);
  if (result != 0)
  {
    goto fail_cleanup;
  }
  psmf_time_end = 0;
  result = r5u_b12_imp_scePsmfGetPresentationEndTime_00476fc8(self->f_2c8_psmf_handle, &psmf_time_end);
  if (result != 0)
  {
    goto fail_cleanup;
  }
  self->f_324 = psmf_time_end;
  self->f_320 = psmf_time_start;
  count0 = r5u_b12_imp_scePsmfGetNumberOfSpecificStreams_00476fa0(self->f_2c8_psmf_handle, 0);
  r5u_b12_imp_scePsmfGetNumberOfSpecificStreams_00476fa0(self->f_2c8_psmf_handle, 1);
  r5u_b12_imp_scePsmfGetNumberOfSpecificStreams_00476fa0(self->f_2c8_psmf_handle, 2);
  count15 = r5u_b12_imp_scePsmfGetNumberOfSpecificStreams_00476fa0(self->f_2c8_psmf_handle, 0xf);
  total = count0 + count15;
  if (!(count0 > 0 && count15 >= 0 && count0 < 2 && count15 < 2))
  {
    goto fail_cleanup;
  }
  video_count = 0;
  audio_count = 0;
  self->f_330 = (u32)total;
  self->f_161_u8 = 0;
  index = 0;
  entry = (R5uObj_002c9d14_tmp *) self;
  while (total > 0 && index < total)
  {
    stream_type = 0;
    stream_info = 0;
    result = r5u_b12_imp_scePsmfSpecifyStream_00476f90(self->f_2c8_psmf_handle, index);
    if (result != 0)
    {
      goto fail_cleanup;
    }
    result = r5u_b12_imp_scePsmfGetCurrentStreamType_00476fd8(self->f_2c8_psmf_handle, &stream_type, &stream_info);
    if (result != 0)
    {
      goto fail_cleanup;
    }
    au = (u8 *)self + 0x248 + index * 0x40;
    if (stream_type == 0)
    {
      if (video_count < 1)
      {
        result = r5u_b12_imp_scePsmfSpecifyStream_00476f90(self->f_2c8_psmf_handle, index);
        if (result == 0)
        {
          result = r5u_b12_imp_scePsmfCheckEPmap_00476fc0(self->f_2c8_psmf_handle);
          if (result == 0)
          {
            self->f_161_u8 = 1;
          }
        }
        result = r5u_b12_imp_scePsmfGetVideoInfo_00476f80(self->f_2c8_psmf_handle, video_info);
        if (result != 0)
        {
          goto fail_cleanup;
        }
        stream = r5u_b12_imp_sceMpegRegistStream_00476d48(GT_LOAD_P(void, self->f_244_ptr), 0, stream_info);
        if (stream == 0)
        {
          goto fail_cleanup;
        }
        es_buf = r5u_b12_imp_sceMpegMallocAvcEsBuf_00476d98(GT_LOAD_P(void, self->f_244_ptr));
        result = r5u_b12_imp_sceMpegInitAu_00476d30(GT_LOAD_P(void, self->f_244_ptr), es_buf, au);
        if (result != 0)
        {
          goto fail_cleanup;
        }
        video_count = video_count + 1;
        alloc_buf = r5u_b12_callee_003274d8(0x40, (u32)self->f_518 * 0x22000u);
        GT_STORE_P(entry->f_410_ptr , alloc_buf);
        GT_STORE_P(entry->f_3f4_ptr , stream);
        GT_STORE_P(entry->f_3ec_ptr , es_buf);
        GT_STORE_P(entry->f_3e4_ptr , (void *)self);
        GT_STORE_P(entry->f_3f0_ptr , au);
        entry->f_3f8 = (u32)index;
        GT_STORE_P(entry->f_3e8_ptr , GT_LOAD_P(void, self->f_244_ptr));
        entry->f_3fc = video_info[0];
        entry->f_41d = 0;
        entry->f_400 = video_info[1];
        entry->f_408 = psmf_time_start;
        entry->f_404 = 0x200;
        entry->f_414 = 1;
        entry->f_418 = 0;
        entry->f_41c = 0;
        entry->f_40c = 0;
        entry->f_415 = 0;
        entry->f_416 = 0;
      }
    }
    else if (stream_type > 0 && stream_type < 3 && audio_count < 1)
    {
      stream = r5u_b12_imp_sceMpegRegistStream_00476d48(GT_LOAD_P(void, self->f_244_ptr), stream_type, stream_info);
      if (stream == 0)
      {
        goto fail_cleanup;
      }
      es_size = 0;
      es_out_size = 0;
      if (stream_type == 1)
      {
        r5u_b12_imp_sceMpegQueryAtracEsSize_00476de0(GT_LOAD_P(void, self->f_244_ptr), &es_size, &es_out_size);
      }
      else
      {
        r5u_b12_imp_sceMpegQueryPcmEsSize_00476db0(GT_LOAD_P(void, self->f_244_ptr), &es_size, &es_out_size);
      }
      alloc_buf = r5u_b12_callee_00331840(0x40, (u32)es_size);
      if (alloc_buf == 0)
      {
        goto fail_cleanup;
      }
      result = r5u_b12_imp_sceMpegInitAu_00476d30(GT_LOAD_P(void, self->f_244_ptr), alloc_buf, au);
      if (result != 0)
      {
        goto fail_cleanup;
      }
      GT_STORE_P(entry->f_4dc_ptr , stream);
      audio_count = audio_count + 1;
      entry->f_4ec = (u32)(stream_type != 1);
      GT_STORE_P(entry->f_4d4_ptr , alloc_buf);
      GT_STORE_P(entry->f_4cc_ptr , (void *)self);
      GT_STORE_P(entry->f_4d8_ptr , au);
      entry->f_4e0 = (u32)index;
      GT_STORE_P(entry->f_4d0_ptr , GT_LOAD_P(void, self->f_244_ptr));
      entry->f_4f5 = 0;
      entry->f_4f4 = 0;
      entry->f_4e4 = psmf_time_start;
      entry->f_50e = 0;
      entry->f_4e8 = 1;
      entry->f_50d = 0;
      entry->f_4f0 = 0;
      entry->f_4f8 = 1.0f;
      entry->f_4fc = 0;
      entry->f_508 = 0;
      entry->f_50c = 0;
      entry->f_500 = psmf_time_start;
      entry->f_4e9 = 0;
      entry->f_4ea = 0;
    }
    index = index + 1;
  }
  self->f_162_u8 = 1;
  self->f_328 = (u32)video_count;
  self->f_32c = (u32)audio_count;
  return;
fail_cleanup:
  r5u_b12_callee_002c9d14(self);
  return;
}
