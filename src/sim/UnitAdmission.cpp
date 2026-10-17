// SPDX-License-Identifier: GPL-3.0-or-later
#include "sim/UnitAdmission.hpp"
#include "sim/MovingUnitAdmission.hpp"
#include <algorithm>
#include <bit>
#include <stdexcept>
namespace ra2 {
namespace {
void event(UnitAdmissionWorld& w,char k,int id=0,int a=0,int b=0){if(w.trace)w.trace(k,id,a,b);}
int sub(int a,int b){return signed32(std::uint32_t(a)-std::uint32_t(b));}
int absolute(int n){return n<0?signed32(0u-std::uint32_t(n)):n;}
std::int16_t word(int n){return std::bit_cast<std::int16_t>(std::uint16_t(n));}
int lookup(TerrainCellPoint p,UnitAdmissionWorld& w){
    event(w,'L',p.x,p.y);const int index=int(p.y)*512+int(p.x);
    const int id=index>=0&&index<262144?w.gates.slots[std::size_t(index)]:-1;
    if(id!=-1){
        if(!w.cells.contains(id)||!w.gates.cells.contains(id))throw std::invalid_argument("Noncanonical admission slot");
        return id;
    }
    w.gates.cells.at(w.gates.fallbackCell).point=p;event(w,'F',p.x,p.y);
    return w.gates.fallbackCell;
}
int opposite(int direction){return int((std::uint32_t(direction)-4u)&7u);}
int neighbor(int target,int d,UnitAdmissionWorld& w){
    event(w,'N',target,d);if(std::uint32_t(d)>=8)return target;
    const auto p=w.gates.cells.at(target).point,offset=w.directions[std::size_t(d)];
    return lookup({word(int(p.x)+offset.x),word(int(p.y)+offset.y)},w);
}
int registry(int cell,UnitAdmissionWorld& w){
    const int index=w.cells.at(cell).registry;
    const int result=index>=0&&std::size_t(index)<w.registry.size()&&w.registry[std::size_t(index)]?index:-1;
    event(w,'r',cell,result);return result;
}
int kind(int id,UnitAdmissionWorld& w){const int k=w.gates.objects.at(id).kind;event(w,'K',id,k);return k;}
int mission(int id,UnitAdmissionWorld& w){event(w,'M',id);return unitDiscoveryMission(w.gates.objects.at(id).mission);}
bool house(int left,int right,UnitAdmissionWorld& w){
    event(w,'h',left,right);if(right==-1)return false;
    if(left==right)return true;
    const auto& l=w.gates.houses.at(left);const auto& r=w.gates.houses.at(right);
    if(l.index==r.index)return true;
    return r.index!=-1&&(l.allies&(std::uint32_t(1)<<(std::uint32_t(r.index)&31u)))!=0;
}
bool indexAlly(int left,int right,UnitAdmissionWorld& w){
    event(w,'i',left,right);const auto& l=w.gates.houses.at(left);
    if(l.index==right)return true;
    return right!=-1&&(l.allies&(std::uint32_t(1)<<(std::uint32_t(right)&31u)))!=0;
}
void type(int id,UnitAdmissionWorld& w){event(w,'T',id);event(w,'t',id);}
bool slot(int id,UnitAdmissionWorld& w){
    event(w,'w',id,0);event(w,'v',id,2);type(id,w);event(w,'p',id,0);
    return w.objects.at(id).weapon;
}
bool canFire(int id,UnitAdmissionWorld& w){
    event(w,'C',id);event(w,'s',id);type(id,w);event(w,'c',id);
    return slot(id,w);
}
bool ability(int id,UnitAdmissionWorld& w){
    event(w,'b',id,17);event(w,'v',id,1);event(w,'v',id,2);return false;
}
void validate(int mover,int target,int previous,const UnitAdmissionWorld& w,const UnitAdmissionMotionWorld* motion){
    if(w.gates.slots.size()!=262144||!w.cells.contains(w.gates.fallbackCell)||
       !w.cells.contains(target)||(previous!=-1&&!w.cells.contains(previous))||
       !w.objects.contains(mover)||w.gates.objects.at(mover).kind!=1||w.registry.size()>32768)
        throw std::invalid_argument("Unit admission map/actor outside domain");
    for(const auto& [id,c]:w.cells){
        if(!w.gates.cells.contains(id)||c.land<0||c.land>=12)
            throw std::invalid_argument("Unit admission Cell outside domain");
    }
    for(const auto& [id,a]:w.gates.objects){
        if((a.kind!=1&&a.kind!=6)||!w.objects.contains(id)||!w.gates.houses.contains(a.owner)||
           (a.next!=-1&&!w.gates.objects.contains(a.next))||
           (!motion&&id!=mover&&w.objects.at(id).target!=-1))
            throw std::invalid_argument("Unit admission resident outside stationary profile");
    }
    if(motion){
        if(!motion->data||!motion->squareRoot||motion->actors.size()!=w.gates.objects.size())
            throw std::invalid_argument("Moving admission requires explicit actor and numeric associations");
        for(const auto& [id,a]:w.gates.objects)
            if(a.kind!=1||!motion->actors.contains(id))
                throw std::invalid_argument("Moving admission requires ordinary Unit identities");
    }
}
}
int unitTerrainAdmission(int target,int direction,int& level,std::uint8_t& elevated,int previous,UnitAdmissionWorld& w){
    if(w.gates.slots.size()!=262144||!w.cells.contains(target)||!w.gates.cells.contains(target)||
       !w.cells.contains(w.gates.fallbackCell)||!w.gates.cells.contains(w.gates.fallbackCell)||
       (previous!=-1&&!w.cells.contains(previous)))
        throw std::invalid_argument("Unit terrain admission map outside domain");
    event(w,'H',target,direction,previous);
    if(previous==-1){
        const auto p=w.gates.cells.at(target).point,o=w.directions[std::size_t(opposite(direction))];
        previous=lookup({word(int(p.x)+o.x),word(int(p.y)+o.y)},w);
    }
    const auto& t=w.cells.at(target);const auto& p=w.cells.at(previous);
    const auto setLevel=[&](int n){level=n;event(w,'W',0,4,n);};
    if(direction==-1){if(level==-1&&(t.flags&0x100))setLevel(int(t.level)+4);return 0;}
    if(level==-1&&(p.flags&0x100)){
        setLevel(int(p.level)+4);if(!(t.flags&0x200))return 7;
    }
    const bool bridge=(p.flags&0x100)!=0;
    const int delta=sub(bridge?int(p.level):level,int(t.level));
    switch(absolute(delta)){
    case 0:
        if(!((t.flags&0x100)&&(t.flags&0x200)&&bridge)&&level!=-1&&level!=int(t.level))return 7;
        return 0;
    case 1:return (delta>0?t.ramp:p.ramp)?0:7;
    case 4:
        if(int(p.level)==int(t.level)-4&&(level!=int(t.level)||!bridge))return 7;
        if(int(t.level)==int(p.level)-4){
            if(!(t.flags&0x100)||!(t.flags&0x200))return 7;
            elevated=1;event(w,'W',1,1,1);
        }
        return 0;
    default:return 7;
    }
}
static int unitAdmission(int mover,int target,int direction,int level,int previous,std::uint8_t consult,UnitAdmissionWorld& w,const UnitAdmissionMotionWorld* motion){
    validate(mover,target,previous,w,motion);
    auto& a=w.objects.at(mover);const auto& actor=w.gates.objects.at(mover);const auto& t=w.cells.at(target);
    std::uint8_t elevated=std::uint8_t((t.flags&0x100)&&(level==-1||absolute(sub(level,t.level))>1));
    std::uint8_t occupation=std::uint8_t(t.occupation);bool bit5=(t.occupation&32)!=0;int owner=t.owner;
    int r=registry(target,w);
    if(direction==8){
        if(r!=-1){const auto p=w.registry[std::size_t(r)]->point;if(p.x||p.y)return 0;}
        return 7;
    }
    const auto blocked=[&](int id,int d){if(id==-1)return false;const int n=absolute(sub(d,w.registry[std::size_t(id)]->direction));return n>2&&n<6&&direction!=-1;};
    if(blocked(r,direction))return 7;
    const int reverse=opposite(direction);r=registry(neighbor(target,reverse,w),w);
    if(blocked(r,reverse))return 7;
    if(unitTerrainAdmission(target,direction,level,elevated,previous,w)==7)return 7;
    if(level!=-1&&(t.flags&0x100)&&level==int(t.level)+4){occupation=std::uint8_t(t.elevatedOccupation);bit5=(t.elevatedOccupation&32)!=0;owner=t.elevatedOwner;}
    event(w,'l',mover,consult);if(consult)event(w,'d',mover); // Actual Drive +1C returns zero.
    int result=0;
    int resident=elevated?t.elevatedHead:w.gates.cells.at(target).head;
    std::size_t visits=0;
    while(resident!=-1){
        if(++visits>w.gates.objects.size())throw std::invalid_argument("Cyclic admission resident list");
        const auto& obj=w.gates.objects.at(resident);const auto& other=w.objects.at(resident);
        if(resident==mover){bit5=false;occupation&=0xdf;resident=obj.next;continue;}
        event(w,'P',mover,(other.flags&1)?resident:-1); // Actual empty passenger vector.
        if(kind(resident,w)==6&&obj.gate){
            if(!movementGateTraversable(resident,w.gates)){
                if(house(obj.owner,actor.owner,w))result=std::max(result,3);
                else{if(!canFire(mover,w))return 7;result=std::max(result,5);}
            }
            resident=obj.next;continue;
        }
        if(mission(mover,w)==7&&resident==a.target&&kind(resident,w)==1)return 0;
        if(mission(mover,w)==11&&a.destination==resident)return 7;
        bool active=false;
        if(other.flags&4){
            if(motion){
                const auto& moving=motion->actors.at(resident);
                active=other.target!=-1;
                if(!active){event(w,'f',resident);active=moving.body.rotating(w.gates.tick);}
                if(!active){event(w,'m',resident);active=admission_detail::isMoving(moving);}
            }else{event(w,'f',resident);event(w,'m',resident);} // Legacy settled Facing/Drive.
        }
        if(movementGateAllied(actor.owner,resident,w.gates)){
            if(active){
                if(const auto exit=admission_detail::movingResident(mover,resident,result,w,*motion))return *exit;
                resident=obj.next;continue;
            }
            if(kind(resident,w)==6)return 7;result=std::max(result,6);
        }else{
            event(w,'X',resident);(void)kind(resident,w); // Actual cast returns self for kinds1/6.
            if(other.state1b8==2)result=std::max(result,1);
            else{
                if(a.crusher||ability(mover,w)){
                    event(w,'t',resident);
                    if(other.crushable){
                        (void)movementGateAllied(actor.owner,resident,w.gates);
                        throw std::invalid_argument("Crushing resident branch requires occupied-Unit join");
                    }
                }
                if(!slot(mover,w)&&!a.train)return 7;
                if(kind(resident,w)==6&&other.building1350)return 7;
                result=std::max(result,5);
            }
        }
        resident=obj.next;
    }
    const auto bits=w.speedBits[std::size_t(t.land)]&0x7fffffff;
    if(!elevated&&(bits==0||bits>0x7f800000))return 7; // x87 zero or unordered comparison.
    if(result)return result;
    if(!(occupation&0x3f))return 0;
    if(bit5)return 2;
    if(owner!=-1&&indexAlly(actor.owner,owner,w))return 2;
    if(a.crusher||ability(mover,w))return 0;
    if(a.train)return 5;
    if(!slot(mover,w))return 7;
    (void)slot(mover,w);
    return a.projectile275?5:7;
}
int ordinaryUnitAdmission(int mover,int target,int direction,int level,int previous,std::uint8_t consult,UnitAdmissionWorld& w){
    return unitAdmission(mover,target,direction,level,previous,consult,w,nullptr);
}
int movingUnitAdmission(int mover,int target,int direction,int level,int previous,std::uint8_t consult,UnitAdmissionWorld& w,const UnitAdmissionMotionWorld& motion){
    return unitAdmission(mover,target,direction,level,previous,consult,w,&motion);
}
}
