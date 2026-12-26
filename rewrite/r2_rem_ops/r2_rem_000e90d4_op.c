/* GT PSP EBOOT 0x000e90d4 - forward a short input event to the sink */
#include "r2_rem_ops.h"

typedef struct R2E90d4Packet
{
  u32 word_0;
  u32 word_4;
  u8 byte_8;
  u8 pad_9[3];
} R2E90d4Packet;

u32 r2_rem_000e90d4_op(R2RemE9Obj *self, u32 value_word, u8 *data)
{
  u8 value = (u8) value_word;
  R2E90d4Packet packet;

  __builtin_memcpy(&packet.word_0, data, 4);
  __builtin_memcpy(&packet.word_4, data + 4, 4);
  packet.byte_8 = value;
  return GT_LOAD_FN(GtFn_R2RemE9Vt_f_f4, GT_LOAD_P(R2RemE9Vt, GT_LOAD_P(R2RemE9Sink, self->sink_538)->vtable)->f_f4)(GT_LOAD_P(R2RemE9Sink, self->sink_538), 0, -1, 0xb, &packet, 0xc);
}
