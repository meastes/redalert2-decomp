// auddev.cpp: the original translation unit re-filed as one source (Route A): the accepted
// bodies of its canonical compile group in address order, under the unit's own header
// state (its switches and includes in their original order). The module map
// manifests/original_target/modules/auddev.json carries the addresses and the rows that
// stay in their own files.


#include "shared/audio.hpp"
#include "shared/crt_string.hpp"


// int Audio_Device_Update(AudioDevice *device) (0x00402F60)
// The device's update function (+0x10C until the device is run): returns
// 0x80120000 while the device is busy; once the level span is due, ticks it,
// updates the device levels (and the optional +0xE8 set) and, for every
// playing channel with a source whose own or linked levels changed (or when
// the device levels did), recombines the channel's settings and has its
// driver apply them; then clears the changed flags of the device levels.

int __fastcall Audio_Device_Update(AudioDevice *device)
{
    if (device->unknown_busy_104 != 0) {
        return 0x80120000;
    }
    __int64 now = Audio_Now();
    if (!device->LevelSpan.Is_Due(now)) {
        return 0;
    }
    device->LevelSpan.Tick(now);
    device->Levels.Update();
    if (device->unknown_levels_e8 != 0) {
        device->unknown_levels_e8->Update();
    }
    int changed;
    if (device->unknown_levels_e8 == 0 || (changed = device->unknown_levels_e8->Changed()) == 0) {
        changed = device->Levels.Changed();
    }
    AudioChannel *channel = (AudioChannel *)device->ChannelList.Next;
    while (channel != (AudioChannel *)&device->ChannelList) {
        AudioChannel *next = (AudioChannel *)channel->Next;
        if ((channel->Flags & AUDIO_CHANNEL_PLAYING) && channel->Source != 0) {
            channel->Levels.Update();
            if (changed || channel->Levels.Changed()
                || (channel->unknown_levels_94 != 0 && channel->unknown_levels_94->Changed())
                || (channel->unknown_levels_98 != 0 && channel->unknown_levels_98->Changed())
                || (channel->unknown_levels_9c != 0 && channel->unknown_levels_9c->Changed())
                || (channel->unknown_levels_90 != 0 && channel->unknown_levels_90->Changed())) {
                Audio_Channel_Update_Settings(channel);
                channel->Driver->Apply_Settings(channel);
            }
        }
        channel = next;
    }
    if (device->unknown_levels_e8 != 0) {
        device->unknown_levels_e8->Clear_Changed();
    }
    device->Levels.Clear_Changed();
    return 0;
}


// void AudioTimeSpan::Reset() -- 0x00403820
// Purpose: clears the statistics (the peak window stays) and sets +0x40 to 5000.

void AudioTimeSpan::Reset()
{
    unknown_00 = 0;
    LateLimit = 0;
    Elapsed = 0;
    Peak = 0;
    LastTime = 0;
    TickCount = 0;
    unknown_50 = 0;
    unknown_40 = 5000;
    Maximum = 0;
    unknown_38 = 0;
    unknown_54 = 0;
    LateCount = 0;
}


// void AudioTimeSpan::Set(__int64 value) -- 0x00403870
// Purpose: sets the period and the late limit to value and the peak
// window to ten times the period.

void AudioTimeSpan::Set(__int64 value)
{
    unknown_00 = value;
    LateLimit = value;
    PeakWindow = unknown_00 * 10;
}


// void AudioTimeSpan::Set_08(__int64 value) -- 0x004038A0
// Purpose: sets the late limit.

void AudioTimeSpan::Set_08(__int64 value)
{
    LateLimit = value;
}


// void AudioTimeSpan::Set_20(__int64 value) -- 0x004038C0
// Purpose: sets the peak window.

void AudioTimeSpan::Set_20(__int64 value)
{
    PeakWindow = value;
}


// int AudioTimeSpan::Is_Due(__int64 now) (0x004038E0)
// Whether a full period (+0x00) has passed since the last tick (+0x28),
// compared unsigned.

int AudioTimeSpan::Is_Due(__int64 now)
{
    if ((unsigned __int64)(now - LastTime) < (unsigned __int64)unknown_00) {
        return 0;
    }
    return 1;
}


// void AudioTimeSpan::Tick(__int64 now) -- 0x00403920
// Purpose: records one mixer tick at time now: the elapsed time since the
// previous tick, the tick count, the peak elapsed time (restarted when it
// exceeds the peak window), late ticks (elapsed above the late limit) and
// the maximum elapsed time.

