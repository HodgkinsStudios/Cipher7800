#include "Gamepad.hpp"
#include <cmath>
#include <dlfcn.h>
#include <sstream>
namespace cipher7800 {
namespace {constexpr uint32_t SDL_INIT_GAMECONTROLLER=0x00002000u;}
Gamepad::Gamepad(){
    lib_=dlopen("libSDL2-2.0.so.0",RTLD_NOW|RTLD_LOCAL);
    if(!lib_)lib_=dlopen("libSDL2.so",RTLD_NOW|RTLD_LOCAL);
    if(!lib_)return;
#define LOAD(member,symbol) member=reinterpret_cast<decltype(member)>(dlsym(lib_,symbol));if(!member){dlclose(lib_);lib_=nullptr;return;}
    LOAD(Init,"SDL_InitSubSystem") LOAD(Quit,"SDL_QuitSubSystem")
    LOAD(Num,"SDL_NumJoysticks") LOAD(IsController,"SDL_IsGameController")
    LOAD(Open,"SDL_GameControllerOpen") LOAD(Close,"SDL_GameControllerClose")
    LOAD(Attached,"SDL_GameControllerGetAttached") LOAD(Button,"SDL_GameControllerGetButton")
    LOAD(Axis,"SDL_GameControllerGetAxis") LOAD(Update,"SDL_GameControllerUpdate")
#undef LOAD
    if(Init(SDL_INIT_GAMECONTROLLER)!=0){dlclose(lib_);lib_=nullptr;return;}
    update();
}
Gamepad::~Gamepad(){if(lib_){for(void* c:pads_)if(c)Close(c);Quit(SDL_INIT_GAMECONTROLLER);dlclose(lib_);}}
void Gamepad::update(){
    if(!lib_)return;
    Update();
    for(int p=0;p<2;p++)if(pads_[p]&&!Attached(pads_[p])){Close(pads_[p]);pads_[p]=nullptr;last_[p].fill(false);}
    for(int i=0;i<Num();i++){
        if(!IsController(i))continue;
        // Open returns an existing controller handle (SDL reference-counted).
        // Avoid opening an already tracked device by using instance IDs would be
        // preferable; CP01 associates first/second present devices in enumeration order.
        // Only attempt new opens when a slot is vacant.
        int target=-1;for(int p=0;p<2;p++)if(!pads_[p]){target=p;break;}
        if(target<0)break;
        void* candidate=Open(i);
        if(!candidate)continue;
        bool duplicate=false;for(void* old:pads_)if(old==candidate)duplicate=true;
        if(duplicate){Close(candidate);continue;}
        pads_[target]=candidate;last_[target].fill(false);
    }
}
bool Gamepad::connected(int port)const{return lib_&&port>=0&&port<2&&pads_[port]&&Attached(pads_[port]);}
bool Gamepad::pressed(int port,int code)const{
    if(!connected(port))return false;
    if(code>=0&&code<=14){
        if(Button(pads_[port],code))return true;
        // Accept analogue stick directions when bound to standard D-pad.
        if(code==11)return Axis(pads_[port],1)<-16000;
        if(code==12)return Axis(pads_[port],1)>16000;
        if(code==13)return Axis(pads_[port],0)<-16000;
        if(code==14)return Axis(pads_[port],0)>16000;
        return false;
    }
    if(code>=100&&code<108){const int axis=(code-100)/2;const bool positive=(code&1)!=0;
        return positive?Axis(pads_[port],axis)>16000:Axis(pads_[port],axis)<-16000;
    }
    return false;
}
bool Gamepad::captureNewPress(int& port,int& code){
    bool found=false;
    for(int p=0;p<2;p++)for(int c=0;c<128;c++){
        if(c>=15&&c<100)continue;
        if(c>=108)break;
        const bool now=pressed(p,c);if(!found&&now&&!last_[p][c]){port=p;code=c;found=true;}
        last_[p][c]=now;
    }
    return found;
}
std::string Gamepad::buttonName(int code){
    const char* names[]={"A","B","X","Y","Back","Guide","Start","L Stick","R Stick","L Shoulder","R Shoulder","D-pad Up","D-pad Down","D-pad Left","D-pad Right"};
    if(code==-1)return "Unassigned";
    if(code>=0&&code<=14)return names[code];
    if(code>=100&&code<108)return "Axis "+std::to_string((code-100)/2)+((code&1)?" +":" -");
    return "Button "+std::to_string(code);
}
}
