/* GT PSP EBOOT 0x00218DB0 - module start registration. */
#include "save.h"

void save_script_module_start(void)
{
    save_script_module_register(1, 0xFFFF);
}
