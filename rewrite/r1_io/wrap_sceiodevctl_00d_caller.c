/* GT PSP EBOOT 0x00001c0c - run the io-device teardown chain. */
#include "r1_io.h"

extern void fn_0031b12c(void);
extern void fn_002cc878(void);
extern void fn_0030ac2c(void);
extern void fn_002cc830(void);
extern void fn_003300d0(void);
extern void fn_0032f6f0(void);
extern void fn_00329d88(void);
extern void fn_0032f294(void);
extern void fn_002cc828(void);
extern void fn_002cc8d0(void);
extern void fn_002cc96c(void);

void wrap_sceiodevctl_00d_caller(void)
{
    fn_0031b12c();
    fn_002cc878();
    fn_0030ac2c();
    fn_002cc830();
    fn_003300d0();
    fn_0032f6f0();
    fn_00329d88();
    fn_0032f294();
    fn_002cc828();
    fn_002cc8d0();
    fn_002cc96c();
    return;
}
