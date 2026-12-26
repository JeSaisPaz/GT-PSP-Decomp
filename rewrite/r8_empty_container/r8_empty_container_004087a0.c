/* GT PSP EBOOT 0x004087a0 - r8_empty_container_004087a0 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_004087a0(void)
{
    if (r8_ec_flag_00572f38 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572f38) != 0) {
        GT_STORE_P(r8_ec_obj_00572f50.next , (u8 *)&r8_ec_obj_00572f50 + 4u);
        r8_ec_obj_00572f50.extra = 0u;
        r8_ec_obj_00572f50.header = 0u;
        r8_ec_obj_00572f50.count = 0u;
        GT_STORE_P(r8_ec_obj_00572f50.link , (u8 *)&r8_ec_obj_00572f50 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572f38);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001f49c4);
    }
    return &r8_ec_obj_00572f50;
}
