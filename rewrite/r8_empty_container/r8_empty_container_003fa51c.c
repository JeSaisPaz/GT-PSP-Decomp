/* GT PSP EBOOT 0x003fa51c - r8_empty_container_003fa51c */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003fa51c(void)
{
    if (r8_ec_flag_00572ce0 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572ce0) != 0) {
        GT_STORE_P(r8_ec_obj_00572cec.next , (u8 *)&r8_ec_obj_00572cec + 4u);
        r8_ec_obj_00572cec.extra = 0u;
        r8_ec_obj_00572cec.header = 0u;
        r8_ec_obj_00572cec.count = 0u;
        GT_STORE_P(r8_ec_obj_00572cec.link , (u8 *)&r8_ec_obj_00572cec + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572ce0);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001b32e4);
    }
    return &r8_ec_obj_00572cec;
}
