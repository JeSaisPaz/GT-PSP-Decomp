// Calls the main() of the mod script in `slot`. An error in a mod's code outside its functions can leave it
// without one: script_mods.cpp marks this script, so that the VM ends the call then too. The VM finds a module by
// a name written out only, so there is a line for each slot.
export function run(slot: int): void {
  if (slot == 0) {
    __var("gtmod0::main")();
  }
  if (slot == 1) {
    __var("gtmod1::main")();
  }
  if (slot == 2) {
    __var("gtmod2::main")();
  }
  if (slot == 3) {
    __var("gtmod3::main")();
  }
  if (slot == 4) {
    __var("gtmod4::main")();
  }
  if (slot == 5) {
    __var("gtmod5::main")();
  }
  if (slot == 6) {
    __var("gtmod6::main")();
  }
  if (slot == 7) {
    __var("gtmod7::main")();
  }
  if (slot == 8) {
    __var("gtmod8::main")();
  }
  if (slot == 9) {
    __var("gtmod9::main")();
  }
  if (slot == 10) {
    __var("gtmod10::main")();
  }
  if (slot == 11) {
    __var("gtmod11::main")();
  }
  if (slot == 12) {
    __var("gtmod12::main")();
  }
  if (slot == 13) {
    __var("gtmod13::main")();
  }
  if (slot == 14) {
    __var("gtmod14::main")();
  }
  if (slot == 15) {
    __var("gtmod15::main")();
  }
  if (slot == 16) {
    __var("gtmod16::main")();
  }
  if (slot == 17) {
    __var("gtmod17::main")();
  }
  if (slot == 18) {
    __var("gtmod18::main")();
  }
  if (slot == 19) {
    __var("gtmod19::main")();
  }
  if (slot == 20) {
    __var("gtmod20::main")();
  }
  if (slot == 21) {
    __var("gtmod21::main")();
  }
  if (slot == 22) {
    __var("gtmod22::main")();
  }
  if (slot == 23) {
    __var("gtmod23::main")();
  }
  if (slot == 24) {
    __var("gtmod24::main")();
  }
  if (slot == 25) {
    __var("gtmod25::main")();
  }
  if (slot == 26) {
    __var("gtmod26::main")();
  }
  if (slot == 27) {
    __var("gtmod27::main")();
  }
  if (slot == 28) {
    __var("gtmod28::main")();
  }
  if (slot == 29) {
    __var("gtmod29::main")();
  }
  if (slot == 30) {
    __var("gtmod30::main")();
  }
  if (slot == 31) {
    __var("gtmod31::main")();
  }
  if (slot == 32) {
    __var("gtmod32::main")();
  }
  if (slot == 33) {
    __var("gtmod33::main")();
  }
  if (slot == 34) {
    __var("gtmod34::main")();
  }
  if (slot == 35) {
    __var("gtmod35::main")();
  }
}
