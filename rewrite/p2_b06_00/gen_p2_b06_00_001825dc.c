/* GT PSP EBOOT 0x001825dc - leaf helper */
#include "p2_b06_00.h"
s32 gen_p2_b06_00_001825dc(u32 value)
{
  Frame_001825dc frame;
  s32 state;
  s32 status;
  u32 mode;
  s32 flag;
  u32 *aux_ptr;
  s32 offset;
  state = FUN_001e89c8(value);
  if (state == 0x2f)
  {
    state = FUN_001e89c8(value);
    if (state == 0x2f)
    {
      do
      {
        state = FUN_001e89c8(value);
        if (state == (-1))
        {
          return -1;
        }
      }
      while (state != 10);
    }
    else
      if (state == 0x2a)
    {
      status = FUN_001e89c8(value);
      state = -1;
      if (status != (-1))
      {
        state = FUN_02d4_001e89c8(value, 0xffffffff);
        if (state != (-1))
        {
          offset = 1;
          while (1)
          {
            flag = state;
            if (status == 0x2a)
            {
              offset = offset - ((u32) (flag == 0x2f));
            }
            if (status == 0x2f)
            {
              offset = offset + ((u32) (flag == 0x2a));
            }
            state = FUN_001e89c8(value);
            if (state == (-1))
              break;
            status = flag;
            if (offset == 0)
            {
              return state;
            }
          }

          return -1;
        }
        FUN_001e8958(value, 0xffffffff);
        state = status;
      }
      FUN_001e8958(value, state);
      FUN_001e8958(value, 0x2a);
      state = 0x2f;
    }
    else
    {
      FUN_5ca4_001e8958(value, state);
      state = 0x2f;
    }
  }
  else
    if (state == 0x23)
  {
    GT_STORE_P(frame.slot_3c[0] , gen_arru8_00570fdc);
    state = 0x23;
    do
    {
      mode = (*((s32 *) (GT_LOAD_P(u8, frame.slot_3c[0]) + (-0xc)))) + 1;
      if (((*((u32 *) (GT_LOAD_P(u8, frame.slot_3c[0]) + (-8)))) < mode) || (0 < (*((s32 *) (GT_LOAD_P(u8, frame.slot_3c[0]) + (-4))))))
      {
        FUN_003824ec(frame.slot_3c, mode);
        status = *((s32 *) (GT_LOAD_P(u8, frame.slot_3c[0]) + (-0xc)));
      }
      else
      {
        status = *((s32 *) (GT_LOAD_P(u8, frame.slot_3c[0]) + (-0xc)));
      }
      GT_LOAD_P(u8, frame.slot_3c[0])[status] = (s8) state;
      *((u32 *) (GT_LOAD_P(u8, frame.slot_3c[0]) + (-0xc))) = mode;
      *((u32 *) (GT_LOAD_P(u8, frame.slot_3c[0]) + (-4))) = 0;
      GT_LOAD_P(u8, frame.slot_3c[0])[mode] = 0;
      state = FUN_001e89c8(value);
    }
    while ((state != (-1)) && (state != 10));
    FUN_001821bc(value, frame.slot_3c);
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_3c[0]) + (-0xc));
    if ((aux_ptr != gen_arru32_00570fd0) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_3c[0]) + (-4), 0xffffffff), status < 1)))
    {
      FUN_0038142c(aux_ptr, frame.slot_40);
    }
  }
  return state;
}
