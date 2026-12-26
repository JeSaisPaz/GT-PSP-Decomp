/* GT PSP EBOOT 0x00000028 - leaf helper */
#include "p2r9g_b00_00.h"
void p2r9g_p2r9g_b00_00_00000028(void)
{
  FnPtr_00000028_ptr state;
  if (gen_u8_004dd400 == '\0')
  {
    gen_u8_004dd400 = 0;
    state = (FnPtr_00000028_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00000028_ptr, ((Vtable_00000028_gen_ptr_004d8504 *) GT_LOAD_P(void, gen_ptr_004d8504))->ptr_0));
    while (state != 0)
    {
      GT_STORE_P(gen_ptr_004d8504 , ((u8 *) GT_LOAD_P(void, gen_ptr_004d8504)) + 4);
      (*state)();
      state = (FnPtr_00000028_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00000028_ptr, ((Vtable_00000028_gen_ptr_004d8504 *) GT_LOAD_P(void, gen_ptr_004d8504))->ptr_0));
    }

    thunk_FUN_00372940(gen_arrs32_00478430);
    gen_u8_004dd400 = '\x01';
  }
  return;
}
