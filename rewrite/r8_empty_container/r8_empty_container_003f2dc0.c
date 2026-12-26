/* GT PSP EBOOT 0x003f2dc0 - r8_empty_container_003f2dc0 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003f2dc0(void)
{
    if (r8_ec_flag_00572c90 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572c90) != 0) {
        GT_STORE_P(r8_ec_obj_00572c9c.next , (u8 *)&r8_ec_obj_00572c9c + 4u);
        r8_ec_obj_00572c9c.extra = 0u;
        r8_ec_obj_00572c9c.header = 0u;
        r8_ec_obj_00572c9c.count = 0u;
        GT_STORE_P(r8_ec_obj_00572c9c.link , (u8 *)&r8_ec_obj_00572c9c + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572c90);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001a0c08);
    }
    return &r8_ec_obj_00572c9c;
}
