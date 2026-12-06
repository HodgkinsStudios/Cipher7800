#pragma once
#include "Gamepad.hpp"
#include "AudioOutput.hpp"
#include "CoreClient.hpp"
#include "InputConfig.hpp"
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <array>
#include <set>
#include <string>
namespace cipher7800 {
class Frontend {
public:
    int run();
private:
    bool init();
    void finish();
    void drawMain();
    void drawInput();
    void drawVideo();
    void handleEvent(const XEvent& ev);
    void handleMainClick(int x,int y);
    void handleInputClick(int x,int y);
    void openInput();
    void closeInput();
    void chooseRom();
    void chooseBios();
    void chooseHsc();
    bool saveHsc();
    void refreshTitle();
    void flash(const std::string& message);
    void drawText(Window win,int x,int baseline,const std::string& str,unsigned long color);
    void rect(Window win,int x,int y,unsigned int w,unsigned int h,unsigned long color);
    std::string chooseFile(const char* title,const char* filter);
    void pollInputs();
    unsigned long rgb(unsigned int r,unsigned int g,unsigned int b)const;
    Display* display_=nullptr;
    Window main_=0,input_=0;
    Atom wmDelete_{};
    GC gc_{};
    XFontStruct* font_=nullptr;
    int screen_=0;
    int mainWidth_=960,mainHeight_=600;
    bool quit_=false;
    int openMenu_=0; // 0 none, 1 File, 2 Config
    int capturing_=-1;
    bool capturingPad_=false;
    bool wasPaused_=false;
    std::string status_="Ready - load an Atari 7800 ROM";
    std::set<KeySym> heldKeys_;
    uint16_t paddleX_=32768,paddleY_=32768;
    CoreClient emulator_;
    InputConfig bindings_;
    Gamepad gamepad_;
    AudioOutput audio_;
    std::array<bool,2> lastPadPresent_{{false,false}};
};
}
