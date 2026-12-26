/* GT PSP EBOOT 0x000016a4 - run the eight wait initialisers and the advertise-wait tail. */
#include "r1_net.h"

extern void fn_002bec50(void);
extern void fn_00001bc0(void);
extern void fn_000017a0(void);
extern void fn_002b9f48(void);
extern void fn_002bf340(void);
extern void fn_002b8e64(void);
extern void fn_00001b80(void);
extern void fn_00001af8(void);
extern void fn_000017b0(void);

void adhoc_waitadvertisee_caller(void)
{
    fn_002bec50();
    fn_00001bc0();
    fn_000017a0();
    fn_002b9f48();
    fn_002bf340();
    fn_002b8e64();
    fn_00001b80();
    fn_00001af8();
    fn_000017b0();
}
