/* GT PSP EBOOT 0x00400f64 - r8_empty_container_00400f64 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_00400f64(void)
{
    if (r8_ec_flag_00572e20 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572e20) != 0) {
        GT_STORE_P(r8_ec_obj_00572e2c.next , (u8 *)&r8_ec_obj_00572e2c + 4u);
        r8_ec_obj_00572e2c.extra = 0u;
        r8_ec_obj_00572e2c.header = 0u;
        r8_ec_obj_00572e2c.count = 0u;
        GT_STORE_P(r8_ec_obj_00572e2c.link , (u8 *)&r8_ec_obj_00572e2c + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572e20);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001d4ea8);
    }
    return &r8_ec_obj_00572e2c;
}
