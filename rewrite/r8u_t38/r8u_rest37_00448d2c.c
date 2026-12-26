/* GT PSP EBOOT 0x00448d2c - leaf helper */
#include "r8u_t38.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r8u_rest37_00448d2c(GenObj_rest37_arg0_929943 *value, GenObj_rest37_arg1_0e4e81 *object2)
{
  u32 result;
  GenObj_rest37_00448d2c_tmp2 *entry;
  void *handle;
  GenObj_rest37_00448d2c_tmp4 *entry2;
  GenObj_rest37_00448d2c_tmp5 *entry3;
  GenObj_rest37_00448d2c_tmp6 *entry4;
  entry4 = GT_LOAD_P(GenObj_rest37_00448d2c_tmp6, value->f_8);
  if (entry4 == 0)
  {
    return;
  }
  entry3 = GT_LOAD_P(GenObj_rest37_00448d2c_tmp5, entry4->f_8);
  if (entry3 == 0)
  {
    entry4 = GT_LOAD_P(GenObj_rest37_00448d2c_tmp6, object2->f_0);
  }
  else
  {
    entry2 = GT_LOAD_P(GenObj_rest37_00448d2c_tmp4, entry3->f_8);
    if (entry2 == 0)
    {
      entry3 = (void *) GT_LOAD_P(GenObj_rest37_00448d2c_tmp6, object2->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_rest37_00448d2c_tmp2, entry2->f_8);
      if (entry == 0)
      {
        entry2 = (void *) GT_LOAD_P(GenObj_rest37_00448d2c_tmp6, object2->f_0);
      }
      else
      {
        if (GT_LOAD_P(void, entry->f_8) == 0)
        {
          entry = (void *) GT_LOAD_P(GenObj_rest37_00448d2c_tmp6, object2->f_0);
        }
        else
        {
          r8u_rest37_00448d2c((void *) GT_LOAD_P(void, entry->f_8), object2);
          if ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_00448d2c_tmp6, object2->f_0)) + (-0xc))))) == 0)
          {
            handle = GT_LOAD_P(void, entry->f_4);
          }
          else
          {
            gen_callee_7b9d34_003912a8(object2, gen_arru8_004b1288, 2);
            handle = GT_LOAD_P(void, entry->f_4);
          }
          result = gen_callee_0fe562_00331f60(handle);
          gen_callee_7b9d34_003912a8(object2, handle, result);
          entry = (void *) GT_LOAD_P(GenObj_rest37_00448d2c_tmp6, object2->f_0);
        }
        if ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry) + (-12))))) == 0)
        {
          handle = GT_LOAD_P(void, entry2->f_4);
        }
        else
        {
          gen_callee_7b9d34_003912a8(object2, gen_arru8_004b1288, 2);
          handle = GT_LOAD_P(void, entry2->f_4);
        }
        result = gen_callee_0fe562_00331f60(handle);
        gen_callee_7b9d34_003912a8(object2, handle, result);
        entry2 = (void *) GT_LOAD_P(GenObj_rest37_00448d2c_tmp6, object2->f_0);
      }
      if ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry2) + (-12))))) == 0)
      {
        handle = GT_LOAD_P(void, entry3->f_4);
      }
      else
      {
        gen_callee_7b9d34_003912a8(object2, gen_arru8_004b1288, 2);
        handle = GT_LOAD_P(void, entry3->f_4);
      }
      result = gen_callee_0fe562_00331f60(handle);
      gen_callee_7b9d34_003912a8(object2, handle, result);
      entry3 = (void *) GT_LOAD_P(GenObj_rest37_00448d2c_tmp6, object2->f_0);
    }
    if ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry3) + (-12))))) == 0)
    {
      handle = GT_LOAD_P(void, entry4->f_4);
    }
    else
    {
      gen_callee_7b9d34_003912a8(object2, gen_arru8_004b1288, 2);
      handle = GT_LOAD_P(void, entry4->f_4);
    }
    result = gen_callee_0fe562_00331f60(handle);
    gen_callee_7b9d34_003912a8(object2, handle, result);
    entry4 = GT_LOAD_P(GenObj_rest37_00448d2c_tmp6, object2->f_0);
  }
  if ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry4) + (-12))))) == 0)
  {
    handle = GT_LOAD_P(void, value->f_4);
  }
  else
  {
    gen_callee_7b9d34_003912a8(object2, gen_arru8_004b1288, 2);
    handle = GT_LOAD_P(void, value->f_4);
  }
  result = gen_callee_0fe562_00331f60(handle);
  gen_callee_7b9d34_003912a8(object2, handle, result);
  return;
}
