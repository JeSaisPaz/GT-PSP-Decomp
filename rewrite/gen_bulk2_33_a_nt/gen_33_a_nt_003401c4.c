/* GT PSP EBOOT 0x003401c4 - dispatch setup and broadcast notifications for a channel */
#include "gen_bulk2_33_a_nt.h"

typedef struct __attribute__((aligned(16))) {
    u32 control_words[4];
    u8 buffers[96];
} DispatchFrame_003401c4;

void gen_33_a_nt_003401c4(GenObj_33_a_nt_arg0_0ad7c4 *object, u32 reserved_a, u32 lookup_key, GenObj_33_a_nt_arg3_b82320 *replacement, s32 event_kind, u32 reserved_b, u32 field_a, u32 field_b)
{
  DispatchFrame_003401c4 frame;
  u16 selected_channel;
  GenObj_33_a_nt_003401c4_ptr *slot;
  GenObj_33_a_nt_003401c4_ptr2 *node;
  u16 *payload;
  u8 *base = (u8 *)object;

  (void)reserved_a;
  (void)reserved_b;
  if (event_kind != 0xc)
  {
    return;
  }
  slot = gen_callee_0033b144(base + 0x8dc, lookup_key);
  if (slot == 0)
  {
    return;
  }
  slot->f_38 = field_a;
  slot->f_3c = field_b;
  slot->f_28 = 4;
  if (((u16) replacement->f_8) == 0)
  {
    slot->f_2 = slot->f_0;
  }
  else
  {
    slot->f_2 = ((u16) replacement->f_8);
  }
  selected_channel = GT_LOAD_FN(GenVfn_003401c4_1, GT_LOAD_P(GenVt_003401c4_object, object->f_0)->f_98)(object);
  frame.control_words[2] = (u32)object->f_944;
  object->f_bd0 = selected_channel;
  frame.control_words[0] = 0;
  frame.control_words[1] = 0;
  frame.control_words[3] = 0;
  gen_callee2_0033c950(object, slot, 0x4e22, &frame.control_words[0], 0x10, 1);
  gen_callee_0033b478(frame.buffers + 8);
  gen_callee2_00332018(frame.buffers, 0, 0x58);
  gen_callee_0033a7fc(frame.buffers + 8, slot);
  gen_callee3_0033ea90(object, 0x4e24, frame.buffers, 0x58, 0, 1, 0, 0);
  node = gen_callee2_0033b3c8(base + 0x8dc);
  if (node != 0)
  {
    for (;;)
    {
      payload = GT_LOAD_P(void, node->f_0);
      if ((payload != 0) && ((void *)slot != (void *)payload))
      {
        gen_callee2_0033a7fc(frame.buffers + 8, payload);
        gen_callee2_0033c950(object, slot, 0x4e24, frame.buffers, 0x58, 1);
      }
      node = GT_LOAD_P(GenObj_33_a_nt_003401c4_ptr2, node->f_8);
      if (node == 0)
      {
        break;
      }
    }
  }
  return;
}
