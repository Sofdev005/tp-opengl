#include "AudioMixer.h"
#include <algorithm>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <cstdio>
#include <string>
#include <thread>

struct AudioMixer::Impl {
    static constexpr DWORD sampleRate = 22050, framesPerBlock = 1024;
    static constexpr int blockCount = 3;
    struct Block { std::array<int16_t, framesPerBlock * 2> samples{}; WAVEHDR header{}; std::atomic<bool> free{false}; };
    HWAVEOUT device = nullptr;
    HANDLE event = nullptr;
    std::array<Block, blockCount> blocks{};
    std::thread worker;
    std::atomic<bool> running{false}, ambience{true}, dream{false};
    std::atomic<float> ambienceVolume{0.22f}, dreamVolume{0.14f};
    bool rainOpen = false, rainPlaying = false;
    int rainVolume = -1;
    uint32_t randomState = 0x6d2b79f5u;
    float windLow = 0.0f, rainLow = 0.0f;
    double phaseA = 0.0, phaseB = 0.0, phaseC = 0.0, phaseD = 0.0;

    Impl() {
        // Prefer the runtime asset copy, then fall back to the source project
        // so dropping the MP3 into the project works before a rebuild too.
        MCIERROR openResult = mciSendStringA(
            "open \"assets/audio/rain.mp3\" type mpegvideo alias lighthouseRain", nullptr, 0, nullptr);
        if (openResult != 0)
            openResult = mciSendStringA(
                "open \"../../../assets/audio/rain.mp3\" type mpegvideo alias lighthouseRain", nullptr, 0, nullptr);
        if (openResult == 0) {
            rainOpen = true;
            setRainVolume(32);
        } else {
            std::cerr << "Rain track not found: assets/audio/rain.mp3\n";
        }
        event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        WAVEFORMATEX format{};
        format.wFormatTag=WAVE_FORMAT_PCM; format.nChannels=2; format.nSamplesPerSec=sampleRate;
        format.wBitsPerSample=16; format.nBlockAlign=4; format.nAvgBytesPerSec=sampleRate*4;
        if (!event || waveOutOpen(&device,WAVE_MAPPER,&format,reinterpret_cast<DWORD_PTR>(&Impl::callback),
                                  reinterpret_cast<DWORD_PTR>(this),CALLBACK_FUNCTION)!=MMSYSERR_NOERROR) {
            std::cerr << "Audio output unavailable; scene will run silently.\n";
            if(event)CloseHandle(event);event=nullptr;device=nullptr;return;
        }
        running=true;
        for(int i=0;i<blockCount;++i)submit(i);
        worker=std::thread([this]{pump();});
    }
    ~Impl() {
        if (rainOpen) {
            mciSendStringA("stop lighthouseRain", nullptr, 0, nullptr);
            mciSendStringA("close lighthouseRain", nullptr, 0, nullptr);
        }
        if(!device)return;
        running=false;waveOutReset(device);SetEvent(event);
        if(worker.joinable())worker.join();
        for(auto& b:blocks)waveOutUnprepareHeader(device,&b.header,sizeof(WAVEHDR));
        waveOutClose(device);CloseHandle(event);
    }
    static void CALLBACK callback(HWAVEOUT,UINT message,DWORD_PTR instance,DWORD_PTR parameter,DWORD_PTR) {
        if(message!=WOM_DONE||!instance||!parameter)return;
        auto* self=reinterpret_cast<Impl*>(instance);auto* h=reinterpret_cast<WAVEHDR*>(parameter);
        const size_t i=static_cast<size_t>(h->dwUser);
        if(i<self->blocks.size()){self->blocks[i].free.store(true,std::memory_order_release);SetEvent(self->event);}
    }
    float noise(){randomState=randomState*1664525u+1013904223u;return static_cast<float>((randomState>>8)&0x00ffffffu)/8388607.5f-1.0f;}
    static float clamp(float x){return x < -0.95f ? -0.95f : (x > 0.95f ? 0.95f : x);}
    void makeSamples(Block& b){
        for(DWORD i=0;i<framesPerBlock;++i){
            const float n=noise();windLow+=(n-windLow)*0.0015f;rainLow+=(n-rainLow)*0.065f;
            const float wind=0.30f*windLow+0.035f*static_cast<float>(sin(phaseA));
            const float surf=0.18f*std::abs(rainLow)*(0.35f+0.65f*(0.5f+0.5f*static_cast<float>(sin(phaseB))));
            const float chord=0.075f*(static_cast<float>(sin(phaseC))+0.55f*static_cast<float>(sin(phaseD)));
            const float l=(ambience.load()?(wind+surf)*ambienceVolume.load():0.0f)+(dream.load()?chord*dreamVolume.load():0.0f);
            const float r=(ambience.load()?(wind*0.92f+surf*1.08f)*ambienceVolume.load():0.0f)+(dream.load()?chord*1.06f*dreamVolume.load():0.0f);
            b.samples[i*2]=static_cast<int16_t>(clamp(l)*32767.0f);b.samples[i*2+1]=static_cast<int16_t>(clamp(r)*32767.0f);
            phaseA+=2.0*3.141592653589793*47.0/sampleRate;phaseB+=2.0*3.141592653589793*0.075/sampleRate;
            phaseC+=2.0*3.141592653589793*110.0/sampleRate;phaseD+=2.0*3.141592653589793*(164.81+7.0*sin(phaseB*2.0))/sampleRate;
        }
    }
    void setRain(bool enabled) {
        if (enabled == rainPlaying) return;
        rainPlaying = enabled;
        if (!rainOpen) return;
        if (enabled) mciSendStringA("play lighthouseRain repeat", nullptr, 0, nullptr);
        else mciSendStringA("stop lighthouseRain", nullptr, 0, nullptr);
    }
    void setRainVolume(int value) {
        if (!rainOpen || value == rainVolume) return;
        rainVolume = value;
        char command[96]{};
        std::snprintf(command, sizeof(command), "setaudio lighthouseRain volume to %d", value * 10);
        mciSendStringA(command, nullptr, 0, nullptr);
    }
    void submit(int i){
        Block& b=blocks[static_cast<size_t>(i)];makeSamples(b);
        b.header.lpData=reinterpret_cast<LPSTR>(b.samples.data());b.header.dwBufferLength=static_cast<DWORD>(b.samples.size()*sizeof(int16_t));
        b.header.dwUser=static_cast<DWORD_PTR>(i);b.header.dwFlags=0;
        if(waveOutPrepareHeader(device,&b.header,sizeof(WAVEHDR))!=MMSYSERR_NOERROR||waveOutWrite(device,&b.header,sizeof(WAVEHDR))!=MMSYSERR_NOERROR)b.free.store(true,std::memory_order_release);
    }
    void pump(){while(running.load(std::memory_order_acquire)){WaitForSingleObject(event,INFINITE);if(!running.load(std::memory_order_acquire))break;
        for(int i=0;i<blockCount;++i){Block& b=blocks[static_cast<size_t>(i)];if(!b.free.exchange(false,std::memory_order_acq_rel))continue;
            waveOutUnprepareHeader(device,&b.header,sizeof(WAVEHDR));submit(i);}}}
};
#else
#include <atomic>
struct AudioMixer::Impl {
    std::atomic<bool> ambience{true}, dream{false};
    std::atomic<float> ambienceVolume{0.22f}, dreamVolume{0.14f};
};
#endif

AudioMixer::AudioMixer():impl(std::make_unique<Impl>()){}
AudioMixer::~AudioMixer()=default;
void AudioMixer::setAmbience(bool v){impl->ambience.store(v);}
void AudioMixer::setRain(bool v){
#ifdef _WIN32
    impl->setRain(v);
#else
    (void)v;
#endif
}
void AudioMixer::setDream(bool v){impl->dream.store(v);}
void AudioMixer::setVolumes(float a,float r,float d){
    a=std::clamp(a,0.0f,1.0f);r=std::clamp(r,0.0f,1.0f);d=std::clamp(d,0.0f,1.0f);
    impl->ambienceVolume.store(a);impl->dreamVolume.store(d);
#ifdef _WIN32
    impl->setRainVolume(static_cast<int>(std::lround(r*100.0f)));
#else
    (void)r;
#endif
}
bool AudioMixer::hasRainTrack() const {
#ifdef _WIN32
    return impl->rainOpen;
#else
    return false;
#endif
}
