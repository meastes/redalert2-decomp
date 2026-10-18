// SPDX-License-Identifier: GPL-3.0-or-later
#include "platform/BootCampMissionWorld.hpp"
#include "sim/MissionTagObjectExpiration.hpp"
#include "sim/MissionTriggerDestruction.hpp"
#include "sim/UnitDiscovery.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <map>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace ra2 {
namespace {
constexpr const char* ObjectiveTag="043bd15c";
constexpr const char* ObjectiveTrigger="043b011c";
std::int32_t integer(const std::string& text) {
    std::int32_t value=0;const auto [end,error]=std::from_chars(text.data(),text.data()+text.size(),value);
    if(error!=std::errc{}||end!=text.data()+text.size())throw std::invalid_argument("Invalid Boot Camp mission integer");
    return value;
}
int houseIndex(const MissionDefinition& mission,const std::string& name) {
    const auto normalized=[](std::string value){value=lower(value);constexpr std::string_view suffix=" house";
        if(value.size()>suffix.size()&&value.ends_with(suffix))value.resize(value.size()-suffix.size());return value;};
    for(const auto& [id,candidate]:mission.houses)if(normalized(candidate)==normalized(name))return id;
    throw std::invalid_argument("Missing Boot Camp mission House association");
}
struct EventOwner {
    std::int32_t kind=0,value=0;MissionTriggerEvent* next=nullptr;MissionTriggerEvent view;
    EventOwner(std::int32_t k,std::int32_t v):kind(k),value(v),view{kind,value,next}{}
};
struct ActionOwner {
    MissionTriggerAction* next=nullptr;MissionTriggerAction view;const MissionActionDefinition& definition;
    explicit ActionOwner(const MissionActionDefinition& d):view{next},definition(d){}
};
struct TriggerOwner {
    std::int32_t countryIndex=0;MissionTriggerCountry country;MissionTriggerCountry* countryPointer=nullptr;
    MissionTriggerEvent* eventPointer=nullptr;MissionTriggerAction* actionPointer=nullptr;MissionTriggerType type;
    MissionTriggerType* typePointer=nullptr;std::uint8_t destroyed=0,enabled=1,suppress=0;
    MissionEventTimer timer{};std::int32_t timerPadding=0;std::uint32_t occurred=0;
    MissionTriggerServices services;MissionTriggerState state;MissionTagTrigger* next=nullptr;MissionTagTrigger view;
    TriggerOwner(std::int32_t house,MissionTriggerEvent* event,MissionTriggerAction* action,const std::int32_t& frame):
        countryIndex(house),country{countryIndex},countryPointer(&country),eventPointer(event),actionPointer(action),
        type{countryPointer,eventPointer,actionPointer},typePointer(&type),services{frame,suppress},
        state{typePointer,destroyed,enabled,timer,timerPadding,occurred},view{state,services,next}{}
};
struct TagOwner {
    std::int32_t persistence=0,instances=0;std::uint8_t executing=0,destroyed=0;
    MissionTagType type;MissionTagType* typePointer=nullptr;MissionTagTrigger* first=nullptr;MissionTagState view;
    explicit TagOwner(std::int32_t policy):persistence(policy),type{persistence},typePointer(&type),view{typePointer,first,instances,executing}{}
};
struct StructureOwner {
    int actorKey=0,house=0;MissionTagState* tag=nullptr;const void* link30=nullptr;
    UnitDiscoveryActor discovery{};std::unique_ptr<MissionTagExpirationRecipient> recipient;
};
}

struct BootCampMissionWorld::Impl {
    const MissionDefinition& mission;
    const std::int32_t& frame;
    const MissionTriggerDefinition& triggerDefinition;
    TagOwner tag;
    std::unique_ptr<EventOwner> event;
    std::vector<std::unique_ptr<ActionOwner>> actions;
    std::unique_ptr<TriggerOwner> trigger;
    std::map<int,std::unique_ptr<StructureOwner>> structures;
    std::map<int,UnitDiscoveryHouse> houses;
    int currentHouse=-1;
    ActionEffects actionEffects;
    StructureOwner* activeObject=nullptr;

    std::int32_t deferredCapacity=8,deferredCount=0,deferredGrowth=2;std::uint8_t deferredOwns=1;
    std::array<const void*,8> deferredBacking{};std::span<const void*> deferredSlots{deferredBacking};
    MissionDeferredDelete deferred{deferredCapacity,deferredOwns,deferredCount,deferredGrowth,deferredSlots,{}};

