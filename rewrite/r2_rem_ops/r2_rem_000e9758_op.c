/* GT PSP EBOOT 0x000e9758 - dispatch race UI events to object state */
#include "r2_rem_ops.h"

static __inline__ s16 readS16(const u8 *p);
static __inline__ u16 readU16(const u8 *p);
static __inline__ s32 readS32(const u8 *p);
static __inline__ u32 readU32(const u8 *p);

typedef struct R2RemE9Msg13
{
  s32 f_0;
  s32 f_4;
  s32 f_8;
  s32 f_c;
  s32 f_10;
  GT_PTR32(u8) f_14;
  u32 f_18;
  u32 f_1c;
} R2RemE9Msg13;

void r2_rem_000e9758_op(s32 id, u32 event, u8 *data, u32 length, R2RemE9Obj *self)
{
  R2RemE9Event1 event1;
  R2RemE9Event2 *slot;
  R2RemE9Stream *stream;
  R2RemE9Msg13 msg;
  s32 owner;
  s16 index;
  s16 index2;
  s8 state;
  u8 *payload;
  u32 used;
  u64 result;
  int i;

  owner = GT_LOAD_FN(GtFn_R2RemE9Vt_f_90, GT_LOAD_P(R2RemE9Vt, GT_LOAD_P(R2RemE9Sink, self->sink_538)->vtable)->f_90)(GT_LOAD_P(R2RemE9Sink, self->sink_538), gt_ptr_from_u32(event), data, length, gt_u32_from_ptr(self));
  if (owner == id)
  {
    if (event > 0xd)
      return;
    if (((1U << (event & 0x1f)) & 0x3128U) == 0)
      return;
  }
  switch (event)
  {
    case 0:
      r2_ext_00375a88(GT_LOAD_P(void, self->f_120_ptr), data, length);
      self->f_124 = length >> 1;
      break;
    case 1:
      __builtin_memcpy(&event1, data, sizeof(event1));
      r2_ext_003304e0(gt_u32_from_ptr(self->lock_1c8));
      if (self->event_178.f_0 != 0xffff)
      {
        if (self->event_178.f_8 == event1.f_8 && self->event_178.f_c == event1.f_c)
          goto done_event1;
        state = 0;
        if (event1.f_c < self->event_178.f_c ||
            (event1.f_c == self->event_178.f_c && event1.f_8 < self->event_178.f_8))
          state = 1;
        if (self->byte_52a == state)
          goto done_event1;
      }
      __builtin_memcpy(&self->event_178, &event1, sizeof(event1));
      self->byte_529 = 1;
      self->byte_528 = 0;
    done_event1:
      r2_ext_0033057c(self->lock_1c8);
      return;
    case 2:
      index = readS16(data);
      slot = &self->events_218[index];
      __builtin_memcpy(slot, data, 0x90);
      slot->flag_89 = 1;
      break;
    case 3:
      self->byte_527 = 1;
      self->f_208 = readS32(data);
      self->f_20c = readS32(data + 4);
      self->byte_52c = 0;
      self->f_200 = (s32)readS16(data + 8);
      if (readS16(data + 10) == 0)
        self->vals_458[0] = 0xffff;
      else
      {
        for (i = 0; i < 4; i++)
          self->vals_458[i] = readU16(data + 0xc + i * 2);
      }
      for (i = 0; i < 4; i++)
        self->bytes_4ac[i] = data[i + 0x14];
      self->byte_52b = 1;
      break;
    case 4:
      break;
    case 5:
      state = 3;
      if (readS32(data) == 0 && readS32(data + 4) == 0)
      {
        state = 1;
        if (data[10] == 0)
          state = 2;
      }
      r2_ext_003304e0(gt_u32_from_ptr(self->lock_1c8));
      index = readS16(data + 8);
      if (state == 1)
      {
        if (self->f_548 == (u32)-1 || self->f_548 != self->f_54c)
          self->flags_460[index] = 0;
        else
          self->flags_460[index] = state;
      }
      else
        self->flags_460[index] = state;
      self->pairs_468[index].f_0 = readS32(data);
      self->pairs_468[index].f_4 = readS32(data + 4);
      self->flags_4a8[index] = data[0xb];
      r2_ext_0033057c(self->lock_1c8);
      return;
    case 6:
      r2_ext_003304e0(gt_u32_from_ptr(self->lock_1c8));
      self->flags_210[id] = 1;
      result = GT_LOAD_FN(GtFn_R2RemE9Vt_f_18, GT_LOAD_P(R2RemE9Vt, self->vtable_0)->f_18)(self, 0);
      self->streams_4c0[0].f_18 = (u32)result;
      self->streams_4c0[0].f_1c = (u32)(result >> 32);
      ((u8 *)&self->streams_4c0[0])[id] = (u8)(self->streams_4c0[0].limit_10 / 0x3fc + 1);
      self->streams_4c0[0].state_8 = 2;
      r2_ext_0033057c(self->lock_1c8);
      return;
    case 7:
      index = data[2];
      stream = &self->streams_4c0[index];
      if (GT_LOAD_P(u8, stream->ptr_c) != 0)
      {
        r2_ext_00375a88(GT_LOAD_P(u8, stream->ptr_c) + (u32)data[1] * 0x3fc, data + 4, (u32)data[0]);
        used = stream->f_4 + (u32)data[0];
        stream->f_4 = used;
        if (stream->limit_10 <= used && stream->state_8 == 3)
        {
          stream->state_8 = 4;
          return;
        }
      }
      break;
    case 8:
      r2_ext_003304e0(gt_u32_from_ptr(self->lock_1c8));
      index2 = readS16(data + 10);
      self->pairs_488[index2].f_0 = readS32(data);
      self->pairs_488[index2].f_4 = readS32(data + 4);
      self->flags_4b0[index2] = data[0xc];
      r2_ext_0033057c(self->lock_1c8);
      return;
    case 9:
      payload = data + 4;
      if (data[3] != 0)
        payload = 0;
      if (GT_LOAD_FN(GtFn_R2RemE9Stream_cb_0, self->streams_4c0[1].cb_0) != 0)
      {
        GT_LOAD_FN(GtFn_R2RemE9Stream_cb_0, self->streams_4c0[1].cb_0)((s8)data[0], (s8)data[1], payload, data[2],
                                  self->streams_4c0[1].f_4);
        return;
      }
      break;
    case 10:
      if (GT_LOAD_FN(GtFn_R2RemE9Stream_cb_0, self->streams_4c0[1].cb_0) != 0)
      {
        GT_LOAD_FN(GtFn_R2RemE9Stream_cb_0, self->streams_4c0[1].cb_0)((s8)data[0], -1, 0, 0, self->streams_4c0[1].f_4);
        return;
      }
      break;
    case 0xb:
      if (GT_LOAD_FN(GtFn_R2RemE9Stream_cb_14, self->streams_4c0[1].cb_14) == 0)
        return;
      GT_LOAD_FN(GtFn_R2RemE9Stream_cb_14, self->streams_4c0[1].cb_14)((s8)data[8], data, self->streams_4c0[1].f_18);
      return;
    case 0xc:
      self->byte_527 = 1;
      self->byte_52c = 1;
      self->f_500 = readU32(data);
      self->f_504 = readU32(data + 4);
      for (i = 0; i < 4; i++)
        self->bytes_4ac[i] = data[i + 8];
      self->byte_52b = 1;
      break;
    case 0xd:
      msg.f_0 = 0x21;
      msg.f_4 = 0;
      msg.f_8 = 0;
      msg.f_1c = 0;
      msg.f_c = id;
      msg.f_10 = id;
      GT_STORE_P(msg.f_14 , data);
      msg.f_18 = length;
      r2_ext_00305538(&msg);
      return;
    case 0xe:
      if (readS16(data) == -1)
        return;
      self->f_510 = (s32)readS16(data);
      break;
    default:
      return;
  }
}

static __inline__ s16 readS16(const u8 *p)
{
  s16 v;
  __builtin_memcpy(&v, p, 2);
  return v;
}
static __inline__ u16 readU16(const u8 *p)
{
  u16 v;
  __builtin_memcpy(&v, p, 2);
  return v;
}
static __inline__ s32 readS32(const u8 *p)
{
  s32 v;
  __builtin_memcpy(&v, p, 4);
  return v;
}
static __inline__ u32 readU32(const u8 *p)
{
  u32 v;
  __builtin_memcpy(&v, p, 4);
  return v;
}
