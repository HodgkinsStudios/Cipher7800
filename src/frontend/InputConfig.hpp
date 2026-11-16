#pragma once
#include <array>
#include <filesystem>
#include <string>
namespace cipher7800 {
enum class Action : int {P1Up,P1Down,P1Left,P1Right,P1Fire1,P1Fire2,P2Up,P2Down,P2Left,P2Right,P2Fire1,P2Fire2,Select,Reset,Pause,Count};
constexpr int ActionCount=static_cast<int>(Action::Count);
struct Binding {std::string key;int padButton=-1;};
class InputConfig {
public:
    InputConfig();
    static std::filesystem::path location();
    static const char* actionName(int index);
    static int controllerPort(int index);
    void resetDefaults();
    bool load(std::string& error);
    bool save(std::string& error) const;
    std::array<Binding,ActionCount> entries{};
};
}
