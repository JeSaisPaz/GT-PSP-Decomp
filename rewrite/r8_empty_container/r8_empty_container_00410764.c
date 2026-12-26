/* GT PSP EBOOT 0x00410764 - r8_empty_container_00410764 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_00410764(void)
{
    if (r8_ec_flag_00573090 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00573090) != 0) {
        GT_STORE_P(r8_ec_obj_0057309c.next , (u8 *)&r8_ec_obj_0057309c + 4u);
        r8_ec_obj_0057309c.extra = 0u;
        r8_ec_obj_0057309c.header = 0u;
        r8_ec_obj_0057309c.count = 0u;
        GT_STORE_P(r8_ec_obj_0057309c.link , (u8 *)&r8_ec_obj_0057309c + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00573090);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_0020a040);
    }
    return &r8_ec_obj_0057309c;
}
