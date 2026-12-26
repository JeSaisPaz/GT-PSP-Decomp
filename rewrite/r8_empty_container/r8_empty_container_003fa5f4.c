/* GT PSP EBOOT 0x003fa5f4 - r8_empty_container_003fa5f4 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003fa5f4(void)
{
    if (r8_ec_flag_00572d08 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572d08) != 0) {
        GT_STORE_P(r8_ec_obj_00572d14.next , (u8 *)&r8_ec_obj_00572d14 + 4u);
        r8_ec_obj_00572d14.extra = 0u;
        r8_ec_obj_00572d14.header = 0u;
        r8_ec_obj_00572d14.count = 0u;
        GT_STORE_P(r8_ec_obj_00572d14.link , (u8 *)&r8_ec_obj_00572d14 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572d08);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001b5c6c);
    }
    return &r8_ec_obj_00572d14;
}
