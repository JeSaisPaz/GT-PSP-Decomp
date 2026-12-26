/* GT PSP EBOOT 0x00328a08 - leaf helper */
#include "p2r9g_b12_00.h"
s32 *p2r9g_p2r9g_b12_00_00328a08(Arg0Object_95cfb6 *value, Arg1Object_57501d *object2, s32 value3)
{
  s32 *aux_ptr;
  LocalView_p2r9g_b12_00_00328a08_tmp *object_ptr;
  s32 *temp_ptr;
  s32 *cursor;
  s32 diff;
  LocalView_p2r9g_b12_00_00328a08_ptr4 *item_ptr;
  aux_ptr = ((void *) object2) + 0x10;
  cursor = (s32 *) ((__INTPTR_TYPE__) (((value3 - 1U) + ((s32) ((__INTPTR_TYPE__) aux_ptr))) & (~(value3 - 1U))));
  diff = ((s32) ((__INTPTR_TYPE__) cursor)) - ((s32) ((__INTPTR_TYPE__) aux_ptr));
  temp_ptr = (void *) object2;
  if (aux_ptr != cursor)
  {
    temp_ptr = (s32 *) (((u8 *) cursor) + (-16));
    if (((u32) diff) < 0x20)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328a08_ptr4, object2->ptr_4);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328a08_tmp, object2->ptr_0);
      cursor[-3] = (s32) ((__INTPTR_TYPE__) item_ptr);
      cursor[-4] = (s32) ((__INTPTR_TYPE__) object_ptr);
      if (object_ptr == 0)
      {
        GT_STORE_P(value->ptr_c , (void *) temp_ptr);
      }
      else
      {
        GT_STORE_P(object_ptr->ptr_4 , (void *) temp_ptr);
      }
      if (((void *) item_ptr) < GT_LOAD_P(void, value->voidptr_8))
      {
        GT_STORE_P(item_ptr->ptr_0 , (void *) temp_ptr);
      }
    }
    else
    {
typedef void *(*GtFn_anon_zero)(void) __attribute__((unused));
typedef void *(*GtFn_anon_three)(void *, void *, s32) __attribute__((unused));
    union { GT_FNPTR32(GtFn_anon_zero) zero; GT_FNPTR32(GtFn_anon_three) three; } alloc_fn;
    GT_STORE_P(alloc_fn.zero , FUN_0032842c);
    temp_ptr = (void *) GT_LOAD_FN(GtFn_anon_three, alloc_fn.three)(value, object2, diff);
    FUN_00328504(value, object2);
    }
  }
  return temp_ptr;
}
