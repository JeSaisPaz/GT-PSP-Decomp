// G5 C ABI budget checks: load the calibrated cost model, estimate the
// canonical benchmark counts, enforce over/under budget classification and
// confirm native body time is excluded. Also exercises the same model file
// used by `gtmod check --budget-us`.
#include <cstdio>
#include <cstring>
#include <string>

#include "gtts_vm.h"

static int g_failures = 0;
#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

int main() {
  const std::string model_path = std::string(GT_REPO_ROOT) + "/runtime/bench/cost_model.json";
  GttsError err{};
  GttsCostModel* model = gtts_cost_model_load_file(model_path.c_str(), &err);
  CHECK(model != nullptr);
  if (!model) {
    std::fprintf(stderr, "load_cost_model failed: %s\n", err.message);
    return 1;
  }

  // arithmetic_loop canonical counts (tests/gtts/bench/canonical.json).
  GttsCostCounts loop_counts{};
  loop_counts.instructions = 288;
  loop_counts.steps = 1;
  GttsCostEstimate over{};
  CHECK(gtts_cost_model_estimate(model, &loop_counts, 10.0, 1, &over, &err) == 0);
  CHECK(over.has_budget == 1);
  CHECK(over.budget_us == 10.0);
  CHECK(over.over_budget == 1);
  CHECK(over.script_us > 10.0);
  CHECK(over.total_us == over.script_us);
  CHECK(over.native_body_us == 0.0);
  CHECK(over.native_body_included == 0);
  CHECK(over.note != nullptr && std::strstr(over.note, "native body") != nullptr);

  // Deterministic estimate across calls.
  GttsCostEstimate again{};
  CHECK(gtts_cost_model_estimate(model, &loop_counts, 10.0, 1, &again, &err) == 0);
  CHECK(again.script_us == over.script_us);
  CHECK(again.over_budget == over.over_budget);

  // callback_empty canonical counts with a generous budget is within budget.
  GttsCostCounts empty_counts{};
  empty_counts.instructions = 2;
  empty_counts.steps = 1;
  GttsCostEstimate under{};
  CHECK(gtts_cost_model_estimate(model, &empty_counts, 100000.0, 1, &under, &err) == 0);
  CHECK(under.over_budget == 0);
  CHECK(under.script_us <= 100000.0);
  CHECK(under.script_us > 0.0);

  // Unbounded estimate marks has_budget=0, over_budget=-1 and no budget.
  GttsCostEstimate unbounded{};
  CHECK(gtts_cost_model_estimate(model, &empty_counts, 0.0, 0, &unbounded, &err) == 0);
  CHECK(unbounded.has_budget == 0);
  CHECK(unbounded.over_budget == -1);
  CHECK(unbounded.budget_us == 0.0);

  // Invalid arguments produce an error without touching the estimate.
  CHECK(gtts_cost_model_estimate(nullptr, &empty_counts, 0.0, 0, &unbounded, &err) != 0);
  CHECK(err.message[0] != '\0');

  gtts_cost_model_destroy(model);
  if (g_failures) {
    std::fprintf(stderr, "%d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_budget_tests: PASS (model=%s over=%.3fus under=%.3fus)\n",
              model_path.c_str(), over.script_us, under.script_us);
  return 0;
}
