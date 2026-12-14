#pragma once

#include <QByteArray>
#include <QHash>
#include <QObject>
#include <QSet>

#include <opus.h>

#include "Core/Snowflake.hpp"

namespace Acheron {
namespace Core {
namespace Audio {

struct VoiceSettings
{
    QByteArray inputDevice;
    QByteArray outputDevice;
    float inputGain = 1.0f;
    float outputVolume = 1.0f;
    int vadThreshold = 0;
    bool noiseSuppression = false;
    bool rnnoiseVad = false;
    bool automaticGainControl = false;
    int opusApplication = OPUS_APPLICATION_AUDIO;
    int opusBitrateKbps = 510;
    int opusComplexity = 10;
    int opusSignalType = OPUS_SIGNAL_MUSIC;
    bool opusFec = false;
    int opusPacketLossPercent = 0;
    bool joinLeaveSounds = true;

    [[nodiscard]] static VoiceSettings load();
    void saveAndApply() const;

    static constexpr int MAX_VAD_THRESHOLD = 2000;
};

class VoiceSettingsNotifier : public QObject
{
    Q_OBJECT
public:
    [[nodiscard]] static VoiceSettingsNotifier *instance();

signals:
    void changed();

private:
    VoiceSettingsNotifier() = default;
};

[[nodiscard]] QHash<Snowflake, float> savedUserVolumes();
void saveUserVolume(Snowflake userId, float gain);
[[nodiscard]] QSet<Snowflake> savedUserMutes();
void saveUserMuted(Snowflake userId, bool muted);

} // namespace Audio
} // namespace Core
} // namespace Acheron
