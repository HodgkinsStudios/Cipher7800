#include "Frontend.hpp"
#include <X11/Xatom.h>
#include <X11/Xutil.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <cerrno>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <string>
#include <sys/wait.h>
#include <thread>
#include <unistd.h>
#include <vector>
namespace cipher7800 {
namespace {
constexpr int MenuHeight=40;
constexpr int RowStart=166;
constexpr int RowHeight=34;
constexpr int InputWidth=1000;
constexpr int InputHeight=800;
constexpr int BottomButtons=705;
std::filesystem::path hscNvramPath(){
    const char* xdg=std::getenv("XDG_DATA_HOME");
    const char* home=std::getenv("HOME");
    auto root=xdg&&xdg[0]=='/'?std::filesystem::path(xdg):std::filesystem::path(home&&*home?home:".")/".local"/"share";
    return root/"HodgkinsStudios"/"Cipher7800"/"hsc"/"scores.bin";
}
bool executableAvailable(const char* executable){
    const char* path=std::getenv("PATH");if(!path)return false;
    std::string list(path);size_t start=0;
    for(;;){const auto end=list.find(':',start);
        const auto dir=list.substr(start,end==std::string::npos?std::string::npos:end-start);
        const auto candidate=(dir.empty()?std::string("."):dir)+"/"+executable;
        if(access(candidate.c_str(),X_OK)==0)return true;
        if(end==std::string::npos)break;
        start=end+1;}
    return false;
}
std::string launchChooser(const std::vector<std::string>& argv){
    int pipefd[2];if(pipe(pipefd)!=0)return {};
    pid_t pid=fork();if(pid<0){close(pipefd[0]);close(pipefd[1]);return {};}
    if(pid==0){
        dup2(pipefd[1],STDOUT_FILENO);close(pipefd[0]);close(pipefd[1]);
        std::vector<char*> args;
        for(const auto& a:argv)args.push_back(const_cast<char*>(a.c_str()));
        args.push_back(nullptr);
        execvp(args[0],args.data());_exit(127);
    }
    close(pipefd[1]);std::string result;char buffer[512];ssize_t n;
    while((n=read(pipefd[0],buffer,sizeof(buffer)))>0){
        if(result.size()+size_t(n)>16384)break;
        result.append(buffer,size_t(n));
    }
    close(pipefd[0]);int status=0;while(waitpid(pid,&status,0)<0&&errno==EINTR){}
    if(!WIFEXITED(status)||WEXITSTATUS(status)!=0)return {};
    while(!result.empty()&&(result.back()=='\r'||result.back()=='\n'))result.pop_back();
    return result;
}
}
unsigned long Frontend::rgb(unsigned int r,unsigned int g,unsigned int b)const{
    // Common 24/32-bit TrueColor desktops; masks are used for non-standard shifts.
    const Visual* v=DefaultVisual(display_,screen_);
    auto pack=[](unsigned int c,unsigned long mask){if(!mask)return 0UL;
        unsigned long shifted=mask;int low=0;while((shifted&1UL)==0){shifted>>=1;++low;}
        int bits=0;while(shifted&1UL){++bits;shifted>>=1;}
        const unsigned long max=(1UL<<bits)-1;return (((unsigned long)c*max+127)/255<<low)&mask;};
    return pack(r,v->red_mask)|pack(g,v->green_mask)|pack(b,v->blue_mask);
}
void Frontend::rect(Window w,int x,int y,unsigned int ww,unsigned int hh,unsigned long color){XSetForeground(display_,gc_,color);XFillRectangle(display_,w,gc_,x,y,ww,hh);}
void Frontend::drawText(Window w,int x,int y,const std::string& str,unsigned long color){XSetForeground(display_,gc_,color);XDrawString(display_,w,gc_,x,y,str.c_str(),int(str.size()));}
bool Frontend::init(){
    display_=XOpenDisplay(nullptr);if(!display_){std::cerr<<"Cipher7800 requires an X11/XWayland desktop.\n";return false;}
    screen_=DefaultScreen(display_);
    main_=XCreateSimpleWindow(display_,RootWindow(display_,screen_),180,130,mainWidth_,mainHeight_,0,BlackPixel(display_,screen_),BlackPixel(display_,screen_));
    XStoreName(display_,main_,"Cipher7800");
    XSelectInput(display_,main_,ExposureMask|ButtonPressMask|KeyPressMask|KeyReleaseMask|StructureNotifyMask);
    wmDelete_=XInternAtom(display_,"WM_DELETE_WINDOW",False);
    XSetWMProtocols(display_,main_,&wmDelete_,1);
    gc_=XCreateGC(display_,main_,0,nullptr);
    const std::array<const char*,4> fonts={"10x20","9x15bold","9x15","fixed"};
    for(const char* name:fonts){font_=XLoadQueryFont(display_,name);if(font_)break;}
    if(font_)XSetFont(display_,gc_,font_->fid);
    std::string loadError;bindings_.load(loadError);emulator_.tryLoadSavedBios(loadError);
    // Sound output is optional: headless Linux, remote desktops and machines
    // without an audio device must still run the emulator normally.
    if(std::getenv("CIPHER7800_NO_AUDIO")==nullptr)audio_.open(emulator_.audioRate());
    XMapWindow(display_,main_);refreshTitle();return true;
}
void Frontend::finish(){if(!display_)return;
    if(emulator_.hscAvailable())saveHsc();
    if(input_)XDestroyWindow(display_,input_);
    if(font_)XFreeFont(display_,font_);
    if(gc_)XFreeGC(display_,gc_);
    if(main_)XDestroyWindow(display_,main_);
    XCloseDisplay(display_);display_=nullptr;
}
void Frontend::drawMain(){
    if(!display_)return;
    rect(main_,0,0,mainWidth_,mainHeight_,rgb(0,0,0));
    if(emulator_.hasVideoSource())drawVideo();
    rect(main_,0,0,mainWidth_,MenuHeight,rgb(231,231,231));
    if(openMenu_==1)rect(main_,0,0,82,MenuHeight,rgb(193,208,229));
    if(openMenu_==2)rect(main_,82,0,112,MenuHeight,rgb(193,208,229));
    drawText(main_,17,27,"File",rgb(22,22,22));
    drawText(main_,100,27,"Config",rgb(22,22,22));
    if(openMenu_==1){
        rect(main_,0,MenuHeight,420,6*44,rgb(245,245,245));
        const std::array<std::string,6> items={"Load Atari 7800 ROM","Load Atari 7800 BIOS","Reset",
            emulator_.biosEnabled()?"Boot without BIOS: Off":"Boot without BIOS: On",
            emulator_.bank6Policy()==2?"Legacy mapper: Auto":emulator_.bank6Policy()==1?"Legacy mapper: Forced Bank6":"Legacy mapper: Header only","Exit"};
        for(int i=0;i<6;i++)drawText(main_,18,MenuHeight+30+i*44,items[i],rgb(20,20,20));
    }else if(openMenu_==2){
        rect(main_,82,MenuHeight,420,9*44,rgb(245,245,245));
        const auto m=emulator_.difficultySwitches();
        const std::array<std::string,9> items={"Input",m&1?"P1 difficulty: Advanced":"P1 difficulty: Basic",m&2?"P2 difficulty: Advanced":"P2 difficulty: Basic",emulator_.paddlesConnected(0)?"P1 controller: Mouse paddles":emulator_.lightGunConnected(0)?"P1 controller: Mouse light gun":"P1 controller: Joystick",emulator_.regionPolicy()==2?"Console timing: PAL (50 Hz)":emulator_.regionPolicy()==1?"Console timing: NTSC (60 Hz)":"Console timing: Auto","Load High Score Cartridge ROM",emulator_.hscAvailable()?"Detach High Score Cartridge":"High Score Cartridge: Not attached","Save High Score SRAM",emulator_.expansionPolicy()==3?"Expansion: XM":emulator_.expansionPolicy()==2?"Expansion: XBoard":emulator_.expansionPolicy()==1?"Expansion: None":"Expansion: Auto"};
        for(int i=0;i<9;++i)drawText(main_,101,MenuHeight+30+i*44,items[i],rgb(20,20,20));
    }
    XFlush(display_);
}
void Frontend::drawVideo(){
    if(!display_||mainHeight_<=MenuHeight||!emulator_.hasVideoSource())return;
    const int srcW=int(cipher7800_frame_width()),srcH=int(cipher7800_frame_height());
    std::vector<uint32_t> frame(size_t(srcW)*srcH);
    if(!emulator_.copyFrame(frame.data(),frame.size()))return;
    const int outW=std::min(mainWidth_,(mainHeight_-MenuHeight)*4/3);
    const int outH=std::min(mainHeight_-MenuHeight,outW*3/4);
    if(outW<=0||outH<=0)return;
    const int scaleW=outW,scaleH=outH;
    const int left=(mainWidth_-scaleW)/2,top=MenuHeight+(mainHeight_-MenuHeight-scaleH)/2;
    const size_t bytes=size_t(scaleW)*scaleH*4;
    char* raw=static_cast<char*>(std::malloc(bytes));
    if(!raw)return;
    auto* dst=reinterpret_cast<uint32_t*>(raw);
    for(int y=0;y<scaleH;y++)for(int x=0;x<scaleW;x++){
        const uint32_t pixel=frame[size_t(y*srcH/scaleH)*srcW+size_t(x*srcW/scaleW)];
        dst[size_t(y)*scaleW+x]=uint32_t(rgb((pixel>>16)&255,(pixel>>8)&255,pixel&255));
    }
    XImage* img=XCreateImage(display_,DefaultVisual(display_,screen_),unsigned(DefaultDepth(display_,screen_)),
        ZPixmap,0,raw,unsigned(scaleW),unsigned(scaleH),32,0);
    if(!img){std::free(raw);return;}
    XPutImage(display_,main_,gc_,img,0,0,left,top,unsigned(scaleW),unsigned(scaleH));
    XDestroyImage(img);
}
void Frontend::drawInput(){
    if(!input_)return;
    const auto fg=rgb(226,234,242),secondary=rgb(169,183,195);
    rect(input_,0,0,InputWidth,InputHeight,rgb(17,24,32));
    rect(input_,0,0,InputWidth,74,rgb(29,43,59));
    drawText(input_,28,32,"Cipher7800  /  Input Configuration",fg);
    drawText(input_,28,59,"Input changes are live. Save writes them to disk; Return keeps them for this session.",secondary);
    const std::string line=gamepad_.connected(0)?"P1: Gamepad connected":"P1: Keyboard active";
    const std::string line2=gamepad_.connected(1)?" | P2: Gamepad connected":" | P2: Keyboard active";
    drawText(input_,30,100,line+line2,secondary);
    if(!gamepad_.available())drawText(input_,30,124,"SDL2 runtime unavailable: keyboard only (install libsdl2-2.0-0).",rgb(244,160,116));
    else drawText(input_,30,124,"Click a keyboard or gamepad cell to remap; press Esc to cancel capture.",secondary);
    rect(input_,25,133,950,31,rgb(44,65,84));
    drawText(input_,40,156,"Action",fg);drawText(input_,340,156,"Keyboard",fg);drawText(input_,630,156,"Gamepad",fg);
    for(int i=0;i<ActionCount;i++){
        const int y=RowStart+i*RowHeight;
        rect(input_,25,y,950,RowHeight-2,(i%2)?rgb(28,38,51):rgb(35,46,61));
        if(capturing_==i)rect(input_,capturingPad_?616:324,y,capturingPad_?342:280,RowHeight-2,rgb(82,106,138));
        drawText(input_,40,y+24,InputConfig::actionName(i),fg);
        const auto& binding=bindings_.entries[i];
        drawText(input_,340,y+24,(capturing_==i&&!capturingPad_)?"Press any key...":binding.key,fg);
        drawText(input_,630,y+24,(capturing_==i&&capturingPad_)?"Press a gamepad control...":Gamepad::buttonName(binding.padButton),fg);
    }
    rect(input_,27,BottomButtons,235,53,rgb(73,82,98));
    rect(input_,320,BottomButtons,235,53,rgb(34,110,117));
    rect(input_,615,BottomButtons,340,53,rgb(70,82,103));
    drawText(input_,91,BottomButtons+34,"Reset Defaults",fg);
    drawText(input_,408,BottomButtons+34,"Save",fg);
    drawText(input_,739,BottomButtons+34,"Return",fg);
    XFlush(display_);
}
void Frontend::flash(const std::string& s){status_=s;std::cerr<<"Cipher7800: "<<s<<'\n';refreshTitle();}
void Frontend::refreshTitle(){if(!display_)return;
    std::string title="Cipher7800  |  "+status_;
    if(emulator_.romLoaded()) title+="  |  "+emulator_.romTitle();
    else if(emulator_.hasVideoSource())title+="  |  PAL BIOS (no cartridge)";
    if(emulator_.regionPolicy())title+=emulator_.regionPolicy()==2?"  [PAL forced]":"  [NTSC forced]";
    if(!emulator_.biosEnabled())title+="  [BIOS bypassed]";
    if(emulator_.fixedBank6Override())title+="  [Fixed Bank6 enabled]";
    else if(emulator_.biosAvailable())title+="  [BIOS loaded]";
    if(emulator_.expansionType()>=2)title+=emulator_.expansionType()==3?"  [XM]":"  [XBoard]";
    if(emulator_.paddlesConnected(0))title+="  [Mouse paddles]";
    else if(emulator_.lightGunConnected(0))title+="  [Mouse light gun]";
    if(emulator_.hscAvailable())title+="  [HSC attached]";
    if(emulator_.paused()&&emulator_.hasVideoSource())title+="  [Paused]";
    XStoreName(display_,main_,title.c_str());
}
std::string Frontend::chooseFile(const char* title,const char* filter){
    // Zenity supplies the GTK OS-native file chooser on Ubuntu GNOME.
    if(executableAvailable("zenity"))
        return launchChooser({"zenity","--file-selection",std::string("--title=")+title,std::string("--file-filter=")+filter,"--file-filter=All files | *"});
    if(executableAvailable("kdialog"))
        return launchChooser({"kdialog","--getopenfilename",".","All files (*)", "--title",title});
    flash("Install zenity (Ubuntu/GNOME) or kdialog (KDE) for the native file picker");
    return {};
}
void Frontend::chooseRom(){
    const auto path=chooseFile("Select Atari 7800 ROM","Atari 7800 ROMs and ZIP archives | *.a78 *.A78 *.bin *.BIN *.rom *.ROM *.zip *.ZIP");
    if(path.empty()){flash("ROM selection cancelled (or Zenity unavailable)");return;}
    std::string error;
    if(!emulator_.loadRom(path,error)){flash("ROM error: "+error);return;}
    flash(emulator_.mapperSupported()?"ROM loaded (video and audio still experimental)":"ROM loaded; mapper not yet supported");
}
void Frontend::chooseBios(){
    const auto path=chooseFile("Select Atari 7800 BIOS","BIOS ROM files | *.rom *.ROM *.bin *.BIN");
    if(path.empty()){flash("BIOS selection cancelled (or Zenity unavailable)");return;}
    std::string error;if(!emulator_.loadBios(path,error)){flash("BIOS error: "+error);return;}
    flash("BIOS stored; matching regional image selected automatically");
}
bool Frontend::saveHsc(){
    if(!emulator_.hscAvailable()){flash("No High Score Cartridge attached");return false;}
    std::string error;
    if(!emulator_.saveHscNvram(hscNvramPath().string(),error)){std::cerr<<"High Score SRAM save failed: "<<error<<"\n";flash("High Score SRAM save failed: "+error);return false;}
    flash("High Score SRAM saved");return true;
}
void Frontend::chooseHsc(){
    const auto path=chooseFile("Select High Score Cartridge ROM (4 KiB)","HSC ROM files | *.rom *.ROM *.bin *.BIN");
    if(path.empty()){flash("High Score Cartridge selection cancelled");return;}
    std::string error;
    if(emulator_.hscAvailable()){
        if(!saveHsc())return;
    }else{
        const auto save=hscNvramPath();std::error_code ec;
        const bool exists=std::filesystem::exists(save,ec);
        if(ec){flash("Cannot inspect High Score SRAM: "+ec.message());return;}
        // Never overwrite a malformed existing score file with fresh RAM.
        if(exists&&!emulator_.loadHscNvram(save.string(),error)){flash("High Score SRAM load failed: "+error);return;}
    }
    if(!emulator_.loadHsc(path,error)){flash("High Score ROM error: "+error);return;}
    flash("High Score Cartridge attached (console reset)");
}
void Frontend::openInput(){
    if(input_)return;
    wasPaused_=emulator_.paused();emulator_.setPaused(true);
    input_=XCreateSimpleWindow(display_,RootWindow(display_,screen_),230,160,InputWidth,InputHeight,0,BlackPixel(display_,screen_),rgb(17,24,32));
    XStoreName(display_,input_,"Cipher7800 - Input Configuration");
    XSetWMProtocols(display_,input_,&wmDelete_,1);
    XSelectInput(display_,input_,ExposureMask|ButtonPressMask|KeyPressMask|KeyReleaseMask);
    capturing_=-1;openMenu_=0;XMapRaised(display_,input_);drawMain();drawInput();refreshTitle();
}
void Frontend::closeInput(){
    if(!input_)return;
    XDestroyWindow(display_,input_);input_=0;capturing_=-1;
    emulator_.setPaused(wasPaused_);drawMain();refreshTitle();
}
void Frontend::handleMainClick(int x,int y){
    if(y<MenuHeight){
        if(x<82)openMenu_=openMenu_==1?0:1;
        else if(x<194)openMenu_=openMenu_==2?0:2;
        else openMenu_=0;
    }else if(openMenu_==1&&x>=0&&x<420&&y>=MenuHeight&&y<MenuHeight+6*44){
        int i=(y-MenuHeight)/44;openMenu_=0;
        switch(i){case 0:chooseRom();break;case 1:chooseBios();break;case 2:emulator_.reset();flash("System reset");break;case 3:emulator_.setBiosEnabled(!emulator_.biosEnabled());
            flash(emulator_.biosEnabled()?"BIOS enabled (console reset)":"BIOS bypassed (console reset)");break;
        case 4:emulator_.setBank6Policy((emulator_.bank6Policy()+1)%3);
            flash(emulator_.bank6Policy()==2?"Legacy mapper auto (console reset)":emulator_.bank6Policy()==1?"Fixed Bank6 forced (console reset)":"Header-only cartridge mapping (console reset)");break;
        case 5:quit_=true;break;}
    }else if(openMenu_==2&&x>=82&&x<502&&y>=MenuHeight&&y<MenuHeight+9*44){
        int row=(y-MenuHeight)/44;openMenu_=0;
        if(row==0)openInput();
        else if(row<=2)emulator_.setDifficultySwitches(uint8_t(emulator_.difficultySwitches()^(1u<<(row-1))));
        else if(row==3){
            if(emulator_.paddlesConnected(0))emulator_.setPaddles(0,false,0,0,false,false);
            else if(emulator_.lightGunConnected(0))emulator_.setPaddles(0,true,paddleX_=32768,paddleY_=32768,false,false);
            else emulator_.setLightGun(0,true,-1,-1,false);
            refreshTitle();
        }
        else if(row==4){emulator_.setRegionPolicy((emulator_.regionPolicy()+1)%3);flash("Console timing changed (console reset)");}
        else if(row==5)chooseHsc();
        else if(row==6){if(saveHsc()){emulator_.unloadHsc();flash("High Score Cartridge detached (console reset)");}}
        else if(row==7)saveHsc();
        else {emulator_.setExpansionPolicy((emulator_.expansionPolicy()+1)%4);flash("Expansion selection changed (console reset)");}
    }
    else openMenu_=0;
    drawMain();
}
void Frontend::handleInputClick(int x,int y){
    if(y>=RowStart&&y<RowStart+ActionCount*RowHeight){
        const int idx=(y-RowStart)/RowHeight;
        if(x>=324&&x<610){capturing_=idx;capturingPad_=false;}
        else if(x>=616&&x<975){capturing_=idx;capturingPad_=true;}
    }else if(y>=BottomButtons&&y<=BottomButtons+53){
        capturing_=-1;
        if(x>=27&&x<=262){bindings_.resetDefaults();flash("Default keybinds restored for this session");}
        else if(x>=320&&x<=555){std::string err;if(bindings_.save(err))flash("Input bindings saved");else flash("Input save error: "+err);}
        else if(x>=615&&x<=955){closeInput();return;}
    }
    drawInput();
}
void Frontend::handleEvent(const XEvent& ev){
    if(ev.type==ClientMessage&&Atom(ev.xclient.data.l[0])==wmDelete_){
        if(ev.xclient.window==input_)closeInput();else if(ev.xclient.window==main_)quit_=true;return;
    }
    if(ev.type==DestroyNotify){if(ev.xdestroywindow.window==input_)input_=0;return;}
    if(ev.type==ConfigureNotify&&ev.xconfigure.window==main_){
        mainWidth_=ev.xconfigure.width;mainHeight_=ev.xconfigure.height;drawMain();return;
    }
    if(ev.type==Expose){
        if(ev.xexpose.count==0){if(ev.xexpose.window==input_)drawInput();else if(ev.xexpose.window==main_)drawMain();}
    }else if(ev.type==ButtonPress){
        if(ev.xbutton.window==input_)handleInputClick(ev.xbutton.x,ev.xbutton.y);
        else if(ev.xbutton.window==main_&&!input_)handleMainClick(ev.xbutton.x,ev.xbutton.y);
    }else if(ev.type==KeyPress){
        KeySym key=XLookupKeysym(const_cast<XKeyEvent*>(&ev.xkey),0);
        if(ev.xkey.window==input_){
            if(key==XK_Escape){capturing_=-1;drawInput();}
            else if(capturing_>=0&&!capturingPad_){
                const char* name=XKeysymToString(key);
                if(name){bindings_.entries[capturing_].key=name;capturing_=-1;drawInput();}
            }
        }else if(ev.xkey.window==main_){heldKeys_.insert(key);}
    }else if(ev.type==KeyRelease&&ev.xkey.window==main_){
        KeySym key=XLookupKeysym(const_cast<XKeyEvent*>(&ev.xkey),0);heldKeys_.erase(key);
    }
}
void Frontend::pollInputs(){
    gamepad_.update();
    bool changed=false;
    for(int p=0;p<2;p++){
        const bool present=gamepad_.connected(p);
        if(lastPadPresent_[p]!=present){lastPadPresent_[p]=present;changed=true;}
    }
    if(changed&&input_)drawInput();
    int port=-1,code=-1;
    if(gamepad_.captureNewPress(port,code)&&input_&&capturing_>=0&&capturingPad_){
        // Capture from the matching P1/P2 controller; console switches use P1.
        if(port==InputConfig::controllerPort(capturing_)){
            bindings_.entries[capturing_].padButton=code;capturing_=-1;drawInput();
        }
    }
    ConsoleInputs inputs{};
    for(int i=0;i<ActionCount;i++){
        const int p=InputConfig::controllerPort(i);
        if(gamepad_.connected(p))inputs.pressed[i]=gamepad_.pressed(p,bindings_.entries[i].padButton);
        else {const KeySym ks=XStringToKeysym(bindings_.entries[i].key.c_str());inputs.pressed[i]=ks!=NoSymbol&&heldKeys_.count(ks)!=0;}
    }
    emulator_.setInputs(inputs);
    if(emulator_.lightGunConnected(0)){
        Window root,child;int rx,ry,mx,my;unsigned mask=0;
        int x=-1,y=-1;bool trigger=false;
        if(!input_&&!openMenu_&&XQueryPointer(display_,main_,&root,&child,&rx,&ry,&mx,&my,&mask)){
            const int w=std::min(mainWidth_,(mainHeight_-MenuHeight)*4/3);
            const int h=std::min(mainHeight_-MenuHeight,w*3/4);
            const int left=(mainWidth_-w)/2,top=MenuHeight+(mainHeight_-MenuHeight-h)/2;
            if(w>0&&h>0&&mx>=left&&mx<left+w&&my>=top&&my<top+h){
                x=(mx-left)*int(cipher7800_frame_width())/w;
                y=(my-top)*int(cipher7800_frame_height())/h;
            }
            trigger=my>=MenuHeight&&my<mainHeight_&&mx>=0&&mx<mainWidth_&&(mask&Button1Mask);
        }
        emulator_.setLightGun(0,true,x,y,trigger);
    }else if(emulator_.paddlesConnected(0)){
        Window root,child;int rx,ry,mx,my;unsigned mask=0;
        bool fireFirst=false,fireSecond=false;
        if(!input_&&!openMenu_&&XQueryPointer(display_,main_,&root,&child,&rx,&ry,&mx,&my,&mask)){
            const int w=std::min(mainWidth_,(mainHeight_-MenuHeight)*4/3);
            const int h=std::min(mainHeight_-MenuHeight,w*3/4);
            const int left=(mainWidth_-w)/2,top=MenuHeight+(mainHeight_-MenuHeight-h)/2;
            if(w>1&&h>1){
                const bool inside=mx>=left&&mx<left+w&&my>=top&&my<top+h;
                if(inside){
                    paddleX_=uint16_t(uint64_t(mx-left)*65535u/unsigned(w-1));
                    paddleY_=uint16_t(uint64_t(my-top)*65535u/unsigned(h-1));
                    fireFirst=bool(mask&Button1Mask);fireSecond=bool(mask&Button3Mask);
                }
            }
        }
        emulator_.setPaddles(0,true,paddleX_,paddleY_,fireFirst,fireSecond);
    }
}
int Frontend::run(){
    if(!init())return 1;
    using clock=std::chrono::steady_clock;
    auto lastFrame=clock::now();auto lastInput=clock::now();
    while(!quit_){
        while(XPending(display_)){
            XEvent ev;XNextEvent(display_,&ev);handleEvent(ev);
        }
        auto now=clock::now();
        if(now-lastInput>=std::chrono::milliseconds(16)){
            pollInputs();lastInput=now;
        }
        const unsigned frameHz=emulator_.nominalFps();
        if(now-lastFrame>=std::chrono::microseconds(1000000u/frameHz)){
            if(emulator_.running()){
                emulator_.stepFrame();
                std::array<int16_t,2048> samples{};
                // Drain even without hardware audio so the core cannot build
                // up an arbitrarily large queue of stale sound.
                size_t n=0;
                while((n=emulator_.readAudio(samples.data(),samples.size()))>0)
                    audio_.send(samples.data(),n);
                if(!input_&&!openMenu_){drawVideo();XFlush(display_);}
            }
            lastFrame=now;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(3));
    }
    finish();return 0;
}
}
