/* GT PSP EBOOT 0x00314534 - leaf helper */
#include "p3_alclean_05.h"
Arg0Object_5422a1 *p3al_p3_alclean_05_00314534(Arg0Object_5422a1 *object, u32 value2, void *value3, u32 value4, u32 value5)
{
  Frame_00314534 frame;
  s32 *aux_ptr;
  s32 state;
  s32 status;
  u32 result;
  u32 word;
  u32 value;
  LocalView_p3_alclean_05_00314534_ptr2 *object_ptr;
  u32 *temp_ptr;
  LocalView_p3_alclean_05_00314534_ptr4 *item_ptr;
  u32 offset;
  LocalView_p3_alclean_05_00314534_ptr5 *node_ptr;
  frame.slot_40 = value5 & 0xff;
  FUN_00308e58(object);
  state = sceIoDopen_00476850(value2);
  if (state < 0)
  {
    result = FUN_0031430c(state);
    object->u32_0 = result;
  }
  else
  {
    if (value3 == 0)
    {
      value4 = 0xffffffff;
    }
    object->u32_10 = value4;
    object->u32_14 = 0;
    if (value4 != 0)
    {
      offset = 0;
      do
      {
        frame.slot_88 = 0;
        status = sceIoDread_00476858(state, frame.slot_1e0);
        if (status < 0)
        {
          result = FUN_0031430c(status);
          object->u32_0 = result;
          break;
        }
        if (status == 0)
        {
          object->u32_10 = offset;
          object->u32_14 = 0;
          break;
        }
        status = FUN_aae9_00331fd8(frame.slot_188, gen_arru8_004b0c0c);
        if (status == 0)
        {
          offset = offset - 1;
        }
        else
        {
          status = FUN_aae9_00331fd8(frame.slot_188, gen_arru8_004b0c10);
          if (status == 0)
          {
            offset = offset - 1;
          }
          else
            if (value3 != 0)
          {
            node_ptr = value3 + ((s32) (offset * 0x40));
            node_ptr->s32_0 = 0;
            if ((frame.slot_1e0[0] & 0xf000) == 0x1000)
            {
              node_ptr->s32_0 = 3;
            }
            else
              if ((frame.slot_1e0[0] & 0xf000) == 0x2000)
            {
              node_ptr->s32_0 = 1;
            }
            node_ptr->s32_8 = frame.slot_1d8;
            node_ptr->s32_4 = frame.slot_1d8;
            FUN_00378830(((void *) node_ptr) + 0xc, frame.slot_188, 0x33);
            if ((frame.slot_40 != 0) && (node_ptr->s32_0 != 3))
            {
              GT_STORE_P(frame.slot_2f0 , frame.slot_2e4);
              frame.slot_2ec = 0x100;
              frame.slot_2e8 = 0;
              frame.slot_2e4[0] = 0;
              FUN_00318bfc(&frame.slot_2f0, value2);
              FUN_00318d8c(&frame.slot_2f0, gen_arru8_004b0c14);
              FUN_00318d8c(&frame.slot_2f0, ((void *) node_ptr) + 0xc);
              FUN_0031437c(frame.slot_80, GT_LOAD_P(u8, frame.slot_2f0));
              temp_ptr = (void *) frame.slot_80;
              aux_ptr = (void *) frame.slot_330;
              do
              {
                item_ptr = (void *) aux_ptr;
                object_ptr = (void *) temp_ptr;
                result = object_ptr->u32_4;
                word = object_ptr->u32_8;
                value = object_ptr->u32_c;
                item_ptr->u32_0 = object_ptr->u32_0;
                temp_ptr = ((void *) object_ptr) + 0x10;
                item_ptr->u32_4 = result;
                item_ptr->u32_8 = word;
                item_ptr->u32_c = value;
                aux_ptr = (void *) (&item_ptr->u32_10);
              }
              while (temp_ptr != ((u32 *) (((u8 *) frame.slot_80) + 48)));
              result = *temp_ptr;
              word = object_ptr->u32_14;
              item_ptr->u32_18 = object_ptr->u32_18;
              item_ptr->u32_10 = result;
              item_ptr->u32_14 = word;
              if (((u32 *) frame.slot_330)[0] == 0)
              {
                node_ptr->s32_0 = 1;
                GT_STORE_P(node_ptr->ptr_8 , (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) frame.slot_330)[4]));
                if ((((u32) ((u32 *) frame.slot_330)[2]) & 1U) != 0)
                {
                  node_ptr->s32_0 = 2;
                  GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) frame.slot_330)[6]));
                }
              }
              else
              {
                node_ptr->s32_8 = 0;
                node_ptr->s32_0 = 0;
                node_ptr->s32_4 = 0;
              }
            }
          }
        }
        offset = offset + 1;
      }
      while (offset < value4);
    }
    sceIoDclose_00476860(state);
  }
  return object;
}
