// What a race changes on a car for that race only: tyres, power, weight and chassis, in the ranges of the game's own
// tuning page (gtts:launch).

type Any = any;

const TYRES: string[] = ["N1", "N2", "N3", "S1", "S2", "S3", "R1", "R2", "R3"];
const FIRST_TYRE: int = 100;  // the game's number of N1

function bad(words: string): Any {
  return __var("gtts:events::failure")("invalid_setup", words);
}

function good(value: Any): Any {
  return __var("gtts:events::success")(value);
}

function isNumber(value: Any): boolean {
  const whole: boolean = value != null && (value.isInstanceOf(__var("System::Int")) || value.isInstanceOf(__var("System::Long")));
  return whole || (value != null && (value.isInstanceOf(__var("System::Float")) || value.isInstanceOf(__var("System::Double"))));
}

// The fields with a number: the name; the smallest and the largest value; how many of the game's units one is.
function fields(cp: Any): Any {
  const chassis: Any = cp.getSettingInfoSuspension();
  const body: Any = cp.getSettingInfoRacingModify();
  const info: Any = cp.getSettingInfoGenericCar();
  const flags: Any = info.GeneralFlags;
  const strong: int = __var("main::gtengine::MSpecDB::checkGenericFlag")("power_uneditable", flags) ? 100 : 120;
  const light: int = __var("main::gtengine::MSpecDB::checkGenericFlag")("weight_uneditable", flags) ? 100 : 85;
  const front: int = chassis.rideheightDFF;
  const rear: int = chassis.rideheightDFR;
  return [
    ["powerPercent", 100, strong, 1], ["weightPercent", light, 100, 1],
    ["downforceFront", body.clMINF, body.clMAXF, 1], ["downforceRear", body.clMINR, body.clMAXR, 1],
    ["rideHeightFront", chassis.rideheightMINF - front, chassis.rideheightMAXF - front, 1],
    ["rideHeightRear", chassis.rideheightMINR - rear, chassis.rideheightMAXR - rear, 1],
    ["springFront", 1, chassis.springrateMINF == chassis.springrateMAXF ? 1 : 10, 1],
    ["springRear", 1, chassis.springrateMINR == chassis.springrateMAXR ? 1 : 10, 1],
    ["damperFront", 1, chassis.dampF1BMINF == chassis.dampF1BMAXF ? 1 : chassis.damplevelBF, 1],
    ["damperRear", 1, chassis.dampF1BMINR == chassis.dampF1BMAXR ? 1 : chassis.damplevelBR, 1],
    ["camberFront", chassis.camberMINF, chassis.camberMAXF, 10], ["camberRear", chassis.camberMINR, chassis.camberMAXR, 10],
    ["toeFront", chassis.toeMINF, chassis.toeMAXF, 100], ["toeRear", chassis.toeMINR, chassis.toeMAXR, 100],
    ["traction", 0, 10, 1]] as Any;
}

function tyre(name: Any): int {
  let i: int = 0;
  while (i < TYRES.length) {
    if (name.isInstanceOf(__var("System::String")) && name == TYRES[i]) {
      return FIRST_TYRE + i;
    }
    i = i + 1;
  }
  return -1;
}

// A level from 1 to 10 between two ends, as the tuning page has it.
function between(level: int, low: int, high: int): int {
  return low + ((level - 1).toFloat() / 9.0 * (high - low).toFloat() + 0.5).toInt();
}

function write(cp: Any, name: string, value: int): void {
  const chassis: Any = cp.getSettingInfoSuspension();
  if (name == "powerPercent") {
    cp.powerModifyRatio = value - 100;
  } else if (name == "weightPercent") {
    cp.weightModifyRatio = value;
  } else if (name == "downforceFront") {
    cp.FrontCl = value;
  } else if (name == "downforceRear") {
    cp.RearCl = value;
  } else if (name == "rideHeightFront") {
    cp.FrontRideheight = value + chassis.rideheightDFF;
  } else if (name == "rideHeightRear") {
    cp.RearRideheight = value + chassis.rideheightDFR;
  } else if (name == "springFront") {
    cp.FrontSpringRate = between(value, chassis.springrateMINF, chassis.springrateMAXF);
  } else if (name == "springRear") {
    cp.RearSpringRate = between(value, chassis.springrateMINR, chassis.springrateMAXR);
  } else if (name == "damperFront") {
    cp.FrontDamperF1B = value;
    cp.FrontDamperF2B = value;
    cp.FrontDamperF1R = value;
    cp.FrontDamperF2R = value;
  } else if (name == "damperRear") {
    cp.RearDamperF1B = value;
    cp.RearDamperF2B = value;
    cp.RearDamperF1R = value;
    cp.RearDamperF2R = value;
  } else if (name == "camberFront") {
    cp.FrontCamber = value;
  } else if (name == "camberRear") {
    cp.RearCamber = value;
  } else if (name == "toeFront") {
    cp.FrontToe = value;
  } else if (name == "toeRear") {
    cp.RearToe = value;
  } else {
    cp.quicktune_tcs = value;
  }
}

