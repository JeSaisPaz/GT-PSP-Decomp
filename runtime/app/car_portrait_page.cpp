#include "app/car_portrait.hpp"

#include <algorithm>
#include <iterator>

namespace gt::app {

namespace {
constexpr std::uint8_t kScript[] = {
#include "app/portrait/page.inc"
};
constexpr const char *kPage = "Project{\nname string{\"BootProject\"}\nhas_script digit{1}\nchildren[1]{\n"
                              "RootWindow{\nname string{\"BootRoot\"}\nhas_script digit{1}\nchildren[1]{\n"
                              "SceneFace{\nname string{\"SceneFace\"}\n}\n}\n}\n}\n}\n";

// Strings of a script: length byte (up to 127), characters.
void replace_string(std::vector<std::uint8_t> &script, const std::string &from, const std::string &to) {
    const auto stored = [](const std::string &s) { return std::string(1, static_cast<char>(s.size())) + s; };
    const std::string a = stored(from), b = stored(to);
    const auto at = std::search(script.begin(), script.end(), a.begin(), a.end());
    script.insert(script.erase(at, at + static_cast<std::ptrdiff_t>(a.size())), b.begin(), b.end());
}
} // namespace

std::vector<gt::vfs::Vfs::ModOverride> car_portrait_page(const std::string &car) {
    const auto dot = car.find('.');
    const std::string label = car.substr(0, dot), colour = dot == std::string::npos ? "0" : car.substr(dot + 1);
    const auto only = [](const std::string &s, const char *allowed) {
        return !s.empty() && s.size() <= 64 && s.find_first_not_of(allowed) == std::string::npos;
    };
    if (!only(label, "abcdefghijklmnopqrstuvwxyz0123456789_") || !only(colour, "0123456789") || colour.size() > 3) return {};
    std::vector<std::uint8_t> script(std::begin(kScript), std::end(kScript));
    replace_string(script, "@load", "loadCar " + label + " car");
    replace_string(script, "@paint", "setCarVariation " + std::to_string(std::stoi(colour)) + " car");
    const std::string page = kPage;
    return {{"projects/gt5m/boot/boot.mproject", {page.begin(), page.end()}},
            {"projects/gt5m/boot/boot.adc", std::move(script)}};
}

} // namespace gt::app
