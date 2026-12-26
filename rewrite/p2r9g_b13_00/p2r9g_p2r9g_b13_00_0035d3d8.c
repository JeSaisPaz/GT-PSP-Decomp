/* GT PSP EBOOT 0x0035d3d8 - leaf helper */
#include "p2r9g_b13_00.h"
u8 *p2r9g_p2r9g_b13_00_0035d3d8(u32 value)
{
  switch (value & 0x3d)
  {
    case 8:
      return (void *) gen_arru8ptr_004b1ab4;

    default:
      return 0;

    case 0xc:
      return (void *) gen_tbl_004b1ac8;

    case 0x10:

    case 0x30:
      return (void *) gen_arru8ptr_004b1aac;

    case 0x11:
      return (void *) gen_arru8ptr_004b1ab0;

    case 0x14:

    case 0x34:
      return (void *) gen_tbl_004b1ac0;

    case 0x15:
      return (void *) gen_tbl_004b1ac4;

    case 0x18:
      return (void *) gen_arru8ptr_004b1ab8;

    case 0x1c:
      return (void *) gen_arru8ptr_004b1acc;

    case 0x38:
      return (void *) gen_arru8ptr_004b1abc;

    case 0x3c:
      return (void *) gen_arru8ptr_004b1aa8;

  }

}
/* gt-local-literal: compiler-generated switch jump table */
