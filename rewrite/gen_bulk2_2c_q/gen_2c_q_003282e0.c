/* GT PSP EBOOT 0x003282e0 - clear the counters and the sixteen-word table in a queue */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_003282e0(GenObj_2c_q_arg0_ef6da3 *queue)
{
  u32 *slots;
  s32 index;

  queue->f_4 = 0;
  queue->f_8 = 0;
  queue->f_c = 0;
  slots = (u32 *)(void *)((u8 *)queue + 0x10);
  for (index = 0; index < 16; index++)
  {
    slots[index] = 0;
  }
  queue->f_54 = 0xffffffff;
  queue->f_50 = 0;
  return;
}
