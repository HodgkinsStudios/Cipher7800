#include "frontend/DesktopApp.hpp"
#include "frontend/Frontend.hpp"
#include <string>
int main(int argc,char** argv){
    if(argc==2 && std::string(argv[1])=="--legacy-x11"){cipher7800::Frontend app;return app.run();}
    return runDesktop(argc,argv);
}
