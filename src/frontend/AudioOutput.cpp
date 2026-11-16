#include "AudioOutput.hpp"
#include <dlfcn.h>
#include <cerrno>
namespace cipher7800 {
AudioOutput::~AudioOutput(){
    if(pcm_&&close_)close_(pcm_);
    if(library_)dlclose(library_);
}
bool AudioOutput::open(unsigned sampleRate){
    if(pcm_)return true;
    if(!library_)library_=dlopen("libasound.so.2",RTLD_NOW|RTLD_LOCAL);
    if(!library_){status_="ALSA runtime absent";return false;}
    open_=reinterpret_cast<OpenFn>(dlsym(library_,"snd_pcm_open"));
    close_=reinterpret_cast<CloseFn>(dlsym(library_,"snd_pcm_close"));
    setParams_=reinterpret_cast<SetParamsFn>(dlsym(library_,"snd_pcm_set_params"));
    write_=reinterpret_cast<WriteFn>(dlsym(library_,"snd_pcm_writei"));
    recover_=reinterpret_cast<RecoverFn>(dlsym(library_,"snd_pcm_recover"));
    if(!open_||!close_||!setParams_||!write_||!recover_){status_="ALSA API incomplete";return false;}
    // Nonblocking open. SND_PCM_STREAM_PLAYBACK = 0;
    // SND_PCM_FORMAT_S16_LE=2, SND_PCM_ACCESS_RW_INTERLEAVED=3.
    if(open_(&pcm_,"default",0,1)<0){pcm_=nullptr;status_="No default audio device";return false;}
    if(setParams_(pcm_,2,3,1,sampleRate,1,60000)<0){
        close_(pcm_);pcm_=nullptr;status_="Audio format not supported";return false;
    }
    status_="ALSA mono PCM active";
    return true;
}
void AudioOutput::send(const int16_t* samples,size_t count){
    if(!pcm_||!samples||!count)return;
    // Nonblocking output: a full sound buffer should never freeze GUI frames.
    const long written=write_(pcm_,samples,static_cast<unsigned long>(count));
    if(written<0 && written!=-EAGAIN)recover_(pcm_,int(written),1);
    // This simple backend discards unwritten data; device-side latency and
    // exact frame synchronisation remain later work.
}
}