void AudioTimeSpan::Tick(__int64 now)
{
    __int64 elapsed = now - LastTime;
    Elapsed = elapsed;
    TickCount++;
    if ((unsigned __int64)Peak > (unsigned __int64)PeakWindow) {
        Peak = 0;
    }
    if ((unsigned __int64)elapsed > (unsigned __int64)Peak) {
        Peak = elapsed;
    }
    if ((unsigned __int64)elapsed > (unsigned __int64)LateLimit) {
        LateCount++;
    }
    if ((unsigned __int64)elapsed > (unsigned __int64)Maximum) {
        Maximum = elapsed;
    }
    LastTime = now;
}


// void __fastcall AudioTimeSpan::Format(char *buffer) -- 0x004039C0
// Purpose: print "period (elapsed,maximum,peak,~late) spinner" for the device dump; the spinner advances once per tick.

extern char *Audio_Time_Span_Spinner;

void __fastcall AudioTimeSpan::Format(char *buffer)
{
    __int64 now = Audio_Now();
    if (TickCount != unknown_50) {
        if ((unsigned)++unknown_54 >= strlen(Audio_Time_Span_Spinner)) {
            unknown_54 = 0;
        }
        unknown_50 = TickCount;
    }
    if ((unsigned __int64)(unknown_40 + unknown_38) < (unsigned __int64)now) {
        Maximum = unknown_00;
        unknown_38 = now;
    }
    sprintf(buffer, "%05dms (%04d,%04d,%04d,~%2d) %c \n", (int)unknown_00, (int)Elapsed, (int)Maximum, (int)Peak,
            LateCount, Audio_Time_Span_Spinner[unknown_54]);
}


// void Audio_Device_Dump(AudioDevice *device, void (__fastcall *print)(char const *), int with_names) (0x00403A80)
// Prints the device (driver name and index), its mixer and level timing, the frame counters and one line per channel
// (index, type, state, format, priority, volume, name) through the print function (name hypothesis).

void __fastcall Audio_Device_Dump(AudioDevice *device, void (__fastcall *print)(char const *), int with_names)
{
    char line[200];
    char span[100];
    char name[200];
    char format[200];

    print("Audio Device Dump ---------------------\n");
    sprintf(line, "%s (%d)\n", device->Driver->Info->Name, device->Id);
    print(line);
    device->Span.Format(span);
    sprintf(line, "mixer:%s", span);
    print(line);
    device->LevelSpan.Format(span);
    sprintf(line, "level:%s", span);
    print(line);
    sprintf(line, "Frames: %d Oversamp: %d Lag: %d", device->unknown_1d8, device->unknown_1dc, device->unknown_1e0);
    print(line);
    if (with_names) {
        sprintf(line, "Chan:TYPE: STATE : FORMAT  :PRI :VOL: NAME\n");
    } else {
        sprintf(line, "Chan:TYPE: STATE : FORMAT  :PRI :VOL:\n");
    }
    print(line);
    AudioListCursor cursor;
    cursor.First(&device->ChannelList);
    int index = 0;
    for (AudioChannel *channel = (AudioChannel *)cursor.Node; channel != 0; channel = (AudioChannel *)cursor.Next()) {
        char const *state;
        if (channel->Flags & AUDIO_CHANNEL_PLAYING) {
            state = "PLAYING";
        } else if (channel->Flags & AUDIO_CHANNEL_PAUSED) {
            state = "PAUSED ";
        } else {
            state = "FREE   ";
        }
        char const *type;
        if (channel->unknown_0c >= 0x1000) {
            type = "USER";
        } else if (channel->unknown_0c == 1) {
            type = "STD ";
        } else {
            type = "??? ";
        }
        name[0] = '\0';
        sprintf(format, "%02d-%2d-%c%c%c", channel->Format.Rate / 1000,
                channel->Format.Type == AUDIO_FORMAT_PCM ? channel->Format.BytesPerSample * 8 : 4,
                channel->Format.Channels == 1 ? 'M' : 'S', channel->FormatChanged ? '*' : ' ',
                channel->unknown_1a0 ? '+' : ' ');
        sprintf(line, "#%2d :%s:%s:%s:%4d:%3d:%.10s\n", index, type, state, format, channel->unknown_a0,
                ((channel->Settings.Volume.Current >> 16) * 100) >> 14, name);
        print(line);
        index++;
    }
    print("--------------------------------------\n");
}
