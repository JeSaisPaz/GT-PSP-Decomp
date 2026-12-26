/* GT PSP EBOOT 0x003b2bfc - leaf helper */
#include "p3_alclean_05.h"
void p3al_p3_alclean_05_003b2bfc(u8 *value)
{
  s32 state;
  LocalView_p3_alclean_05_003b2bfc_ptr *object_ptr;
  u32 word;
  LocalView_p3_alclean_05_003b2bfc_ptr2 *item_ptr;
  if ((gen_u8_00571f50 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571f50), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571f74 , (void *) 0x1001);
    GT_STORE_P(gen_ptr_00571f68 , (void *) gen_arru8_00571f68);
    gen_data_00571f6c = 0;
    gen_data_00571f60 = 0;
    gen_data_00571f64 = 0;
    GT_STORE_P(gen_ptr_00571f70 , (void *) gen_arru8_00571f68);
    gen_data_00571f78 = 0;
    gen_data_00571f7c = 0;
    gen_data_00571f80 = 0;
    gen_data_00571f5c = 0;
    FUN_00360494(gen_arru8_00571f50);
    FUN_73c9_00373b1c(gen_code_000b4234);
  }
  if (value != 0)
  {
    item_ptr = (void *) (value + (-8));
    while (1)
    {
      object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
      if (((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) item_ptr)) && (((void *) item_ptr) < ((void *) object_ptr))) || ((((void *) object_ptr) <= GT_LOAD_P(void, gen_ptr_00571f70)) && ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) item_ptr)) || (((void *) item_ptr) < ((void *) object_ptr)))))
        break;
      GT_STORE_P(gen_ptr_00571f70 , object_ptr);
    }

    gen_data_00571f7c = gen_data_00571f7c - (*((s32 *) (value + (-4))));
    object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
    if ((((void *) item_ptr) + (((*((s32 *) (value + (-4)))) * 2) * 4)) == object_ptr)
    {
      word = object_ptr->u32_0;
      *((s32 *) (value + (-4))) = (*((s32 *) (value + (-4)))) + object_ptr->u32_4;
      item_ptr->u32_0 = word;
    }
    else
    {
      GT_STORE_P(item_ptr->ptr_0 , (void *) ((void *) object_ptr));
    }
    if (item_ptr == ((void *) (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 8))))
    {
      word = item_ptr->u32_0;
      ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + (*((s32 *) (value + (-4))));
      *((u32 *) GT_LOAD_P(void, gen_ptr_00571f70)) = word;
    }
    else
    {
      GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), item_ptr);
    }
  }
  return;
}
