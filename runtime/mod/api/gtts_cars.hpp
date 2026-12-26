// gtts:cars live garage / event car core and test double.
#pragma once

#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "mod/api/gtts.hpp"

namespace gtts {

struct GarageView {
  std::vector<std::string> car_ids;
  int count = 0;
  bool operator==(const GarageView&) const = default;
};

struct CarView {
  std::string car_id;
  std::string name;
  bool operator==(const CarView&) const = default;
};

// Live SpecDB values aligned with GENERIC_CAR, ENGINE, CHASSIS and DRIVETRAIN.
struct CarSpec {
  std::string car_id;
  std::string name;
  int price = 0;
  int sell_price = 0;
  int year = 0;
  int country = 0;
  std::string country_code;
  int maker_id = 0;
  std::string maker_label;
  int tuner_id = -1;
  std::string tuner_label;
  int category = 0;
  int power_ps = 0;
  std::string torque;
  int mass_kg = 0;
  int length_mm = 0;
  int width_mm = 0;
  int height_mm = 0;
  std::string drivetrain;
  std::string displacement;
  bool operator==(const CarSpec&) const = default;
};

struct CarsCallRecord {
  std::string op;
  std::string car_id;
  bool ok = true;
  std::string code;
  bool operator==(const CarsCallRecord&) const = default;
};

class ICars {
 public:
  virtual ~ICars() = default;
  virtual Result garage_cars(GarageView* out) = 0;
  virtual Result current_car(CarView* out) = 0;
  virtual Result select_car(std::string_view car_id) = 0;
  virtual Result add_garage_car(std::string_view car_id) = 0;
  virtual Result remove_garage_car(std::string_view car_id) = 0;
  virtual Result car_spec(std::string_view car_id, CarSpec* out) = 0;
  virtual Result car_price(std::string_view car_id, int* out) = 0;
};

class CarStore final : public ICars {
 public:
  CarStore(std::map<std::string, std::string> catalog, std::vector<std::string> garage, std::string current, int capacity = 4,
           std::map<std::string, CarSpec> specs = {});
  Result garage_cars(GarageView* out) override;
  Result current_car(CarView* out) override;
  Result select_car(std::string_view car_id) override;
  Result add_garage_car(std::string_view car_id) override;
  Result remove_garage_car(std::string_view car_id) override;
  Result car_spec(std::string_view car_id, CarSpec* out) override;
  Result car_price(std::string_view car_id, int* out) override;

 private:
  Result check_id(std::string_view car_id) const;
  std::map<std::string, std::string> catalog_;
  std::vector<std::string> garage_;
  std::string current_;
  int capacity_ = 4;
  std::map<std::string, CarSpec> specs_;
};

class CarsDouble final : public ICars {
 public:
  CarsDouble();
  Result garage_cars(GarageView* out) override;
  Result current_car(CarView* out) override;
  Result select_car(std::string_view car_id) override;
  Result add_garage_car(std::string_view car_id) override;
  Result remove_garage_car(std::string_view car_id) override;
  Result car_spec(std::string_view car_id, CarSpec* out) override;
  Result car_price(std::string_view car_id, int* out) override;
  const std::vector<CarsCallRecord>& calls() const { return calls_; }
  std::string expect_calls(const std::vector<CarsCallRecord>& expected) const;

 private:
  Result check_id(std::string_view car_id) const;
  void log(const char* op, std::string_view car_id, const Result& r);
  std::map<std::string, std::string> catalog_;
  std::vector<std::string> garage_;
  std::string current_;
  int capacity_ = 4;
  std::map<std::string, CarSpec> specs_;
  std::vector<CarsCallRecord> calls_;
};

}  // namespace gtts
