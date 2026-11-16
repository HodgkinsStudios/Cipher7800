#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
namespace cipher7800 {
// Optional Linux audio backend. No sound server or ALSA headers are required
// to compile; the portable core never links this class.
class AudioOutput {
public:
    AudioOutput()=default;
    ~AudioOutput();
    AudioOutput(const AudioOutput&)=delete;
    AudioOutput& operator=(const AudioOutput&)=delete;
    bool open(unsigned sampleRate);
    void send(const int16_t* samples,size_t count);
    bool active() const{return pcm_!=nullptr;}
    const std::string& status() const{return status_;}
private:
    void* library_=nullptr;
    void* pcm_=nullptr;
    using OpenFn=int(*)(void**,const char*,int,int);
    using CloseFn=int(*)(void*);
    using SetParamsFn=int(*)(void*,int,int,unsigned,unsigned,int,unsigned);
    using WriteFn=long(*)(void*,const void*,unsigned long);
    using RecoverFn=int(*)(void*,int,int);
    OpenFn open_=nullptr;
    CloseFn close_=nullptr;
    SetParamsFn setParams_=nullptr;
    WriteFn write_=nullptr;
    RecoverFn recover_=nullptr;
    std::string status_="Unavailable";
};
}
