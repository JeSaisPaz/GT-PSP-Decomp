/* GT PSP EBOOT 0x003e8da4 - r8_empty_container_003e8da4 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003e8da4(void)
{
    if (r8_ec_flag_00572a50 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572a50) != 0) {
        GT_STORE_P(r8_ec_obj_00572a68.next , (u8 *)&r8_ec_obj_00572a68 + 4u);
        r8_ec_obj_00572a68.extra = 0u;
        r8_ec_obj_00572a68.header = 0u;
        r8_ec_obj_00572a68.count = 0u;
        GT_STORE_P(r8_ec_obj_00572a68.link , (u8 *)&r8_ec_obj_00572a68 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572a50);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001711ac);
    }
    return &r8_ec_obj_00572a68;
}
