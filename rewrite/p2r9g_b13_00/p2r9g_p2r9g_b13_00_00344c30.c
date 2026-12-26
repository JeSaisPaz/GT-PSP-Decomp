/* GT PSP EBOOT 0x00344c30 - leaf helper */
#include "p2r9g_b13_00.h"
u8 *p2r9g_p2r9g_b13_00_00344c30(VtableObject_p2r9g_b13_00_004b1670 *value)
{
  switch (value->u32_4)
  {
    case 0:
      return (void *) gen_arru8ptr_004b1678;

    case 1:
      return (void *) gen_arru8ptr_004b167c;

    case 2:
      return (void *) gen_tbl_004b1680;

    case 3:
      return (void *) gen_arru8ptr_004b1684;

    case 4:
      return (void *) gen_arru8ptr_004b168c;

    case 5:
      return (void *) gen_arru8ptr_004b1688;

    case 6:
      return (void *) gen_tbl_004b1670;

    default:
      return (void *) gen_tbl_004b1674;

  }

}
/* gt-local-literal: compiler-generated switch jump table */