    std::array<std::int32_t,4> registryCount{};
    std::array<std::array<const void*,4>,4> registryBacking{};
    std::array<std::span<const void*>,4> registrySlots{registryBacking[0],registryBacking[1],registryBacking[2],registryBacking[3]};
    std::array<int,4> registryIdentity{};
    std::array<std::unique_ptr<MissionExpirationVector<const void*>>,4> registries;

    std::int32_t recipientCount=0;std::array<MissionTagExpirationRecipient*,4> recipientBacking{};
    std::span<MissionTagExpirationRecipient*> recipientSlots{recipientBacking};int recipientIdentity=0;
    std::unique_ptr<MissionExpirationVector<MissionTagExpirationRecipient*>> recipients;
    const void* tagLink30=nullptr;std::unique_ptr<MissionTagExpiredAbstract> expiredTag;
    std::int32_t pointCount=0;std::array<std::uint32_t,1> pointBacking{};std::span<std::uint32_t> pointSlots{pointBacking};int pointIdentity=0;
    std::unique_ptr<MissionExpirationVector<std::uint32_t>> points;
    std::uint32_t fallbackPoint=0;MissionTagState* fallbackTag=nullptr;const void* fallback2c=nullptr;const void* fallback30=nullptr;const void* fallbackContent=nullptr;int fallbackIdentity=0;
    std::unique_ptr<MissionExpirationCell> fallback;std::span<MissionExpirationCell* const> noCells;
    std::unique_ptr<MissionTagExpirationMap> expirationMap;
    const void* global680=nullptr;const void* global684=nullptr;
    std::unique_ptr<MissionTagExpirationServices> expiration;

    std::uint32_t emptyCell=0x7fff7fff;std::uint8_t sessionActive=0;
    std::unique_ptr<MissionTagServices> tagServices;
    std::unique_ptr<MissionTriggerDestructionServices> triggerDestruction;
    std::unique_ptr<MissionTagDestructionServices> tagDestruction;
    MissionDeferredCleanupRecord triggerRecord{},tagRecord{};
    std::unique_ptr<MissionDeferredCleanupServices> cleanup;
    bool triggerBase=false,triggerFreed=false,tagBase=false,tagFreed=false;

