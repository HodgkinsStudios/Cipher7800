#include "InputConfig.hpp"
#include "desktop/HostFiles.hpp"
#include <array>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <system_error>
#include <unistd.h>
namespace fs=std::filesystem;
namespace cipher7800 {
namespace {
constexpr std::array<const char*,ActionCount> names={"P1 Up","P1 Down","P1 Left","P1 Right","P1 Fire 1","P1 Fire 2","P2 Up","P2 Down","P2 Left","P2 Right","P2 Fire 1","P2 Fire 2","Console Select","Console Reset","Console Pause"};
constexpr std::array<const char*,ActionCount> keyDefaults={"Up","Down","Left","Right","z","x","w","s","a","d","f","g","F1","F2","p"};
constexpr std::array<int,ActionCount> padDefaults={11,12,13,14,0,1,11,12,13,14,0,1,6,4,7};
}
InputConfig::InputConfig(){resetDefaults();}
static fs::path legacyLocation(){
    const char* x=std::getenv("XDG_CONFIG_HOME");
    if(x&&x[0]=='/')return fs::path(x)/"HodgkinsStudios"/"Cipher7800"/"input.cfg";
    const char* h=std::getenv("HOME");return fs::path(h&&*h?h:".")/".config"/"HodgkinsStudios"/"Cipher7800"/"input.cfg";
}
fs::path InputConfig::location(){return a7800ui::dataRoot()/"config/input.cfg";}
const char* InputConfig::actionName(int i){return i>=0&&i<ActionCount?names[i]:"Unknown";}
int InputConfig::controllerPort(int i){return i>=6&&i<=11?1:0;}
void InputConfig::resetDefaults(){for(int i=0;i<ActionCount;i++)entries[i]={keyDefaults[i],padDefaults[i]};}
bool InputConfig::load(std::string& error){
    std::error_code ec; bool legacy=!fs::exists(location(),ec)&&!ec;
    std::ifstream f(legacy?legacyLocation():location()); if(!f){error="No saved input settings; defaults applied.";return false;}
    auto next=*this;next.resetDefaults();
    std::string line;
    if(!std::getline(f,line) || line!="Cipher7800InputV1") {error="Unsupported input config; defaults retained.";return false;}
    while(std::getline(f,line)){
        std::istringstream s(line);int idx,pad;std::string key,extra;
        if(line.empty()||line[0]=='#')continue;
        if(!(s>>idx>>key>>pad) || (s>>extra)||idx<0||idx>=ActionCount||key.size()>64||pad< -1||pad>255) {error="Malformed input config; defaults retained.";return false;}
        next.entries[idx]={key,pad};
    }
    if(f.bad()){error="Error reading input config.";return false;}
    *this=std::move(next);if(legacy){std::error_code e;fs::create_directories(location().parent_path(),e);if(!e)fs::copy_file(legacyLocation(),location(),fs::copy_options::none,e);}
    error.clear();return true;
}
bool InputConfig::save(std::string& error) const{
    std::error_code ec;auto p=location();fs::create_directories(p.parent_path(),ec);
    if(ec){error="Cannot create config directory: "+ec.message();return false;}
    auto tmp=fs::path(p.string()+".tmp."+std::to_string(getpid()));
    {
        std::ofstream f(tmp,std::ios::trunc);
        if(!f){error="Cannot create input config.";return false;}
        f<<"Cipher7800InputV1\n";
        for(int i=0;i<ActionCount;i++) f<<i<<' '<<entries[i].key<<' '<<entries[i].padButton<<'\n';
        f.close();if(!f){fs::remove(tmp,ec);error="Failed to write input config.";return false;}
    }
    fs::rename(tmp,p,ec);
    if(ec){fs::remove(tmp);error="Failed to install input config: "+ec.message();return false;}
    error.clear();return true;
}
}
