#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <cassert>
#include <chrono>
#include <cstring>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <cstdlib>
using namespace std::chrono_literals;
Window findByTitle(Display* d,const std::string& title){
    Window root=DefaultRootWindow(d),rootReturned=0,parent=0,*children=nullptr;
    unsigned int count=0;
    if(!XQueryTree(d,root,&rootReturned,&parent,&children,&count))return 0;
    Window found=0;
    for(unsigned int i=0;i<count;i++){
        char* name=nullptr;
        if(XFetchName(d,children[i],&name)&&name){
            if(std::string(name).find(title)!=std::string::npos)found=children[i];
            XFree(name);
        }
        if(found)break;
    }
    if(children)XFree(children);
    return found;
}
void click(Display* d,Window w,int x,int y){
    XEvent ev{};ev.xbutton.type=ButtonPress;ev.xbutton.display=d;ev.xbutton.window=w;
    ev.xbutton.root=DefaultRootWindow(d);ev.xbutton.button=Button1;ev.xbutton.same_screen=True;ev.xbutton.x=x;ev.xbutton.y=y;
    XSendEvent(d,w,False,ButtonPressMask,&ev);
    ev.xbutton.type=ButtonRelease;XSendEvent(d,w,False,ButtonReleaseMask,&ev);
    XFlush(d);std::this_thread::sleep_for(140ms);
}
int main(){
    Display* d=XOpenDisplay(nullptr);if(!d){std::cerr<<"No test X server\n";return 2;}
    Window main=0;for(int i=0;i<80&&!main;i++){main=findByTitle(d,"Cipher7800  |");std::this_thread::sleep_for(50ms);}
    if(!main){std::cerr<<"Main window missing\n";return 1;}
    click(d,main,115,20);click(d,main,145,62);
    Window input=0;for(int i=0;i<40&&!input;i++){input=findByTitle(d,"Cipher7800 - Input Configuration");std::this_thread::sleep_for(50ms);}
    if(!input){std::cerr<<"Input popup missing\n";return 1;}
    click(d,input,85,725); // Reset defaults
    click(d,input,421,729); // Save
    click(d,input,750,729); // Return
    if(findByTitle(d,"Cipher7800 - Input Configuration")){std::cerr<<"Input popup remained open\n";return 1;}
    for(const char* label:{"[NTSC forced]","[PAL forced]"}){click(d,main,115,20);click(d,main,145,238);if(!findByTitle(d,label)){std::cerr<<"Region selector failed\n";return 1;}}
    click(d,main,115,20);click(d,main,145,238);if(findByTitle(d,"[PAL forced]")){std::cerr<<"Region selector did not return to Auto\n";return 1;}
    for(const char* label:{"[Mouse light gun]","[Mouse paddles]"}){click(d,main,115,20);click(d,main,145,194);if(!findByTitle(d,label)){std::cerr<<"Controller selector failed\n";return 1;}}
    click(d,main,115,20);click(d,main,145,194);if(findByTitle(d,"[Mouse paddles]")||findByTitle(d,"[Mouse light gun]")){std::cerr<<"Controller selector did not restore joystick\n";return 1;}
    // Auto -> None -> XBoard -> XM -> Auto, without shifting existing rows.
    click(d,main,115,20);click(d,main,145,414);
    for(const char* label:{"[XBoard]","[XM]"}){click(d,main,115,20);click(d,main,145,414);if(!findByTitle(d,label)){std::cerr<<"Expansion selector failed\n";return 1;}}
    click(d,main,115,20);click(d,main,145,414);if(findByTitle(d,"[XM]")||findByTitle(d,"[XBoard]")){std::cerr<<"Expansion selector did not return to Auto\n";return 1;}
    click(d,main,45,20);click(d,main,40,193); // File -> Boot without BIOS (toggle)
    click(d,main,45,20);click(d,main,40,237); // File -> Fixed Bank6 override
    click(d,main,45,20);click(d,main,40,281); // File -> Exit
    std::cout<<"PASS: GUI main window, Config > Input, region, controller and expansion selectors, reset/save/return, File > BIOS bypass / Bank6 override, File > Exit\n";
    XCloseDisplay(d);return 0;
}
