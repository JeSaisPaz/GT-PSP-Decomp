/* GT PSP EBOOT 0x00218ADC - thunk to save_module_hvalue. */
#include "save.h"

u32 save_module_hvalue_thunk(void)
{
    return save_module_hvalue();
}
