// audchanl.cpp: the original translation unit re-filed as one source (Route A): the accepted
// bodies of its canonical compile group in address order, under the unit's own header
// state (its switches and includes in their original order). The module map
// manifests/original_target/modules/audchanl.json carries the addresses and the rows that
// stay in their own files.


#include "shared/audio.hpp"
#include "shared/crt_memory.hpp"


// void __fastcall Audio_Channel_Destroy(AudioChannel *channel) -- 0x00402550
// Purpose: stops the channel as Audio_Channel_Stop does, detaches it
// from its device (0x004028B0), closes it in the driver and deletes it.

void __cdecl operator delete(void *block);

void __fastcall Audio_Channel_Destroy(AudioChannel *channel)
{
    channel->Driver->Lock(channel);
    if (channel->Flags & (AUDIO_CHANNEL_PLAYING | AUDIO_CHANNEL_PAUSED)) {
        channel->Driver->Stop(channel);
    }
    channel->Driver->Unlock(channel);
    if (channel->unknown_end_callback_bc != 0) {
        channel->unknown_end_callback_bc(channel);
    }
    channel->Source = 0;
    Audio_Channel_Detach(channel);
    channel->Driver->Close(channel);
    operator delete(channel);
}


// void __fastcall Audio_Channel_Stop(AudioChannel *channel) -- 0x004025B0
// Purpose: under the driver lock, stops a playing or paused channel in the
// driver; then runs the channel's end callback (+0xBC) and detaches its
// source.

void __fastcall Audio_Channel_Stop(AudioChannel *channel)
{
    channel->Driver->Lock(channel);
    if (channel->Flags & (AUDIO_CHANNEL_PLAYING | AUDIO_CHANNEL_PAUSED)) {
        channel->Driver->Stop(channel);
    }
    channel->Driver->Unlock(channel);
    if (channel->unknown_end_callback_bc != 0) {
        channel->unknown_end_callback_bc(channel);
    }
    channel->Source = 0;
}


// void __fastcall Audio_Channel_Pause(AudioChannel *channel) -- 0x00402600
// Purpose: under the driver lock, pauses a playing channel in the driver
// and marks it paused.

void __fastcall Audio_Channel_Pause(AudioChannel *channel)
{
    channel->Driver->Lock(channel);
    if (channel->Flags & AUDIO_CHANNEL_PLAYING) {
        channel->Flags &= ~AUDIO_CHANNEL_PLAYING;
        channel->Driver->Pause(channel);
        channel->Flags |= AUDIO_CHANNEL_PAUSED;
    }
    channel->Driver->Unlock(channel);
}


// void __fastcall Audio_Channel_Resume(AudioChannel *channel) -- 0x00402650
// Purpose: under the driver lock, resumes a paused channel in the driver
// and marks it playing.

void __fastcall Audio_Channel_Resume(AudioChannel *channel)
{
    channel->Driver->Lock(channel);
    if (channel->Flags & AUDIO_CHANNEL_PAUSED) {
        channel->Driver->Resume(channel);
        channel->Flags &= ~AUDIO_CHANNEL_PAUSED;
        channel->Flags |= AUDIO_CHANNEL_PLAYING;
    }
    channel->Driver->Unlock(channel);
}


// void Audio_Channel_Lock(AudioChannel *channel) (0x004026A0): the channel driver's Lock (+0x28).

void __fastcall Audio_Channel_Lock(AudioChannel *channel)
{
    channel->Driver->Lock(channel);
}


// void Audio_Channel_Unlock(AudioChannel *channel) (0x004026B0): the channel driver's Unlock (+0x2C).

void __fastcall Audio_Channel_Unlock(AudioChannel *channel)
{
    channel->Driver->Unlock(channel);
}


// void __fastcall Audio_Channel_Set_Flag_10(AudioChannel *channel) -- 0x004026C0
// Purpose: sets channel flag 0x10 under the driver lock.

void __fastcall Audio_Channel_Set_Flag_10(AudioChannel *channel)
{
    channel->Driver->Lock(channel);
    channel->Flags |= AUDIO_CHANNEL_FLAG_10;
    channel->Driver->Unlock(channel);
}


// void __fastcall Audio_Channel_Clear_Flag_10(AudioChannel *channel) -- 0x004026F0
// Purpose: clears channel flag 0x10 under the driver lock.

void __fastcall Audio_Channel_Clear_Flag_10(AudioChannel *channel)
{
    channel->Driver->Lock(channel);
    channel->Flags &= ~AUDIO_CHANNEL_FLAG_10;
    channel->Driver->Unlock(channel);
}


// HRESULT __fastcall Audio_Channel_Start(AudioChannel *channel) -- 0x00402720
// Purpose: starts a channel that is neither playing nor paused and has a
// source: updates its levels and combined settings, and under the driver lock starts
// it in the driver, marking it playing on success. Returns the driver's
// result, 0x800F0000 when the channel is already active or 0x80070000
// without a source.

HRESULT __fastcall Audio_Channel_Start(AudioChannel *channel)
{
    if (channel->Flags & (AUDIO_CHANNEL_PLAYING | AUDIO_CHANNEL_PAUSED)) {
        return 0x800f0000;
    }
    if (channel->Source == 0) {
        return 0x80070000;
    }
    channel->Levels.Update();
    Audio_Channel_Update_Settings(channel);
    channel->Driver->Lock(channel);
    HRESULT result = channel->Driver->Start(channel);
    if (result == DS_OK) {
        channel->Flags |= AUDIO_CHANNEL_PLAYING;
    }
    channel->Driver->Unlock(channel);
    return result;
}


// void __fastcall Audio_Channel_Set_Source(AudioChannel *channel, AudioSource *source) -- 0x00402790
// Purpose: attaches a source to the channel. When the source has info
// (0x00408440) the channel keeps it and copies its +0x0C and +0x10 words
// into +0x170 and +0x174/+0x178, clearing the source's first word;
// otherwise the source's own two words are copied there.

void __fastcall Audio_Channel_Set_Source(AudioChannel *channel, AudioSource *source)
{
    channel->Source = source;
    if (source != 0) {
        AudioSourceInfo *info = source->Info();
        channel->SourceInfo = info;
        if (info != 0) {
            channel->unknown_170 = info->unknown_0c;
            channel->unknown_178 = channel->unknown_174 = info->unknown_10;
            source->unknown_00 = 0;
            return;
        }
        channel->unknown_170 = channel->Source->unknown_00;
        channel->unknown_178 = channel->unknown_174 = channel->Source->unknown_04;
    }
}


// int __fastcall Audio_Channel_Set_Format(AudioChannel *channel, AudioFormat const *format) -- 0x00402800
// Purpose: records the channel's format (+0x17C); FormatChanged (+0x19C)
// tells whether it differed. Returns that flag.

int __fastcall Audio_Channel_Set_Format(AudioChannel *channel, AudioFormat const *format)
{
    if (memcmp(format, &channel->Format, sizeof(AudioFormat)) == 0) {
        channel->FormatChanged = 0;
    } else {
        channel->FormatChanged = 1;
        channel->Format = *format;
    }
    return channel->FormatChanged;
}
