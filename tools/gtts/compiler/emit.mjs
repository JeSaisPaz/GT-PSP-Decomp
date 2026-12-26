import { emitModule } from '../../adhoc/lib/adc.mjs';

export function emitAdc(ir, options = {}) {
  return emitModule(ir, options);
}