// `setup` on the car `cp`, all of it or nothing. `paved`: the course leaves the choice of tyres.
export function apply(cp: Any, setup: Any, paved: boolean): Any {
  if (!setup.isInstanceOf(__var("System::Map"))) {
    return bad("a setup must be an object");
  }
  const front: Any = setup["tyresFront"];
  const rear: Any = setup["tyresRear"];
  if ((front != null && tyre(front) < 0) || (rear != null && tyre(rear) < 0)) {
    return bad("tyres are N1, N2, N3, S1, S2, S3, R1, R2 or R3");
  }
  if ((front != null || rear != null) && !paved) {
    return bad("on dirt and snow the course decides the tyres");
  }
  cp.beginSetting();
  const all: Any = fields(cp);
  const values: Any = [];
  let wrong: string = "";
  let i: int = 0;
  while (i < all.size) {
    const field: Any = all[i];
    const name: string = field[0];
    const given: Any = setup[name];
    let value: Any = null;
    if (given != null && wrong == "") {
      const scale: int = field[3];
      const low: int = field[1];
      const high: int = field[2];
      if (low == high && !(isNumber(given) && given == low)) {
        wrong = name + " cannot be changed on this car";
      } else if (!isNumber(given)) {
        wrong = name + " must be a number";
      } else {
        const units: double = given.toDouble() * scale.toDouble();
        const least: double = low.toDouble();
        const most: double = high.toDouble();
        if (!(units >= least - 0.001 && units <= most + 0.001)) {
          wrong = name + " is out of this car's range: " + low + " to " + high + (scale == 1 ? "" : ", divided by " + scale);
        } else {
          value = (units < 0.0 ? units - 0.5 : units + 0.5).toInt();
          const rest: double = units - (value as int).toDouble();
          if (scale == 1 && (rest > 0.001 || rest < -0.001)) {
            wrong = name + " must be a whole number";
          }
        }
      }
    }
    values.push(value);
    i = i + 1;
  }
  i = 0;
  while (wrong == "" && i < all.size) {
    if (values[i] != null) {
      write(cp, all[i][0], values[i]);
    }
    i = i + 1;
  }
  cp.endSetting();
  if (wrong != "") {
    return bad(wrong);
  }
  if (front == null && rear == null) {
    return good(null);
  }
  cp.beginPartsChange();
  if (front != null) {
    cp.setFrontTireCategory(tyre(front));
  }
  if (rear != null) {
    cp.setRearTireCategory(tyre(rear));
  }
  cp.endPartsChange();
  return good(null);
}

// What fields() gives as a mod sees it: [smallest, largest, step] of every number.
export function limits(cp: Any): Any {
  cp.beginSetting();
  const all: Any = fields(cp);
  const out: Any = __var("System::Map")();
  let i: int = 0;
  while (i < all.size) {
    const field: Any = all[i];
    const scale: int = field[3];
    out[field[0]] = scale == 1 ? [field[1], field[2], 1]
      : [field[1].toDouble() / scale.toDouble(), field[2].toDouble() / scale.toDouble(), 1.0 / scale.toDouble()];
    i = i + 1;
  }
  cp.endSetting();
  return out;
}

// A level of the tuning page from the value between two ends: between() backwards.
function level(value: int, low: int, high: int): int {
  return low == high ? 1 : ((value - low).toFloat() * 9.0 / (high - low).toFloat() + 1.5).toInt();
}

// The car `cp` as apply() would take it.
export function read(cp: Any): Any {
  const tyres: Any = cp.getTireCategories();
  cp.beginSetting();
  const chassis: Any = cp.getSettingInfoSuspension();
  const out: Any = {
    powerPercent: cp.powerModifyRatio + 100, weightPercent: cp.weightModifyRatio,
    downforceFront: cp.FrontCl, downforceRear: cp.RearCl,
    rideHeightFront: cp.FrontRideheight - chassis.rideheightDFF, rideHeightRear: cp.RearRideheight - chassis.rideheightDFR,
    springFront: level(cp.FrontSpringRate, chassis.springrateMINF, chassis.springrateMAXF),
    springRear: level(cp.RearSpringRate, chassis.springrateMINR, chassis.springrateMAXR),
    damperFront: cp.FrontDamperF1B, damperRear: cp.RearDamperF1B,
    camberFront: cp.FrontCamber.toDouble() / 10.0, camberRear: cp.RearCamber.toDouble() / 10.0,
    toeFront: cp.FrontToe.toDouble() / 100.0, toeRear: cp.RearToe.toDouble() / 100.0,
    traction: cp.quicktune_tcs,
  };
  cp.endSetting();
  let i: int = 0;
  while (i < 2) {
    const n: int = tyres[i] - FIRST_TYRE;
    if (n >= 0 && n < TYRES.length) {
      out[i == 0 ? "tyresFront" : "tyresRear"] = TYRES[n];
    }
    i = i + 1;
  }
  return out;
}
