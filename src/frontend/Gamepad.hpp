#pragma once
#include <array>
#include <cstdint>
#include <string>
namespace cipher7800 {
// SDL2 loaded dynamically: no SDL2 development headers are needed to build.
// Uses SDL's built-in controller mappings rather than raw joystick axes.
class Gamepad {
public:
    Gamepad();
    ~Gamepad();
    Gamepad(const Gamepad&)=delete;
    Gamepad& operator=(const Gamepad&)=delete;
    void update();
    bool connected(int port) const;
    bool pressed(int port,int code) const;
    bool captureNewPress(int& port,int& code);
    bool available() const{return lib_!=nullptr;}
    static std::string buttonName(int code);
private:
    void* lib_=nullptr;
    std::array<void*,2> pads_{};
    std::array<std::array<bool,128>,2> last_{};
    int (*Init)(uint32_t)=nullptr;
    void (*Quit)(uint32_t)=nullptr;
    int (*Num)()=nullptr;
    int (*IsController)(int)=nullptr;
    void* (*Open)(int)=nullptr;
    void (*Close)(void*)=nullptr;
    int (*Attached)(void*)=nullptr;
    uint8_t (*Button)(void*,int)=nullptr;
    int16_t (*Axis)(void*,int)=nullptr;
    void (*Update)()=nullptr;
};
}
