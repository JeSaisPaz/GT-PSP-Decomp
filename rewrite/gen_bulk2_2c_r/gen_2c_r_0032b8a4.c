/* GT PSP EBOOT 0x0032b8a4 - copy 26 per-thread records and attach the final descriptor word */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032b8a4(s32 object_offset, u32 reserved, u32 *destination_buffer)
{
  u32 *source_cursor;
  u32 *source_end;
  u32 copy_status;
  u32 payload_a;
  u32 payload_b;
  u32 payload_c;
  GenObj_2c_r_0032b8a4_ptr2 *destination_entry;
  GenObj_2c_r_0032b8a4_ptr3 *source_entry;
  u32 *write_cursor;
  (void)reserved;

  source_cursor = gen_callee_0032b854(object_offset, reserved);
  copy_status = 0;
  write_cursor = destination_buffer;
  if (source_cursor != 0)
  {
    gen_callee2_003304e0(object_offset + 0x8fc);
    source_end = source_cursor + 0x68;
    do
    {
      source_entry = (void *)source_cursor;
      destination_entry = (void *)write_cursor;
      payload_a = source_entry->f_4;
      payload_b = source_entry->f_8;
      payload_c = source_entry->f_c;
      destination_entry->f_0 = source_entry->f_0;
      source_cursor = source_cursor + 4;
      destination_entry->f_4 = payload_a;
      destination_entry->f_8 = payload_b;
      destination_entry->f_c = payload_c;
      write_cursor = &destination_entry->f_10;
    }
    while (source_cursor != source_end);
    copy_status = *source_cursor;
    destination_entry->f_14 = source_entry->f_14;
    destination_entry->f_10 = copy_status;
    gen_callee2_0033057c(object_offset + 0x8fc);
    copy_status = 1;
  }
  return copy_status;
}