    Impl(const MissionDefinition& m,const Ini& source,const std::int32_t& f):mission(m),frame(f),
        triggerDefinition(m.triggers.at(ObjectiveTrigger)),tag(m.tags.at(ObjectiveTag).persistence) {
        const auto& tagDefinition=mission.tags.at(ObjectiveTag);
        if(tagDefinition.trigger!=ObjectiveTrigger||tagDefinition.persistence!=0||triggerDefinition.id!=ObjectiveTrigger||
           triggerDefinition.linked!="<none>"||triggerDefinition.flags!=std::array<std::int32_t,5>{0,1,1,1,0}||
           triggerDefinition.events.size()!=1||triggerDefinition.events[0].kind!=4||triggerDefinition.events[0].mode!=0||integer(triggerDefinition.events[0].argument)!=0||
           triggerDefinition.actions.size()!=10)
            throw std::invalid_argument("Unsupported Day1 objective mission records");
        constexpr std::array<std::int32_t,10> actionKinds{11,4,17,19,37,54,53,21,54,53};
        for(std::size_t i=0;i<actionKinds.size();++i)if(triggerDefinition.actions[i].kind!=actionKinds[i])
            throw std::invalid_argument("Unsupported Day1 objective action records");
        event=std::make_unique<EventOwner>(4,0);
        actions.reserve(triggerDefinition.actions.size());
        for(const auto& definition:triggerDefinition.actions)actions.push_back(std::make_unique<ActionOwner>(definition));
        for(std::size_t i=0;i+1<actions.size();++i)actions[i]->next=&actions[i+1]->view;
        trigger=std::make_unique<TriggerOwner>(houseIndex(mission,triggerDefinition.house),&event->view,&actions.front()->view,frame);
        tag.first=&trigger->view;
        trigger->services.resolveHouse=[this](std::int32_t id)->const void*{return &houses.at(id);};
        trigger->services.resetPadding=[] {throw std::invalid_argument("Objective discovery does not reset a timer");return 0;};
        trigger->services.executeAction=[this](MissionTriggerAction& action,const void*,const void*,MissionTriggerState&,std::uint32_t&){
            if(!actionEffects)throw std::invalid_argument("Boot Camp objective action effects require recovery");
            for(const auto& owner:actions)if(&owner->view==&action)return actionEffects(owner->definition);
            throw std::invalid_argument("Foreign Boot Camp objective action");
        };
        for(const auto& [id,name]:mission.houses) {
            auto& h=houses[id];h.human134=std::uint8_t(lower(name)==lower(mission.player));
            h.control135=std::uint8_t(source.boolean(name,"PlayerControl"));
        }
        currentHouse=houseIndex(mission,mission.player);
        for(const auto& definition:mission.actors)if(definition.kind==MissionActorKind::Structure&&definition.tag==ObjectiveTag) {
            if(definition.key!=1019675&&definition.key!=1019676)throw std::invalid_argument("Unexpected first-objective structure identity");
            const bool first=definition.key==1019675;
            if(lower(definition.type)!=(first?"caarmy04":"caarmy01")||definition.x!=(first?71:69)||definition.y!=(first?92:96)||definition.health!=256)
                throw std::invalid_argument("Unexpected first-objective structure record");
            auto owner=std::make_unique<StructureOwner>();owner->actorKey=definition.key;owner->house=houseIndex(mission,definition.house);
            owner->discovery.owner=owner->house;owner->discovery.mission98=-1;owner->discovery.queuedA0=-1;owner->discovery.hasTag=true;
            (void)setMissionObjectTag({owner->tag,owner.get()},&tag.view);
            structures.emplace(owner->actorKey,std::move(owner));
        }
        if(structures.size()!=2||tag.instances!=2)throw std::invalid_argument("Day1 objective structure ownership differs");

        registryBacking[0][0]=&trigger->view;registryCount[0]=1;
        registryBacking[1][0]=&trigger->view;registryBacking[1][1]=&tag.view;registryCount[1]=2;
        registryBacking[2][0]=&trigger->view;registryBacking[2][1]=&tag.view;registryCount[2]=2;
        registryBacking[3][0]=&tag.view;registryCount[3]=1;
        for(std::size_t i=0;i<registries.size();++i)registries[i]=std::make_unique<MissionExpirationVector<const void*>>(MissionExpirationVector<const void*>{registryCount[i],registrySlots[i],&registryIdentity[i]});
        expiredTag=std::make_unique<MissionTagExpiredAbstract>(MissionTagExpiredAbstract{tag.view,&tag.view,tagLink30});
        for(auto& [key,owner]:structures) {
            MissionTagObjectReferences references{owner->tag,owner->link30,owner.get()};
            owner->recipient=std::make_unique<MissionTagExpirationRecipient>(bindMissionTagObjectExpiration(references,*expiredTag));
            recipientBacking[std::size_t(recipientCount++)]=owner->recipient.get();
        }
        recipients=std::make_unique<MissionExpirationVector<MissionTagExpirationRecipient*>>(MissionExpirationVector<MissionTagExpirationRecipient*>{recipientCount,recipientSlots,&recipientIdentity});
        points=std::make_unique<MissionExpirationVector<std::uint32_t>>(MissionExpirationVector<std::uint32_t>{pointCount,pointSlots,&pointIdentity});
        fallback=std::make_unique<MissionExpirationCell>(MissionExpirationCell{fallbackPoint,fallbackTag,fallback2c,fallback30,fallbackContent,&fallbackIdentity});
        expirationMap=std::make_unique<MissionTagExpirationMap>(MissionTagExpirationMap{*points,*registries[1],noCells,*fallback,{}});
        expiration=std::make_unique<MissionTagExpirationServices>(MissionTagExpirationServices{global680,global684,*recipients,*expirationMap,*registries[2]});
        expiration->abstractType=[](MissionTagState&){return false;};
        tagServices=std::make_unique<MissionTagServices>(MissionTagServices{deferred,emptyCell});
        tagServices->cellTag=[](std::uint32_t)->MissionTagState*&{throw std::invalid_argument("Objective discovery has no Cell Tag");};
        tagServices->notifyExpired=[this](MissionTagState& subject,std::uint8_t removed){broadcastMissionTagExpiration(subject,removed,*expiration);};

        triggerDestruction=std::make_unique<MissionTriggerDestructionServices>(MissionTriggerDestructionServices{{registries[0].get(),registries[1].get(),registries[2].get()}});
        MissionTagPointerReferences pointerOwner{tag.view,tag.typePointer,tag.first,tag.destroyed,&tag.view};
        MissionExpiredTriggerReference expiredTrigger{&trigger->view,trigger->next};
        triggerDestruction->expire=[this,pointerOwner,expiredTrigger](MissionTagTrigger&,std::uint32_t removed) mutable {expireMissionTagPointerReferences(pointerOwner,expiredTrigger,removed,deferred);};
        triggerDestruction->destroyBase=[this](MissionTagTrigger&){triggerBase=true;};
        triggerDestruction->freeRecord=[this](MissionTagTrigger&){triggerFreed=true;};
        tagDestruction=std::make_unique<MissionTagDestructionServices>(MissionTagDestructionServices{deferred,{registries[1].get(),registries[2].get(),registries[3].get()},{},{},{},{},sessionActive});
        tagDestruction->expire=[this](MissionTagState& subject,std::uint32_t removed){broadcastMissionTagExpiration(subject,removed,*expiration);};
        tagDestruction->destroyBase=[this](MissionTagState&){tagBase=true;};
        tagDestruction->freeRecord=[this](MissionTagState&){tagFreed=true;};
        triggerRecord=bindMissionTriggerDestruction(trigger->view,*triggerDestruction);
        tagRecord=bindMissionTagDestruction(tag.view,*tagDestruction);
        cleanup=std::make_unique<MissionDeferredCleanupServices>(MissionDeferredCleanupServices{deferred});
        cleanup->resolve=[this](const void* identity)->MissionDeferredCleanupRecord&{
            if(identity==&trigger->view)return triggerRecord;if(identity==&tag.view)return tagRecord;
            throw std::invalid_argument("Foreign Boot Camp deferred mission record");
        };
    }
    bool discover(int actorKey) {
        if(!actionEffects)throw std::invalid_argument("Boot Camp objective action effects require recovery");
        if(triggerFreed||tagFreed)throw std::invalid_argument("Boot Camp objective lifetime already retired");
        auto& object=*structures.at(actorKey);if(object.tag!=&tag.view)throw std::invalid_argument("Boot Camp structure has no objective Tag");
        UnitDiscoveryWorld world;world.houses=houses;world.currentHouse=currentHouse;world.mode=0;world.loading=0;world.tagContext=0;
        activeObject=&object;
        world.tagEvent=[this](int context){
            if(!activeObject||context!=0)throw std::invalid_argument("Boot Camp discovery context differs");
            MissionTagOwner owner{activeObject->tag,activeObject};
            (void)raiseMissionTagEventWithExpiration(tag.view,{4,activeObject,std::uint32_t(context),0,nullptr},&owner,emptyCell,*tagServices,*expiration);
        };
        try {const bool result=discoverUnit(object.discovery,currentHouse,world);houses=std::move(world.houses);activeObject=nullptr;return result;}
        catch(...) {houses=std::move(world.houses);activeObject=nullptr;throw;}
    }
};

BootCampMissionWorld::BootCampMissionWorld(const MissionDefinition& mission,const Ini& source,const std::int32_t& frame):impl_(std::make_unique<Impl>(mission,source,frame)){}
BootCampMissionWorld::~BootCampMissionWorld()=default;
void BootCampMissionWorld::actionEffects(ActionEffects effects){impl_->actionEffects=std::move(effects);}
bool BootCampMissionWorld::discoverStructure(int actorKey){return impl_->discover(actorKey);}
void BootCampMissionWorld::drainDeferred(){drainMissionDeferredCleanup(*impl_->cleanup);}
BootCampMissionWorld::State BootCampMissionWorld::state()const{
    State out;out.tagInstances=impl_->tag.instances;out.deferred=impl_->deferredCount;out.triggerDestroyed=impl_->trigger->destroyed;
    out.tagFreed=impl_->tagFreed;out.triggerFreed=impl_->triggerFreed;
    out.taggedStructures=std::count_if(impl_->structures.begin(),impl_->structures.end(),[](const auto& item){return item.second->tag!=nullptr;});
    out.registryCounts=impl_->registryCount;return out;
}
}
