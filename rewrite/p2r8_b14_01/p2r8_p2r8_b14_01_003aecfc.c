/* GT PSP EBOOT 0x003aecfc - leaf helper */
#include "p2r8_b14_01.h"
void p2r8_p2r8_b14_01_003aecfc(u32 value, Arg1Object_6d8b21 *value2)
{
  Frame_003aecfc frame;
  LocalView_p2r8_b14_01_003aecfc_tmp *object_ptr;
  LocalView_p2r8_b14_01_003aecfc_ptr *item_ptr;
  LocalView_p2r8_b14_01_003aecfc_tmp2 *node_ptr;
  void *aux_ptr;
  LocalView_p2r8_b14_01_003aecfc_ptr2 *record_ptr;
  LocalView_p2r8_b14_01_003aecfc_ptr3 *owner_ptr;
  void *temp_ptr;
  s32 state;
  label_1:
  if (value2 == 0)
  {
    return;
  }

  p2r8_p2r8_b14_01_003aecfc(value, GT_LOAD_P(void, value2->voidptr_c));
  record_ptr = GT_LOAD_P(LocalView_p2r8_b14_01_003aecfc_ptr2, value2->ptr_10);
  temp_ptr = GT_LOAD_P(void, value2->voidptr_8);
  if ((record_ptr == 0) || (--record_ptr->refs_10 != 0))
    goto label_2;
  owner_ptr = GT_LOAD_P(void, record_ptr->voidptr_c);
  object_ptr = FUN_003adf48();
  frame.slot_40[0] = 4;
  node_ptr = GT_LOAD_P(LocalView_p2r8_b14_01_003aecfc_tmp2, object_ptr->ptr_34);
  if (node_ptr == 0)
  {
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
    label_3:
    item_ptr = FUN_003add0c(aux_ptr, object_ptr->u32_28, frame.slot_40, gen_code_003adb40);

    node_ptr = GT_LOAD_P(LocalView_p2r8_b14_01_003aecfc_tmp2, item_ptr->ptr_0);
    GT_STORE_P(object_ptr->ptr_34 , node_ptr);
  }
  else
    if (node_ptr->s32_10 != 4)
  {
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
    goto label_3;
  }
  if (owner_ptr != 0)
  {
    node_ptr->s32_1c = node_ptr->s32_1c + (-1);
    owner_ptr->u32_0 = node_ptr->u32_c;
    GT_STORE_P(node_ptr->ptr_c , (void *) ((void *) owner_ptr));
  }
  record_ptr->u32_c = 0;
  FUN_003adff0(record_ptr);
  object_ptr = FUN_003adf48();
  frame.slot_40[0] = 0x14;
  node_ptr = GT_LOAD_P(LocalView_p2r8_b14_01_003aecfc_tmp2, object_ptr->ptr_34);
  if (node_ptr == 0)
  {
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
    label_4:
    item_ptr = FUN_003add0c(aux_ptr, object_ptr->u32_28, frame.slot_40, gen_code_003adb40);

    node_ptr = GT_LOAD_P(LocalView_p2r8_b14_01_003aecfc_tmp2, item_ptr->ptr_0);
    GT_STORE_P(object_ptr->ptr_34 , node_ptr);
  }
  else
    if (node_ptr->s32_10 != 0x14)
  {
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
    goto label_4;
  }
  if (record_ptr != 0)
  {
    node_ptr->s32_1c = node_ptr->s32_1c + (-1);
    record_ptr->u32_0 = node_ptr->u32_c;
    GT_STORE_P(node_ptr->ptr_c , (void *) ((void *) record_ptr));
  }
  label_2:
  if ((gen_u8_00571f50 == '\0') && ((state = FUN_8ad3_0036041c(gen_arrs8_00571f50), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571f74 , (void *) 0x1001);
    gen_data_00571f5c = 0;
    gen_data_00571f60 = 0;
    gen_data_00571f64 = 0;
    GT_STORE_P(gen_ptr_00571f70 , (void *) gen_arru8_00571f68);
    gen_data_00571f78 = 0;
    GT_STORE_P(gen_ptr_00571f7c , 0);
    gen_data_00571f80 = 0;
    GT_STORE_P(gen_ptr_00571f68 , (void *) gen_arru8_00571f68);
    gen_data_00571f6c = 0;
    FUN_00360494(gen_arru8_00571f50);
    FUN_73c9_00373b1c(gen_code_000b4234);
  }

  record_ptr = ((void *) value2) + (-8);
  do
  {
    owner_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
    if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) record_ptr)) && (((void *) record_ptr) < ((void *) owner_ptr)))
    {
      object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) value2) + (-4))));
      goto label_5;
    }
    if (((void *) owner_ptr) <= GT_LOAD_P(void, gen_ptr_00571f70))
    {
      if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) record_ptr))
      {
        object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) value2) + (-4))));
        goto label_5;
      }
      if (((void *) record_ptr) < ((void *) owner_ptr))
        break;
    }
    GT_STORE_P(gen_ptr_00571f70 , owner_ptr);
  }
  while (1);
  object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) value2) + (-4))));
  label_5:
  GT_STORE_P(gen_ptr_00571f7c , (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_00571f7c)) - ((u8 *) object_ptr)));

  owner_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
  if (((void *) (((u8 *) record_ptr) + (((*((s32 *) (((u8 *) value2) + (-4)))) * 2) * 4))) == owner_ptr)
  {
    aux_ptr = GT_LOAD_P(void, owner_ptr->voidptr_0);
    *((s32 *) (((u8 *) value2) + (-4))) = (*((s32 *) (((u8 *) value2) + (-4)))) + owner_ptr->u32_4;
    GT_STORE_P(record_ptr->ptr_0 , (void *) aux_ptr);
  }
  else
  {
    GT_STORE_P(record_ptr->ptr_0 , (void *) ((void *) owner_ptr));
  }
  if (record_ptr == ((void *) (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 2))))
  {
    aux_ptr = GT_LOAD_P(void, record_ptr->voidptr_0);
    ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + (*((s32 *) (((u8 *) value2) + (-4))));
    GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), aux_ptr);
    value2 = temp_ptr;
  }
  else
  {
    GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), record_ptr);
    value2 = temp_ptr;
  }
  goto label_1;
}
