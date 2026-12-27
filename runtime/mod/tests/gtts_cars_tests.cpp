// gtts:cars live garage/current-car tests plus CarStore vs CarsDouble contract.
#include <cstdio>
#include <map>
#include <string>
#include <vector>

#include "mod/api/gtts_cars.hpp"

static int g_failures = 0;

#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

using namespace gtts;

static std::string describe(const Result& r) { return r.ok ? "ok" : "error:" + r.code; }

struct Scenario {
  std::vector<std::string> results;
  GarageView garage;
  CarView current;
  CarSpec compact_spec;
  CarSpec sport_spec;
  bool operator==(const Scenario&) const = default;
};

static Scenario run_scenario(ICars& cars) {
  Scenario s;
  GarageView g;
  CarView c;
  s.results.push_back(describe(cars.garage_cars(&g)));
  s.results.push_back(describe(cars.current_car(&c)));
  s.results.push_back(describe(cars.select_car("car_sport")));
  s.results.push_back(describe(cars.select_car("missing_car")));
  s.results.push_back(describe(cars.add_garage_car("car_sport")));
  s.results.push_back(describe(cars.select_car("car_sport")));
  s.results.push_back(describe(cars.add_garage_car("car_sport")));
  s.results.push_back(describe(cars.add_garage_car("bad id")));
  s.results.push_back(describe(cars.add_garage_car("car_sport")));
  s.results.push_back(describe(cars.remove_garage_car("car_compact")));
  s.results.push_back(describe(cars.remove_garage_car("car_compact")));
  CarSpec spec;
  int price = 0;
  s.results.push_back(describe(cars.car_spec("car_compact", &s.compact_spec)));
  s.results.push_back(describe(cars.car_spec("missing_car", &spec)));
  s.results.push_back(describe(cars.car_spec("bad id", &spec)));
  s.results.push_back(describe(cars.car_price("car_compact", &price)));
  s.results.push_back(describe(cars.car_price("missing_car", &price)));
  cars.car_spec("car_sport", &s.sport_spec);
  cars.garage_cars(&g);
  cars.current_car(&c);
  s.garage = g;
  s.current = c;
  return s;
}

int main() {
  // CarStore behaviour.
  CarStore store({{"car_compact", "Compact"}, {"car_sport", "Sport"}, {"car_x", "X"}}, {"car_compact"}, "car_compact", 2);
  GarageView g;
  CarView c;
  CHECK(store.garage_cars(&g).ok && g.count == 1 && g.car_ids[0] == "car_compact");
  CHECK(store.current_car(&c).ok && c.car_id == "car_compact" && c.name == "Compact");
  CHECK(store.select_car("car_sport").code == "car_not_in_garage");
  CHECK(store.current_car(&c).ok && c.car_id == "car_compact");
  CHECK(store.select_car("nope").code == "unknown_car");
  CHECK(store.select_car("").code == "invalid_car_id");
  CHECK(store.add_garage_car("car_sport").ok);
  CHECK(store.add_garage_car("car_sport").code == "car_already_in_garage");
  CHECK(store.add_garage_car("car_x").code == "garage_full");
  CHECK(store.remove_garage_car("car_x").code == "car_not_in_garage");
  CHECK(store.select_car("car_sport").ok);
  CHECK(store.current_car(&c).ok && c.car_id == "car_sport" && c.name == "Sport");
  CHECK(store.remove_garage_car("car_sport").ok);
  CHECK(store.current_car(&c).ok && c.car_id.empty() && c.name.empty());
  CHECK(store.garage_cars(&g).ok && g.count == 1);
  CarSpec spec;
  int price = 0;
  CHECK(store.car_spec("car_compact", &spec).ok && spec.price == 10000 && spec.sell_price == 2500 &&
        spec.year == 1995 && spec.country_code == "JP" && spec.maker_label == "maker" &&
        spec.tuner_label == "maker" && spec.power_ps == 120 && spec.torque == "15.0" && spec.mass_kg == 1050 &&
        spec.length_mm == 3850 && spec.width_mm == 1690 && spec.height_mm == 1380 && spec.drivetrain == "FF" &&
        spec.displacement == "1595");
  CHECK(store.car_price("car_compact", &price).ok && price == 10000);
  CHECK(store.car_spec("nope", &spec).code == "unknown_car");
  CHECK(store.car_price("", &price).code == "invalid_car_id");

  // Shared scenario: real store and double must match.
  CarStore real({{"car_compact", "Compact"}, {"car_sport", "Sport"}}, {"car_compact"}, "car_compact", 3);
  CarsDouble dbl;
  const Scenario rs = run_scenario(real);
  const Scenario ds = run_scenario(dbl);
  CHECK(rs == ds);
  CHECK((rs.results == std::vector<std::string>{"ok", "ok", "error:car_not_in_garage", "error:unknown_car", "ok", "ok",
                                                "error:car_already_in_garage", "error:invalid_car_id",
                                                "error:car_already_in_garage", "ok", "error:car_not_in_garage",
                                                "ok", "error:unknown_car", "error:invalid_car_id",
                                                "ok", "error:unknown_car"}));
  CHECK(rs.current.car_id == "car_sport");
  CHECK(rs.garage.count == 1 && rs.garage.car_ids[0] == "car_sport");
  CHECK(rs.sport_spec.drivetrain == "FR" && rs.sport_spec.power_ps == 160 && rs.sport_spec.mass_kg == 1150);

  // Double call contract.
  std::vector<CarsCallRecord> expected = {
      {"garageCars", "", true, {}}, {"currentCar", "", true, {}}, {"selectCar", "car_sport", false, "car_not_in_garage"},
      {"selectCar", "missing_car", false, "unknown_car"}, {"addGarageCar", "car_sport", true, {}},
      {"selectCar", "car_sport", true, {}},
      {"addGarageCar", "car_sport", false, "car_already_in_garage"},
      {"addGarageCar", "bad id", false, "invalid_car_id"},
      {"addGarageCar", "car_sport", false, "car_already_in_garage"},
      {"removeGarageCar", "car_compact", true, {}},
      {"removeGarageCar", "car_compact", false, "car_not_in_garage"},
      {"carSpec", "car_compact", true, {}}, {"carSpec", "missing_car", false, "unknown_car"},
      {"carSpec", "bad id", false, "invalid_car_id"},
      {"carPrice", "car_compact", true, {}}, {"carPrice", "missing_car", false, "unknown_car"},
      {"carSpec", "car_sport", true, {}},
      {"garageCars", "", true, {}}, {"currentCar", "", true, {}},
  };
  const std::string diff = dbl.expect_calls(expected);
  CHECK(diff.empty());
  if (!diff.empty()) std::fprintf(stderr, "cars call contract diff: %s\n", diff.c_str());

  // Runtime bindings include the gtts:cars natives.
  int car_bindings = 0;
  for (const auto& b : native_bindings()) {
    if (std::string(b.module) == "gtts:cars") car_bindings++;
  }
  CHECK(car_bindings == 7);

  if (g_failures) {
    std::fprintf(stderr, "gtts_cars_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_cars_tests: ok\n");
  return 0;
}
