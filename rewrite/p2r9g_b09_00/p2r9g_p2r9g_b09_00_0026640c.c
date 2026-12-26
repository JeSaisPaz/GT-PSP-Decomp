/* GT PSP EBOOT 0x0026640c - leaf helper */
#include "p2r9g_b09_00.h"
void *p2r9g_p2r9g_b09_00_0026640c(void *value, Arg1Object_2111a3 *value2)
{
  Frame_0026640c frame;
  u8 word;
  s32 offset;
  void *aux_ptr;
  u32 state;
  u32 *temp_ptr;
  s8 *cursor;
  cursor = (void *) GT_LOAD_P(void, value2->voidptr_4);
  GT_STORE_P(frame.slot_3c , (void *) gen_arru8_00570fdc);
  aux_ptr = (void *) ((__INTPTR_TYPE__) (*cursor));
  offset = (s32) ((__INTPTR_TYPE__) aux_ptr);
  if (offset == 0)
  {
    FUN_b3b3_00384f44(value, &frame.slot_3c);
  }
  else
  {
    word = 0;
    if (((0x19 < (offset - 0x41U)) && (0x19 < (offset - 0x61U))) && ((word = 1, offset == 0x5f)))
    {
      word = 0;
    }
    while (aux_ptr != ((void *) ((__INTPTR_TYPE__) '\0')))
    {
      offset = (s32) ((__INTPTR_TYPE__) aux_ptr);
      if ((((offset - 0x30U) < 10) || (((offset - 0x41U) < 0x1a) || ((offset - 0x61U) < 0x1a))) || (offset == 0x5f))
      {
        state = (*((s32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc)))) + 1;
        if (((*((u32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-8)))) < state) || (0 < (*((s32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-4))))))
        {
          FUN_003824ec(&frame.slot_3c, state);
          offset = *((s32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc)));
        }
        else
        {
          offset = *((s32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc)));
        }
      }
      else
      {
        if (offset == 0x27)
        {
          state = (*((s32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc)))) + 1;
          if (((*((u32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-8)))) < state) || (0 < (*((s32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-4))))))
          {
            FUN_003824ec(&frame.slot_3c, state);
            offset = *((s32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc)));
          }
          else
          {
            offset = *((s32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc)));
          }
          GT_LOAD_P(u8, frame.slot_3c)[offset] = (u8) ((__UINTPTR_TYPE__) ((void *) ((u8 *) ((__INTPTR_TYPE__) 0x5c))));
          *((u32 *) ((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, frame.slot_3c))) + (-4))))) = 0;
          *((u32 *) ((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, frame.slot_3c))) + (-0xc))))) = state;
          GT_LOAD_P(u8, frame.slot_3c)[state] = 0;
          aux_ptr = (void *) ((__INTPTR_TYPE__) (*cursor));
        }
        state = (*((s32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc)))) + 1;
        if (((*((u32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-8)))) < state) || (0 < (*((s32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-4))))))
        {
          FUN_003824ec(&frame.slot_3c, state);
          offset = *((s32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc)));
        }
        else
        {
          offset = *((s32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc)));
        }
        word = 1;
      }
      GT_LOAD_P(u8, frame.slot_3c)[offset] = (u8) ((__UINTPTR_TYPE__) ((void *) ((void *) aux_ptr)));
      cursor = cursor + 1;
      *((u32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-4))) = 0;
      *((u32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc))) = state;
      GT_LOAD_P(u8, frame.slot_3c)[state] = 0;
      aux_ptr = (void *) ((__INTPTR_TYPE__) (*cursor));
    }

    GT_STORE_P(frame.slot_38[0] , (void *) gen_arru8_00570fdc);
    if (word)
    {
      fn_str_basic_string_append_003ead1c(frame.slot_38, gen_arru8_004ac4cc, 1);
      FUN_00385054(frame.slot_38, &frame.slot_3c);
      fn_str_basic_string_append_003ead1c(frame.slot_38, gen_arru8_004ac4cc, 1);
    }
    else
    {
      FUN_003815e0(frame.slot_38, &frame.slot_3c);
    }
    FUN_b3b3_00384f44(value, frame.slot_38);
    temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_38[0]) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_38[0]), gen_arru32_00570fd0))
    {
      FUN_0038142c(temp_ptr, frame.slot_3f);
    }
  }
  temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc));
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_3c), gen_arru32_00570fd0))
  {
    FUN_0038142c(temp_ptr, &frame.slot_40);
  }
  return value;
}
