/* GT PSP EBOOT 0x002d44b4 - leaf helper */
#include "p2r9s_b11_00.h"
void *fn_sgxsys_002d44b4(s32 value, s32 value2)
{
  void *aux_ptr;
  aux_ptr = (void *) ((__INTPTR_TYPE__) ((u32 (*)(s32, s32)) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_004dbb34)))(value, value2));
  if (aux_ptr == 0)
  {
    if ((gen_data_004dbb3c & 1) == 0)
    {
      aux_ptr = 0;
    }
    else
    {
      fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048c85c, 0xa8, gen_str_0048c880, value);
      aux_ptr = 0;
    }
  }
  else
    if ((((u32) ((__UINTPTR_TYPE__) aux_ptr)) & 0xf) == 0)
  {
    if (value2 != 0)
    {
      FUN_00332018(aux_ptr, 0, value);
    }
    gen_data_0053c5e0 = gen_data_0053c5e0 + value;
  }
  else
  {
    if ((gen_data_004dbb3c & 1) != 0)
    {
      fn_str_s_s_d_s_a060_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048c85c, 0xae, gen_str_0048c868, aux_ptr);
    }
    FUN_002d45c8(aux_ptr);
    aux_ptr = 0;
  }
  return aux_ptr;
}
