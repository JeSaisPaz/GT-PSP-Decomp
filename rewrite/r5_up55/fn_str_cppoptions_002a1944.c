/* GT PSP EBOOT 0x002a1944 - leaf helper */
#include "r5_up55.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

s32 *fn_str_cppoptions_002a1944(s32 *source_object)
{
  GenFrame_002a1944 frame;
  void *data_ptr;
  s32 status;
  u32 outcome;
  u32 computed;
  u32 call_outcome;
  u32 lookup_outcome;
  u32 final_outcome;
  u32 saved_outcome;
  s32 lock_status;
  s32 match_status;
  s32 lookup_status;
  s32 branch_status;
  s32 check_status;
  s32 action_status;
  s32 pending_status;
  s32 pending_statusa;
  s32 pending_statusb;
  s32 pending_statusc;
  s32 pending_statusd;
  s32 pending_statuse;
  s32 pending_statusf;
  s32 pending_statusg;
  s32 pending_statush;
  callee_dbfa2e_00265b3c(frame.f_40, gen_arrs8_004aee2c);
  data_ptr = callee_00257c20(0x38, 4);
  callee_0027a914(data_ptr, frame.f_40);
  GT_STORE_P(frame.f_3c , data_ptr);
  callee_00272ab4(source_object, &frame.f_3c);
  callee_00265d68(frame.f_40);
  status = *source_object;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  outcome = callee_00284c04();
  callee_00278c30(status, outcome);
  lock_status = *source_object;
  if (lock_status == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  computed = callee_00266ca8();
  callee_00278c30(lock_status, computed);
  match_status = *source_object;
  if (match_status == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  callee_002a0468(frame.f_18);
  callee_00278e50(match_status, frame.f_18);
  callee_002579ec(frame.f_18);
  lookup_status = *source_object;
  if (lookup_status == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  callee_002b2ad0(frame.f_1c);
  callee_00278e50(lookup_status, frame.f_1c);
  callee_002579ec(frame.f_1c);
  branch_status = *source_object;
  if (branch_status == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  callee_00281b1c(frame.f_20, 1);
  callee_00382e98(branch_status, gen_arru8_004aee38, frame.f_20);
  callee_002579ec(frame.f_20);
  check_status = *source_object;
  if (check_status == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  callee_00281b1c(frame.f_24, 2);
  callee_00382e98(check_status, gen_str_004aee40, frame.f_24);
  callee_002579ec(frame.f_24);
  action_status = *source_object;
  if (action_status == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  callee_00281b1c(frame.f_28, 6);
  callee_00382e98(action_status, gen_str_004aee48, frame.f_28);
  callee_002579ec(frame.f_28);
  pending_status = *source_object;
  if (pending_status == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  callee_00281b1c(frame.f_2c, 0);
  callee_00382e98(pending_status, gen_arru8_004aee50, frame.f_2c);
  callee_002579ec(frame.f_2c);
  pending_statusa = *source_object;
  if (pending_statusa == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  callee_00281b1c(frame.f_30, 4);
  callee_00382e98(pending_statusa, gen_arru8_004aee58, frame.f_30);
  callee_002579ec(frame.f_30);
  pending_statusb = *source_object;
  if (pending_statusb == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  callee_00281b1c(frame.f_34, 2);
  callee_00382e98(pending_statusb, gen_arru8_004aee5c, frame.f_34);
  callee_002579ec(frame.f_34);
  pending_statusc = *source_object;
  if (pending_statusc == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  callee_00281b1c(frame.f_38, 1);
  callee_00382e98(pending_statusc, gen_arru8_004aee64, frame.f_38);
  callee_002579ec(frame.f_38);
  pending_statusd = *source_object;
  if (pending_statusd == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  call_outcome = callee_002aeaa4();
  callee_00278c30(pending_statusd, call_outcome);
  pending_statuse = *source_object;
  if (pending_statuse == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  lookup_outcome = callee_00264cd4();
  callee_00278c30(pending_statuse, lookup_outcome);
  pending_statusf = *source_object;
  if (pending_statusf == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  final_outcome = callee_002b1e50();
  callee_00278c30(pending_statusf, final_outcome);
  pending_statusg = *source_object;
  if (pending_statusg == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  saved_outcome = callee_002b1454();
  callee_00278c30(pending_statusg, saved_outcome);
  pending_statush = *source_object;
  if (pending_statush == 0)
  {
    callee_00257b7c(gen_str_004aee30);
  }
  callee_003e2098(pending_statush, gen_str_004aee68, gen_code_002a193c, gen_code_002a193c);
  return source_object;
}
