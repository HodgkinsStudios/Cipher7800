// CP19 X11 integration check: File > Load ROM must accept ZIP via the real UI.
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
int main(){
    Display* d=XOpenDisplay(nullptr);if(!d){std::cerr<<"No display\n";return 2;}
    Window main=0;
    for(int i=0;i<80 && !main;++i){main=findWindow(d,"Cipher7800  |");std::this_thread::sleep_for(50ms);}
    if(!main){std::cerr<<"Cipher7800 window missing\n";XCloseDisplay(d);return 1;}
    click(d,main,45,20); // File
    click(d,main,45,66); // Load Atari 7800 ROM, native picker mocked by test-only zenity
    bool loaded=false;
    for(int i=0;i<80&&!loaded;++i){
        char* title=nullptr;
        if(XFetchName(d,main,&title)&&title){
            loaded=std::string(title).find("CP19 ZIP GUI TEST")!=std::string::npos;
            XFree(title);
        }
        std::this_thread::sleep_for(50ms);
    }
    if(!loaded){std::cerr<<"ROM from ZIP was not loaded through the GUI\n";XCloseDisplay(d);return 1;}
    click(d,main,45,20);
    click(d,main,45,281); // Exit
    std::cout<<"PASS CP19 X11 GUI File > Load Atari 7800 ROM loads .zip via native-picker interface\n";
    XCloseDisplay(d);return 0;
}
