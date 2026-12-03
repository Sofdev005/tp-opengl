#pragma once
#include <memory>
class AudioMixer {
public:
    AudioMixer();
    ~AudioMixer();
    AudioMixer(const AudioMixer&) = delete;
    AudioMixer& operator=(const AudioMixer&) = delete;
    void setAmbience(bool enabled);
    void setRain(bool enabled);
    void setDream(bool enabled);
    void setVolumes(float ambience, float rain, float dream);
    bool hasRainTrack() const;
private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};
