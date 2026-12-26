/* GT PSP EBOOT 0x003309c4 - remove a waiter from the queue, hand off its slot and wake waiting threads */
#include "gen_bulk2_2c_s.h"

u32 gen_2c_s_003309c4(GenObj_2c_s_arg0_8af0f9 *object, s8 notify)
{
  s32 wait_state;
  u8 early_return;
  s32 pending_count;
  u32 wake_result;
  s32 nested_state;
  s32 handoff_state;
  GenObj_2c_s_003309c4_ptr2 *waiter;
  s32 *thread_slot;

  wait_state = gen_callee_0032a6dc();
  wake_result = gen_callee_00476888();
  if ((object->f_20 == 0) || (((u32)wait_state) != object->f_18))
  {
    handoff_state = -1;
    early_return = 1;
    waiter = 0;
  }
  else
  {
    pending_count = object->f_20 + (-1);
    object->f_20 = pending_count;
    waiter = 0;
    if (pending_count == 0)
    {
      waiter = GT_LOAD_P(void, object->f_10_ptr);
      object->f_18 = 0xffffffff;
      object->f_10 = 0;
      object->f_14 = 0;
      if (waiter == 0)
      {
        waiter = GT_LOAD_P(void, object->f_0_ptr);
        object->f_4 = 0;
        object->f_0 = 0;
      }
    }
    handoff_state = -1;
    if (notify == '\0')
    {
      early_return = 0;
    }
    else
    {
      early_return = 0;
      if (((u32)pending_count) == object->f_24)
      {
        handoff_state = object->f_1c;
        object->f_24 = 0xffffffff;
        object->f_1c = 0xffffffff;
      }
    }
  }
  gen_callee_004768a8(wake_result);
  if (early_return)
  {
    return 1;
  }
  wake_result = 1;
  nested_state = handoff_state;
  if (waiter != 0)
  {
    nested_state = gen_callee_0032a0b0();
    do
    {
      thread_slot = (s32 *)(void *)((u8 *)waiter + 4);
      waiter = GT_LOAD_P(GenObj_2c_s_003309c4_ptr2, waiter->f_0);
      if (wait_state == *thread_slot)
      {
        wake_result = 0;
      }
      else
      {
        gen_callee_00476990((u32)*thread_slot);
      }
    }
    while (waiter != 0);
    if (handoff_state != -1)
    {
      goto finish_handoff;
    }
  }
  handoff_state = nested_state;
  if (nested_state == -1)
  {
    return wake_result;
  }
finish_handoff:
  gen_callee2_0032a0a4((u32)handoff_state);
  return wake_result;
}
