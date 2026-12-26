/* GT PSP EBOOT 0x002b3988 - lookup or insert a packed bitfield entry */
#include "r5_up90.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

static __inline__ u32 up90_align(const void *base, s32 byte_delta)
{
  return gt_ptr_misalign((const u8 *)base + byte_delta, 4);
}

static __inline__ const u32 *up90_word_ptr(const void *base, s32 byte_delta)
{
  const u8 *address = (const u8 *)base + byte_delta;
  return (const u32 *)(address - gt_ptr_misalign(address, 4));
}

static __inline__ u32 up90_word_at(const void *base, s32 byte_delta)
{
  return *up90_word_ptr(base, byte_delta);
}

static __inline__ s32 up90_s32_at(const void *base, s32 byte_delta)
{
  return *(const s32 *)up90_word_ptr(base, byte_delta);
}

static __inline__ u32 up90_pointer_bits(const void *pointer)
{
  union { GT_PTR32(const void) p; u32 u; } v;
  GT_STORE_P(v.p , pointer);
  return v.u;
}

static __inline__ u32 up90_merge(u32 old_word, const void *base, s32 src_delta, s32 dst_delta)
{
  u32 src_align = up90_align(base, src_delta);
  u32 dst_align = up90_align(base, dst_delta);
  u32 src_word = (u32)up90_s32_at(base, src_delta);
  u32 dst_word = up90_word_at(base, dst_delta);
  return (((src_word << ((3 - src_align) * 8))
           | (old_word & (0xffffffffu >> (((src_align + 1) * 8) & 31u))))
          & (0xffffffffu << (((4 - dst_align) * 8) & 31u)))
         | (dst_word >> (dst_align * 8));
}

static __inline__ void up90_set_word(void *base, u32 byte_offset, u32 value)
{
  *(u32 *)((u8 *)base + byte_offset) = value;
}

void r5_up90_002b3988(GenObj_up90_arg0_0cb06d *source, GenObj_up90_arg1_77a7ed *input,
                      u32 field_a, u32 field_b, u32 field_c, u32 field_d,
                      u32 field_e, u32 field_f)
{
  GenFrame_002b3988 frame;
  s32 table_count;
  s32 incoming_count;
  s32 entry_index;
  u32 entry_offset;
  u32 source_entry_offset;
  u32 slot_index;
  u32 table_word;
  u32 *entry_bits;
  u8 *incoming_entry;
  u8 *existing_entry;
  u64 match;
  GenObj_up90_002b3988_ptr *node;
  incoming_count = input->f_1480;
  if (0 < incoming_count)
  {
    frame.f_40 = 0;
    entry_bits = (u32 *)((u8 *)input + 0xa0);
    entry_offset = 0;
    do
    {
      table_count = source->f_1480;
      incoming_entry = (u8 *)input + entry_offset;
      if (table_count < 0x20)
      {
        if (0 < table_count)
        {
          entry_index = 0;
          source_entry_offset = 0;
          existing_entry = (u8 *)source;
          do
          {
            match = callee_83afe4_00331fd8(existing_entry, incoming_entry);
            if ((s32)match == 0)
            {
              field_b = up90_merge(field_b, entry_bits, -0x15, -24);
              field_a = up90_merge(field_a, entry_bits, -0x11, -20);
              field_c = up90_merge(field_c, entry_bits, -0xd, -16);
              field_d = up90_merge(field_d, entry_bits, -9, -12);
              field_e = up90_merge(field_e, entry_bits, -5, -8);
              field_f = up90_merge(field_f, entry_bits, -1, -4);
              node = (GenObj_up90_002b3988_ptr *)((u8 *)source + source_entry_offset + 0x80);
              node->f_0 = up90_merge((u32)(match >> 32), entry_bits, -0x1d, -32);
              node->f_4 = entry_bits[-7];
              node->f_8 = field_b;
              node->f_c = field_a;
              node->f_10 = field_c;
              node->f_14 = field_d;
              node->f_18 = field_e;
              node->f_1c = field_f;
              up90_set_word(source, source_entry_offset + 0xa0, *entry_bits);
              incoming_count = input->f_1480;
              goto next_entry;
            }
            entry_index = entry_index + 1;
            source_entry_offset = source_entry_offset + 0xa4;
            existing_entry = existing_entry + 0xa4;
          }
          while (entry_index != table_count);
        }
        table_word = 0x80;
        callee_00378830((u8 *)source + table_count * 0xa4, incoming_entry, 0x80);
        slot_index = source->f_1480_u32;
        field_b = up90_merge(field_b, entry_bits, -0x1d, -32);
        field_d = up90_merge(field_d, entry_bits, -0x19, -28);
        node = (GenObj_up90_002b3988_ptr *)((u8 *)source + slot_index * 0xa4 + 0x80);
        field_a = up90_merge(table_word, entry_bits, -9, -12);
        field_c = up90_merge(field_c, entry_bits, -5, -8);
        field_e = up90_merge(field_e, entry_bits, -1, -4);
        node->f_0 = field_b;
        node->f_4 = field_d;
        node->f_8 = up90_merge(slot_index * 0x20, entry_bits, -0x15, -24);
        node->f_c = up90_merge(slot_index, entry_bits, -0x11, -20);
        node->f_10 = up90_merge(up90_pointer_bits(incoming_entry), entry_bits, -0xd, -16);
        node->f_14 = field_a;
        node->f_18 = field_c;
        node->f_1c = field_e;
        up90_set_word(source, slot_index * 0xa4 + 0xa0, *entry_bits);
        source->f_1480 = source->f_1480 + 1;
        incoming_count = input->f_1480;
      }
      next_entry:
      entry_offset = entry_offset + 0xa4;
      frame.f_40 = frame.f_40 + 1;
      entry_bits = entry_bits + 0x29;
    }
    while (frame.f_40 < incoming_count);
  }
  return;
}
