// CP74: real X11 menu integration using generated HSC firmware and game.
#include <X11/Xlib.h>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <cstdlib>
using namespace std::chrono_literals;
static Window findWindow(Display* d,const std::string& title){
    Window root=DefaultRootWindow(d),parent=0,returned=0,*kids=nullptr;
    unsigned count=0;
    if(!XQueryTree(d,root,&returned,&parent,&kids,&count))return 0;
    Window found=0;
    for(unsigned i=0;i<count;++i){
        char* name=nullptr;
        if(XFetchName(d,kids[i],&name)&&name){
            if(std::string(name).find(title)!=std::string::npos)found=kids[i];
            XFree(name);
        }
        if(found)break;
    }
    if(kids)XFree(kids);
    return found;
}
static void click(Display* d,Window w,int x,int y){
    XEvent ev{};ev.xbutton.type=ButtonPress;ev.xbutton.display=d;ev.xbutton.window=w;
    ev.xbutton.root=DefaultRootWindow(d);ev.xbutton.button=Button1;ev.xbutton.same_screen=True;
    ev.xbutton.x=x;ev.xbutton.y=y;
    XSendEvent(d,w,False,ButtonPressMask,&ev);
    ev.xbutton.type=ButtonRelease;XSendEvent(d,w,False,ButtonReleaseMask,&ev);
    XFlush(d);std::this_thread::sleep_for(100ms);
}
static bool hasTitle(Display* d,Window w,const std::string& value){
    for(int i=0;i<80;++i){char* name=nullptr;bool found=false;
        if(XFetchName(d,w,&name)&&name){found=std::string(name).find(value)!=std::string::npos;XFree(name);}
        if(found)return true;
        std::this_thread::sleep_for(50ms);
    }return false;
}
int main(){
    Display* d=XOpenDisplay(nullptr);if(!d)return 2;
    Window w=0;for(int i=0;i<80&&!w;++i){w=findWindow(d,"Cipher7800  |");std::this_thread::sleep_for(50ms);}
    if(!w)return 1;
    click(d,w,110,20);click(d,w,110,280); // attach HSC
    if(!hasTitle(d,w,"[HSC attached]")){std::cerr<<"HSC attach failed\n";return 1;}
    click(d,w,45,20);click(d,w,45,66); // synthetic game writes to HSC SRAM
    if(!hasTitle(d,w,"CP74 HSC GUI TEST")){std::cerr<<"Game load failed\n";return 1;}
    std::this_thread::sleep_for(300ms);
    click(d,w,45,20);click(d,w,45,281); // normal exit saves SRAM
    XCloseDisplay(d);std::cout<<"PASS CP74 GUI HSC attach and normal exit\n";return 0;
}
