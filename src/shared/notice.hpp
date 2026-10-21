// The game's notice interfaces (AbstractClass bases at +8 and +0xC; TabClass
// also implements INoticeSink). Slot names are placeholders.
#ifndef RA2_SHARED_NOTICE_HPP
#define RA2_SHARED_NOTICE_HPP

class INoticeSink {
public:
    virtual bool __stdcall INoticeSink_Unknown(long value) = 0;
};

class INoticeSource {
public:
    virtual void __stdcall INoticeSource_Unknown() = 0;
};

#endif
