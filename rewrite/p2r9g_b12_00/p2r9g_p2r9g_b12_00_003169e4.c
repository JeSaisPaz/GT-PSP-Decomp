/* GT PSP EBOOT 0x003169e4 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_003169e4(void)
{
  s8 state;
  LocalView_p2r9g_b12_00_003169e4_tmp *object_ptr;
  LocalView_p2r9g_b12_00_003169e4_ptr *item_ptr;
  FnPtr_003169e4_gen_ptr_00564a28 word;
  gen_u8_005649e0 = 1;
  FUN_003304e0(gen_arru8_005649e4);
  state = gen_u8_00564a2f;
  gen_u8_00564a2f = 1;
  FUN_0033057c(gen_arru8_005649e4);
  if (state == '\0')
  {
    if (GT_LOAD_P(void, gen_ptr_005733dc) != 0)
    {
      object_ptr = (LocalView_p2r9g_b12_00_003169e4_tmp *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_005733dc))[1]);
      item_ptr = GT_LOAD_P(void, gen_ptr_005733dc);
      while (1)
      {
        if (GT_LOAD_FN(Vcall_003169e4_1, object_ptr->ptr_8) != 0)
        {
          GT_LOAD_FN(Vcall_003169e4_1, object_ptr->ptr_8)(object_ptr->u32_c);
        }
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003169e4_ptr, item_ptr->ptr_0);
        if (item_ptr == 0)
          break;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003169e4_tmp, item_ptr->ptr_4);
      }

    }
    word = GT_LOAD_FN(FnPtr_003169e4_gen_ptr_00564a28, gen_ptr_00564a28);
    if (((u32) ((__UINTPTR_TYPE__) word)) != 0)
    {
      ((u32 (*)(void)) gt_ptr_from_u32((u32) ((__UINTPTR_TYPE__) word)))();
      return;
    }
  }
  return;
}
