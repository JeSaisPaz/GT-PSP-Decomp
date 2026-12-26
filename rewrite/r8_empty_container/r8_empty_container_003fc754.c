/* GT PSP EBOOT 0x003fc754 - r8_empty_container_003fc754 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003fc754(void)
{
    if (r8_ec_flag_00572d80 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572d80) != 0) {
        GT_STORE_P(r8_ec_obj_00572d8c.next , (u8 *)&r8_ec_obj_00572d8c + 4u);
        r8_ec_obj_00572d8c.extra = 0u;
        r8_ec_obj_00572d8c.header = 0u;
        r8_ec_obj_00572d8c.count = 0u;
        GT_STORE_P(r8_ec_obj_00572d8c.link , (u8 *)&r8_ec_obj_00572d8c + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572d80);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001bec98);
    }
    return &r8_ec_obj_00572d8c;
}
