/* GT PSP EBOOT 0x00342fb0 - open and start a serialized audio stream */
#include "gen_bulk2_33_a_nt.h"

typedef struct __attribute__((aligned(16))) {
    u8 first[6];
    u8 second[26];
} SerializeFrame_00342fb0;

u32 gen_33_a_nt_00342fb0(GenObj_33_a_nt_arg0_9afa9f *object, u32 channel, u32 flags, u16 sample_rate)
{
  SerializeFrame_00342fb0 frame;
  u16 result_value;
  s32 stream_state;
  GenObj_33_a_nt_00342fb0_ptr *stream_entry;
  u32 query_result;
  u8 *base = (u8 *)object;

  if ((s8)object->f_8c == 0)
  {
    return 0;
  }
  stream_state = (s32)gen_callee_00476e10(base + 0x70, 0, 0x2000, 0);
  if (stream_state < 0)
  {
    return 0;
  }
  stream_entry = GT_LOAD_FN(GenVfn_00342fb0_1, GT_LOAD_P(GenVt_00342fb0_object, object->f_0)->f_a0)(object, 0);
  stream_entry->f_0 = stream_state;
  gen_callee2_0033b8c0((u8 *)stream_entry + 4, base + 0x70);
  stream_entry->f_30 = 1;
  stream_entry->f_32 = 1;
  gen_callee2_00332018(frame.first, 0xff, 6);
  gen_callee_0033ba98(frame.second);
  gen_callee2_0033b8c0(frame.second, frame.first);
  gen_callee_0033ba3c(frame.second, sample_rate);
  stream_state = stream_entry->f_0;
  query_result = (u32)gen_callee_0033b8a0(frame.second);
  result_value = gen_callee_0033ba54(frame.second);
  stream_state = (s32)gen_callee_00476e48((u32)stream_state, query_result, (u32)result_value, channel, flags, 1000000, 1);
  if (stream_state < 0)
  {
    stream_entry->f_0 = -1;
    GT_LOAD_FN(GenVfn_00342fb0_2, GT_LOAD_P(GenVt_00342fb0_object, object->f_0)->f_a8)(object, stream_entry);
    return 0;
  }
  GT_LOAD_FN(GenVfn_00342fb0_2, GT_LOAD_P(GenVt_00342fb0_object, object->f_0)->f_a8)(object, stream_entry);
  return 1;
}
