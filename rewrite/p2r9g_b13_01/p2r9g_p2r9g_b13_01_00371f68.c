/* GT PSP EBOOT 0x00371f68 - leaf helper */
#include "p2r9g_b13_01.h"
u32 p2r9g_p2r9g_b13_01_00371f68(Arg0Object_7e92d2 *value)
{
  Frame_00371f68 frame;
  u8 word;
  void *aux_ptr;
  void *temp_ptr;
  u8 *call_ptr;
  s8 state;
  void *data_ptr;
  s8 *work_ptr;
  u8 *state_ptr;
  if (value->u8_9 != 'z')
  {
    return (u8) (0);
  }
  aux_ptr = (void *) FUN_00331f60(&value->u8_9);
  temp_ptr = (void *) FUN_00371d14((void *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) (&value->u8_9))) + ((u32) ((__UINTPTR_TYPE__) aux_ptr)))) + 1)), frame.slot_1c);
  state_ptr = (void *) FUN_00371d48(temp_ptr, frame.slot_18);
  data_ptr = state_ptr + 1;
  if (value->s8_8 != '\x01')
  {
    data_ptr = (void *) FUN_00371d14(state_ptr, frame.slot_1c);
  }
  call_ptr = (void *) FUN_00371d14(data_ptr, frame.slot_1c);
  state = value->s8_a;
  work_ptr = &value->s8_a;
  if (state == 'R')
  {
    word = *call_ptr;
  }
  else
  {
    do
    {
      if (state == 'P')
      {
        call_ptr = (void *) FUN_00371da0((*call_ptr) & 0x7f, 0, call_ptr + 1, frame.slot_20);
      }
      else
      {
        if (state != 'L')
        {
          return (u8) (0);
        }
        call_ptr = call_ptr + 1;
      }
      work_ptr = (void *) (((u8 *) work_ptr) + 1);
      state = *work_ptr;
    }
    while (state != 'R');
    word = *call_ptr;
  }
  return (u8) (word);
}
