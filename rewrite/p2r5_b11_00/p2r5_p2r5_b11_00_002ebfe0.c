/* GT PSP EBOOT 0x002ebfe0 - leaf helper */
#include "p2r5_b11_00.h"
#include "../include/gt_div.h"
s32 p2r5_p2r5_b11_00_002ebfe0(void *value, s32 value2, s32 value3)
{
  u8 *gen_ptr_0053e01c_bytes = (u8 *) GT_LOAD_P(void, gen_ptr_0053e01c);
  s16 *aux_ptr;
  s16 word;
  LocalView_p2r5_b11_00_002ebfe0_tmp *object_ptr;
  s8 state;
  LocalView_p2r5_b11_00_002ebfe0_ptr2 *item_ptr;
  u32 offset;
  LocalView_p2r5_b11_00_002ebfe0_ptr2 *node_ptr;
  s32 delta;
  s32 distance;
  s32 stride;
  s32 status;
  u32 data_word;
  s32 amount;
  u32 result;
  u32 adjustment;
  s32 increment;
  object_ptr = (LocalView_p2r5_b11_00_002ebfe0_tmp *) GT_LOAD_P(void, gen_ptr_0053e01c);
  if ((*((s32 *) (gen_ptr_0053e01c_bytes + 8))) < 0)
  {
    object_ptr = 0;
  }
  if (object_ptr != 0)
  {
    sceKernelWaitSema_00476a20(gen_data_0053e008, 1, 0);
    object_ptr = 0;
    if ((-1) < (*((s32 *) (gen_ptr_0053e01c_bytes + 8))))
    {
      object_ptr = (LocalView_p2r5_b11_00_002ebfe0_tmp *) GT_LOAD_P(void, gen_ptr_0053e01c);
    }
    result = 0;
    while (object_ptr != 0)
    {
      state = object_ptr->s8_10;
      amount = 4;
      if (state != '\x02')
      {
        amount = 2;
      }
      result = result | (1 << (object_ptr->u32_8 & 0x1f));
      if (object_ptr->s8_11 == '\0')
      {
        if (amount == 0)
        {
          GenTrap();
        }
        increment = value2;
        if (value2 <= gt_sdiv(object_ptr->s32_24, amount))
          goto label_1;
      }
      else
      {
        if (amount == 0)
        {
          GenTrap();
        }
        increment = gt_sdiv((object_ptr->s32_24 + amount) + (-1), amount);
        if (increment < value2)
        {
        }
        else
        {
          increment = value2;
        }
        label_1:
        data_word = (u32) object_ptr->s16_14;

        status = (s32) object_ptr->s16_16;
        stride = 0;
        if (0 < increment)
        {
          distance = object_ptr->s32_20;
          do
          {
            delta = object_ptr->s32_2c;
            if (amount == 0)
            {
              GenTrap();
            }
            adjustment = gt_sdiv(distance - delta, amount);
            node_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b11_00_002ebfe0_ptr2, object_ptr->ptr_1c)) + delta);
            item_ptr = value + (stride * 4);
            if ((increment - stride) < ((s32) adjustment))
            {
              adjustment = increment - stride;
            }
            if (state != '\x01')
            {
              if (state != '\x02')
                goto label_2;
              if (value3 == 0)
              {
                if (((data_word ^ 0x1000) == 0) && (status == 0x1000))
                {
                  offset = adjustment;
                  if (0 < ((s32) adjustment))
                  {
                    do
                    {
                      offset = offset - 1;
                      distance = ((s32) item_ptr->s16_0) + ((s32) node_ptr->s16_0);
                      delta = ((s32) item_ptr->s16_2) + ((s32) node_ptr->s16_2);
                      if (distance < (-0x8000))
                      {
                        distance = -0x8000;
                      }
                      if (delta < (-0x8000))
                      {
                        delta = -0x8000;
                      }
                      if (0x7fff < distance)
                      {
                        distance = 0x7fff;
                      }
                      if (0x7fff < delta)
                      {
                        delta = 0x7fff;
                      }
                      item_ptr->s16_0 = (s16) distance;
                      node_ptr = ((void *) node_ptr) + 4;
                      item_ptr->s16_2 = (s16) delta;
                      item_ptr = ((void *) item_ptr) + 4;
                    }
                    while (0 < ((s32) offset));
                    distance = object_ptr->s32_20;
                    goto label_3;
                  }
                }
                else
                {
                  offset = adjustment;
                  if (0 < ((s32) adjustment))
                  {
                    do
                    {
                      word = node_ptr->s16_0;
                      aux_ptr = &node_ptr->s16_2;
                      offset = offset - 1;
                      node_ptr = ((void *) node_ptr) + 4;
                      distance = ((s32) item_ptr->s16_0) + (((s32) (((s32) word) * data_word)) >> 0xc);
                      if (distance < (-0x8000))
                      {
                        distance = -0x8000;
                      }
                      if (0x7fff < distance)
                      {
                        distance = 0x7fff;
                      }
                      delta = ((s32) item_ptr->s16_2) + (((*aux_ptr) * status) >> 0xc);
                      if (delta < (-0x8000))
                      {
                        delta = -0x8000;
                      }
                      if (0x7fff < delta)
                      {
                        delta = 0x7fff;
                      }
                      item_ptr->s16_0 = (s16) distance;
                      item_ptr->s16_2 = (s16) delta;
                      item_ptr = ((void *) item_ptr) + 4;
                    }
                    while (0 < ((s32) offset));
                    distance = object_ptr->s32_20;
                    goto label_3;
                  }
                }
              }
              else
                if (((data_word ^ 0x1000) == 0) && (status == 0x1000))
              {
                offset = adjustment;
                if (0 < ((s32) adjustment))
                {
                  do
                  {
                    offset = offset - 1;
                    item_ptr->s16_0 = node_ptr->s16_0;
                    aux_ptr = &node_ptr->s16_2;
                    node_ptr = (LocalView_p2r5_b11_00_002ebfe0_ptr2 *) (((u8 *) node_ptr) + 4);
                    item_ptr->s16_2 = *aux_ptr;
                    item_ptr = (LocalView_p2r5_b11_00_002ebfe0_ptr2 *) (((u8 *) item_ptr) + 4);
                  }
                  while (0 < ((s32) offset));
                  distance = object_ptr->s32_20;
                  goto label_3;
                }
              }
              else
              {
                offset = adjustment;
                if (0 < ((s32) adjustment))
                {
                  do
                  {
                    offset = offset - 1;
                    item_ptr->s16_0 = (s16) (((s32) (((s32) node_ptr->s16_0) * data_word)) >> 0xc);
                    aux_ptr = (void *) (((u8 *) node_ptr) + 2);
                    node_ptr = (LocalView_p2r5_b11_00_002ebfe0_ptr2 *) (((u8 *) node_ptr) + 4);
                    item_ptr->s16_2 = (s16) (((*aux_ptr) * status) >> 0xc);
                    item_ptr = (LocalView_p2r5_b11_00_002ebfe0_ptr2 *) (((u8 *) item_ptr) + 4);
                  }
                  while (0 < ((s32) offset));
                  distance = object_ptr->s32_20;
                  goto label_3;
                }
              }
              goto label_2;
            }
            if (value3 == 0)
            {
              if (((data_word ^ 0x1000) == 0) && (status == 0x1000))
              {
                offset = adjustment;
                if (0 < ((s32) adjustment))
                {
                  do
                  {
                    offset = offset - 1;
                    distance = ((s32) item_ptr->s16_0) + ((s32) node_ptr->s16_0);
                    delta = ((s32) item_ptr->s16_2) + ((s32) node_ptr->s16_0);
                    if (distance < (-0x8000))
                    {
                      distance = -0x8000;
                    }
                    if (delta < (-0x8000))
                    {
                      delta = -0x8000;
                    }
                    if (0x7fff < distance)
                    {
                      distance = 0x7fff;
                    }
                    if (0x7fff < delta)
                    {
                      delta = 0x7fff;
                    }
                    item_ptr->s16_0 = (s16) distance;
                    node_ptr = (LocalView_p2r5_b11_00_002ebfe0_ptr2 *) (((u8 *) node_ptr) + 2);
                    item_ptr->s16_2 = (s16) delta;
                    item_ptr = (LocalView_p2r5_b11_00_002ebfe0_ptr2 *) (((u8 *) item_ptr) + 4);
                  }
                  while (0 < ((s32) offset));
                  distance = object_ptr->s32_20;
                  goto label_3;
                }
              }
              else
              {
                offset = adjustment;
                if (0 < ((s32) adjustment))
                {
                  do
                  {
                    word = node_ptr->s16_0;
                    offset = offset - 1;
                    node_ptr = (LocalView_p2r5_b11_00_002ebfe0_ptr2 *) (((u8 *) node_ptr) + 2);
                    distance = ((s32) item_ptr->s16_2) + ((word * status) >> 0xc);
                    if (distance < (-0x8000))
                    {
                      distance = -0x8000;
                    }
                    if (0x7fff < distance)
                    {
                      distance = 0x7fff;
                    }
                    delta = ((s32) item_ptr->s16_0) + (((s32) (((s32) word) * data_word)) >> 0xc);
                    if (delta < (-0x8000))
                    {
                      delta = -0x8000;
                    }
                    if (0x7fff < delta)
                    {
                      delta = 0x7fff;
                    }
                    item_ptr->s16_0 = (s16) delta;
                    item_ptr->s16_2 = (s16) distance;
                    item_ptr = (LocalView_p2r5_b11_00_002ebfe0_ptr2 *) (((u8 *) item_ptr) + 4);
                  }
                  while (0 < ((s32) offset));
                  distance = object_ptr->s32_20;
                  goto label_3;
                }
              }
            }
            else
              if (((data_word ^ 0x1000) == 0) && (status == 0x1000))
            {
              offset = adjustment;
              if (0 < ((s32) adjustment))
              {
                do
                {
                  word = node_ptr->s16_0;
                  offset = offset - 1;
                  node_ptr = ((void *) node_ptr) + 2;
                  item_ptr->s16_2 = word;
                  item_ptr->s16_0 = word;
                  item_ptr = ((void *) item_ptr) + 4;
                }
                while (0 < ((s32) offset));
                distance = object_ptr->s32_20;
                goto label_3;
              }
            }
            else
            {
              offset = adjustment;
              if (0 < ((s32) adjustment))
              {
                do
                {
                  word = node_ptr->s16_0;
                  offset = offset - 1;
                  node_ptr = ((void *) node_ptr) + 2;
                  item_ptr->s16_2 = (s16) ((word * status) >> 0xc);
                  item_ptr->s16_0 = (s16) (((s32) (((s32) word) * data_word)) >> 0xc);
                  item_ptr = ((void *) item_ptr) + 4;
                }
                while (0 < ((s32) offset));
                distance = object_ptr->s32_20;
                label_3:
                delta = object_ptr->s32_2c;

              }
            }
            label_2:
            if (distance == 0)
            {
              GenTrap();
            }

            offset = object_ptr->s32_30 + adjustment;
            stride = stride + adjustment;
            object_ptr->u32_24 = object_ptr->s32_24 - (adjustment * amount);
            object_ptr->u32_30 = offset;
            object_ptr->u32_34 = (object_ptr->s32_34 + (((s32) adjustment) >> 0x1f)) + ((u32) (offset < adjustment));
            object_ptr->s32_2c = GenSrem((s32) (delta + (adjustment * amount)), distance);
            if (increment <= stride)
              break;
            state = object_ptr->s8_10;
          }
          while (1);
        }
        if ((value3 == 0) || (value2 <= stride))
        {
          value3 = 0;
        }
        else
        {
          FUN_00332018((stride * 4) + value, 0, (value2 - stride) * 4);
          value3 = 0;
        }
      }
      object_ptr = GT_LOAD_P(LocalView_p2r5_b11_00_002ebfe0_tmp, object_ptr->ptr_4);
      if (object_ptr->s32_8 < 0)
      {
        object_ptr = 0;
      }
    }

    sceKernelSignalSema_00476a08(gen_data_0053e008, 1);
    sceKernelSetEventFlag_004769a0(gen_data_0053e00c, result);
  }
  return value3;
}
