/* GT PSP EBOOT 0x0033aa3c - append two words to a fixed-size queue table and notify listeners */
#include "gen_bulk2_2c_t.h"

void gen_2c_t_0033aa3c(GenObj_2c_t_arg0_0672e7 *queue, u32 reserved, u32 first_word, u32 second_word)
{
  s32 slot_index;
  s32 count_offset;
  GenObj_2c_t_0033aa3c_ptr *record;

  (void)reserved;
  slot_index = queue->f_640;
  if (99 < slot_index)
  {
    queue->f_640_u32 = 0;
    slot_index = 0;
  }
  count_offset = queue->f_644;
  record = (void *)((u8 *)queue + (slot_index * 8));
  record->f_0 = first_word;
  record->f_4 = second_word;
  queue->f_640 = slot_index + 1;
  if (count_offset < 100)
  {
    queue->f_644 = count_offset + 1;
  }
  gen_callee_0033a908(queue);
  return;
}
