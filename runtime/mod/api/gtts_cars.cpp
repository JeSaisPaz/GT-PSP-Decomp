// gtts:cars live core and test double.
#include "mod/api/gtts_cars.hpp"

#include <algorithm>
#include <utility>

namespace gtts {
namespace {

bool valid_car_id(std::string_view id) {
  if (id.empty() || id.size() > 64) return false;
  for (char c : id) {
    const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                    c == '_' || c == '.' || c == '-';
    if (!ok) return false;
  }
  return true;
}

}  // namespace

CarStore::CarStore(std::map<std::string, std::string> catalog, std::vector<std::string> garage, std::string current, int capacity,
                   std::map<std::string, CarSpec> specs)
    : catalog_(std::move(catalog)), garage_(std::move(garage)), current_(std::move(current)), capacity_(capacity),
      specs_(std::move(specs)) {
  int index = 0;
  for (const auto& [id, name] : catalog_) {
    if (specs_.find(id) == specs_.end()) {
      CarSpec spec;
      spec.car_id = id;
      spec.name = name;
      spec.price = 10000 + index * 1000;
      spec.sell_price = spec.price / 4;
      spec.year = 1995;
      spec.country_code = "JP";
      spec.maker_label = "maker";
      spec.tuner_label = "maker";
      spec.category = 0;
      spec.power_ps = 120 + index * 40;
      spec.torque = "15.0";
      spec.mass_kg = 1050 + index * 100;
      spec.length_mm = 3850 + index * 200;
      spec.width_mm = 1690;
      spec.height_mm = 1380;
      spec.drivetrain = index == 0 ? "FF" : "FR";
      spec.displacement = "1595";
      specs_[id] = spec;
    }
    ++index;
  }
}

Result CarStore::check_id(std::string_view car_id) const {
  if (!valid_car_id(car_id)) return Result::fail("invalid_car_id", "invalid carId: " + std::string(car_id));
  return Result::success();
}

Result CarStore::garage_cars(GarageView* out) {
  if (out) {
    out->car_ids = garage_;
    out->count = static_cast<int>(garage_.size());
  }
  return Result::success();
}

Result CarStore::current_car(CarView* out) {
  if (out) {
    out->car_id = current_;
    auto it = catalog_.find(current_);
    out->name = it == catalog_.end() ? std::string{} : it->second;
  }
  return Result::success();
}

Result CarStore::select_car(std::string_view car_id) {
  Result r = check_id(car_id);
  if (!r.ok) return r;
  if (catalog_.find(std::string(car_id)) == catalog_.end()) {
    return Result::fail("unknown_car", "unknown car: " + std::string(car_id));
  }
  if (std::find(garage_.begin(), garage_.end(), car_id) == garage_.end()) {
    return Result::fail("car_not_in_garage", "car not in garage: " + std::string(car_id));
  }
  current_ = std::string(car_id);
  return Result::success();
}

Result CarStore::add_garage_car(std::string_view car_id) {
  Result r = check_id(car_id);
  if (!r.ok) return r;
  if (catalog_.find(std::string(car_id)) == catalog_.end()) {
    return Result::fail("unknown_car", "unknown car: " + std::string(car_id));
  }
  if (std::find(garage_.begin(), garage_.end(), car_id) != garage_.end()) {
    return Result::fail("car_already_in_garage", "car already in garage: " + std::string(car_id));
  }
  if (static_cast<int>(garage_.size()) >= capacity_) return Result::fail("garage_full", "garage is full");
  garage_.emplace_back(car_id);
  return Result::success();
}

Result CarStore::remove_garage_car(std::string_view car_id) {
  Result r = check_id(car_id);
  if (!r.ok) return r;
  auto it = std::find(garage_.begin(), garage_.end(), car_id);
  if (it == garage_.end()) return Result::fail("car_not_in_garage", "car not in garage: " + std::string(car_id));
  garage_.erase(it);
  if (current_ == car_id) current_.clear();
  return Result::success();
}

Result CarStore::car_spec(std::string_view car_id, CarSpec* out) {
  Result r = check_id(car_id);
  if (!r.ok) return r;
  auto it = specs_.find(std::string(car_id));
  if (it == specs_.end()) return Result::fail("unknown_car", "unknown car: " + std::string(car_id));
  if (out) *out = it->second;
  return Result::success();
}

Result CarStore::car_price(std::string_view car_id, int* out) {
  CarSpec spec;
  Result r = car_spec(car_id, &spec);
  if (!r.ok) return r;
  if (out) *out = spec.price;
  return Result::success();
}

// --- test double -----------------------------------------------------------

CarsDouble::CarsDouble()
    : catalog_{{"car_compact", "Compact"}, {"car_sport", "Sport"}},
      garage_{"car_compact"},
      current_("car_compact") {
  specs_["car_compact"] = CarSpec{
      "car_compact", "Compact", 10000, 2500, 1995, "JP", "maker", "maker", 0,
      120, "15.0", 1050, 3850, 1690, 1380, "FF", "1595"};
  specs_["car_sport"] = CarSpec{
      "car_sport", "Sport", 11000, 2750, 1995, "JP", "maker", "maker", 0,
      160, "15.0", 1150, 4050, 1690, 1380, "FR", "1595"};
}

void CarsDouble::log(const char* op, std::string_view car_id, const Result& r) {
  calls_.push_back(CarsCallRecord{op, std::string(car_id), r.ok, r.code});
}

Result CarsDouble::check_id(std::string_view car_id) const {
  if (!valid_car_id(car_id)) return Result::fail("invalid_car_id", "invalid carId: " + std::string(car_id));
  return Result::success();
}

Result CarsDouble::garage_cars(GarageView* out) {
  if (out) {
    out->car_ids = garage_;
    out->count = static_cast<int>(garage_.size());
  }
  const Result r = Result::success();
  log("garageCars", "", r);
  return r;
}

Result CarsDouble::current_car(CarView* out) {
  if (out) {
    out->car_id = current_;
    auto it = catalog_.find(current_);
    out->name = it == catalog_.end() ? std::string{} : it->second;
  }
  const Result r = Result::success();
  log("currentCar", "", r);
  return r;
}

Result CarsDouble::select_car(std::string_view car_id) {
  Result r = check_id(car_id);
  if (r.ok && catalog_.find(std::string(car_id)) == catalog_.end()) {
    r = Result::fail("unknown_car", "unknown car: " + std::string(car_id));
  } else if (r.ok && std::find(garage_.begin(), garage_.end(), car_id) == garage_.end()) {
    r = Result::fail("car_not_in_garage", "car not in garage: " + std::string(car_id));
  }
  if (r.ok) current_ = std::string(car_id);
  log("selectCar", car_id, r);
  return r;
}

Result CarsDouble::add_garage_car(std::string_view car_id) {
  Result r = check_id(car_id);
  if (r.ok && catalog_.find(std::string(car_id)) == catalog_.end()) {
    r = Result::fail("unknown_car", "unknown car: " + std::string(car_id));
  } else if (r.ok && std::find(garage_.begin(), garage_.end(), car_id) != garage_.end()) {
    r = Result::fail("car_already_in_garage", "car already in garage: " + std::string(car_id));
  } else if (r.ok && static_cast<int>(garage_.size()) >= capacity_) {
    r = Result::fail("garage_full", "garage is full");
  }
  if (r.ok) garage_.emplace_back(car_id);
  log("addGarageCar", car_id, r);
  return r;
}

Result CarsDouble::remove_garage_car(std::string_view car_id) {
  Result r = check_id(car_id);
  if (r.ok) {
    auto it = std::find(garage_.begin(), garage_.end(), car_id);
    if (it == garage_.end()) r = Result::fail("car_not_in_garage", "car not in garage: " + std::string(car_id));
    else garage_.erase(it);
  }
  if (r.ok && current_ == car_id) current_.clear();
  log("removeGarageCar", car_id, r);
  return r;
}

Result CarsDouble::car_spec(std::string_view car_id, CarSpec* out) {
  Result r = check_id(car_id);
  if (r.ok) {
    auto it = specs_.find(std::string(car_id));
    if (it == specs_.end()) r = Result::fail("unknown_car", "unknown car: " + std::string(car_id));
    else if (out) *out = it->second;
  }
  log("carSpec", car_id, r);
  return r;
}

Result CarsDouble::car_price(std::string_view car_id, int* out) {
  Result r = check_id(car_id);
  if (r.ok) {
    auto it = specs_.find(std::string(car_id));
    if (it == specs_.end()) r = Result::fail("unknown_car", "unknown car: " + std::string(car_id));
    else if (out) *out = it->second.price;
  }
  log("carPrice", car_id, r);
  return r;
}

std::string CarsDouble::expect_calls(const std::vector<CarsCallRecord>& expected) const {
  if (calls_.size() != expected.size()) {
    return "expected " + std::to_string(expected.size()) + " calls, got " + std::to_string(calls_.size());
  }
  for (size_t i = 0; i < calls_.size(); ++i) {
    if (!(calls_[i] == expected[i])) {
      return "call " + std::to_string(i) + " mismatch: expected " + expected[i].op + "/" + expected[i].car_id +
             ", got " + calls_[i].op + "/" + calls_[i].car_id;
    }
  }
  return {};
}

}  // namespace gtts
