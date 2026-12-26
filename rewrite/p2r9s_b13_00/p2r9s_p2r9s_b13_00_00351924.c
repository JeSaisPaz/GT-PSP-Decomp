/* GT PSP EBOOT 0x00351924 - leaf helper */
#include "p2r9s_b13_00.h"
void p2r9s_p2r9s_b13_00_00351924(s32 value, s32 value2, s32 value3)
{
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (((value + 0xb8) * 0x1000000) | (((0x20U - GenClz((u32) ((__UINTPTR_TYPE__) (value3 + (-1))))) & 0xff) << 8)) | ((0x20U - GenClz((u32) ((__UINTPTR_TYPE__) (value2 + (-1))))) & 0xff);
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  return;
}
