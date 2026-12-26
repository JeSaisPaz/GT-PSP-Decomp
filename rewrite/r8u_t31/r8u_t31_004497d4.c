/* GT PSP EBOOT 0x004497d4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t31_004497d4(GenObj_t31_arg0_ea0964 *object, u32 value2, u32 value3, u32 value4)
{
  u8 result;
  u16 result2;
  GenObj_t31_004497d4_tmp *entry;
  void *handle;
  GenObj_t31_004497d4_ptr *entry2;
  u8 *handle2;
  u16 *handle3;
  u64 *handle4;
  u32 result3;
  u64 result4;
  (void) value2;
  handle = GT_LOAD_P(void, object->f_0);
  entry = gen_callee_00399db0();
  if ((R8U_A(handle) == R8U_A(entry)) && ((entry2 = (void *) GT_LOAD_P(GenObj_t31_004497d4_tmp, object->f_4), entry2 != 0)))
  {
    result3 = gt_fpu_bits(gen_callee_0036dec8(value3, value4));
    entry2->f_0 = result3;
  }
  else
  {
    handle = GT_LOAD_P(void, object->f_0);
    entry = gen_callee_0044918c();
    if ((R8U_A(handle) == R8U_A(entry)) && ((entry2 = (void *) GT_LOAD_P(GenObj_t31_004497d4_tmp, object->f_4), entry2 != 0)))
    {
      entry2->f_0 = value3;
      entry2->f_4 = value4;
      return 1;
    }
    handle = GT_LOAD_P(void, object->f_0);
    entry = gen_callee_003c073c();
    if ((R8U_A(handle) == R8U_A(entry)) && ((handle2 = (void *) GT_LOAD_P(GenObj_t31_004497d4_tmp, object->f_4), handle2 != 0)))
    {
      result = gen_callee_0036ddc8(value3, value4);
      *handle2 = result;
    }
    else
    {
      handle = GT_LOAD_P(void, object->f_0);
      entry = gen_callee_003c08b4();
      if ((R8U_A(handle) == R8U_A(entry)) && ((handle2 = (void *) GT_LOAD_P(GenObj_t31_004497d4_tmp, object->f_4), handle2 != 0)))
      {
        result = gen_callee_0036b110(value3, value4);
        *handle2 = result;
      }
      else
      {
        handle = GT_LOAD_P(void, object->f_0);
        entry = gen_callee_003c05c4();
        if ((R8U_A(handle) == R8U_A(entry)) && ((handle3 = (void *) GT_LOAD_P(GenObj_t31_004497d4_tmp, object->f_4), handle3 != 0)))
        {
          result2 = gen_callee_0036ddc8(value3, value4);
          *handle3 = result2;
        }
        else
        {
          handle = GT_LOAD_P(void, object->f_0);
          entry = gen_callee_003c044c();
          if ((R8U_A(handle) == R8U_A(entry)) && ((handle3 = (void *) GT_LOAD_P(GenObj_t31_004497d4_tmp, object->f_4), handle3 != 0)))
          {
            result2 = gen_callee_0036b110(value3, value4);
            *handle3 = result2;
          }
          else
          {
            handle = GT_LOAD_P(void, object->f_0);
            entry = gen_callee_003c02d4();
            if ((R8U_A(handle) == R8U_A(entry)) && ((entry2 = (void *) GT_LOAD_P(GenObj_t31_004497d4_tmp, object->f_4), entry2 != 0)))
            {
              result3 = gen_callee_0036ddc8(value3, value4);
              entry2->f_0 = result3;
            }
            else
            {
              handle = GT_LOAD_P(void, object->f_0);
              entry = gen_callee_0039a8d4();
              if ((R8U_A(handle) == R8U_A(entry)) && ((entry2 = (void *) GT_LOAD_P(GenObj_t31_004497d4_tmp, object->f_4), entry2 != 0)))
              {
                result3 = gen_callee_0036b110(value3, value4);
                entry2->f_0 = result3;
              }
              else
              {
                handle = GT_LOAD_P(void, object->f_0);
                entry = gen_callee_003c015c();
                if ((R8U_A(handle) == R8U_A(entry)) && ((handle4 = (void *) GT_LOAD_P(GenObj_t31_004497d4_tmp, object->f_4), handle4 != 0)))
                {
                  result4 = gen_callee_0036b300(value3, value4);
                  *handle4 = result4;
                }
                else
                {
                  handle = GT_LOAD_P(void, object->f_0);
                  entry = gen_callee_003bffe4();
                  if ((R8U_A(handle) == R8U_A(entry)) && ((handle4 = (void *) GT_LOAD_P(GenObj_t31_004497d4_tmp, object->f_4), handle4 != 0)))
                  {
                    result4 = gen_callee_0036b1b8(value3, value4);
                    *handle4 = result4;
                  }
                  else
                  {
                    handle = GT_LOAD_P(void, object->f_0);
                    entry = gen_callee_00398ebc();
                    if ((R8U_A(handle) != R8U_A(entry)) || ((entry = GT_LOAD_P(GenObj_t31_004497d4_tmp, object->f_4), entry == 0)))
                    {
                      handle = GT_LOAD_P(void, object->f_0);
                      entry = gen_callee_003c0a2c();
                      if (R8U_A(handle) != R8U_A(entry))
                      {
                        return 0;
                      }
                      entry = GT_LOAD_P(GenObj_t31_004497d4_tmp, object->f_4);
                      if (entry == 0)
                      {
                        return 0;
                      }
                    }
                    handle = gen_callee_0036da08(value3, value4, 0, 0);
                    GT_STORE_P(entry->f_0 , R8U_P(handle != 0));
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return 1;
}
