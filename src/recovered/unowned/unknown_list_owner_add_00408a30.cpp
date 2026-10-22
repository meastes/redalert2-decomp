// void __fastcall unknown_list_owner_add(UnknownListOwner_00408a30 *, UnknownListNode_00408a30 *) -- 0x00408A30
// Purpose: links a node into the owner's list (+0x04, through the
// __fastcall list insert 0x00407370), counts it (+0x00), adds its size
// (+0x1C) to the owner's total (+0x14), records the owner in the node
// (+0x30) and clears owner flag bit 1 (+0x10). No direct callers.
// @ref ?unknown_list_insert_407370@@YIXPAUUnknownListHead_00408a30@@PAUUnknownListNode_00408a30@@@Z=00407370

struct UnknownListOwner_00408a30;

struct UnknownListNode_00408a30 {
    UnknownListNode_00408a30 *next;      // +0x00
    UnknownListNode_00408a30 *previous;  // +0x04
    int unknown_08[5];
    int size;                            // +0x1C
    int unknown_20[4];
    UnknownListOwner_00408a30 *owner;    // +0x30
};

struct UnknownListHead_00408a30 {
    UnknownListNode_00408a30 *next;
    UnknownListNode_00408a30 *previous;
};

void __fastcall unknown_list_insert_407370(UnknownListHead_00408a30 *list, UnknownListNode_00408a30 *node);

struct UnknownListOwner_00408a30 {
    int count;                           // +0x00
    UnknownListHead_00408a30 list;       // +0x04
    int unknown_0c;
    unsigned int flags;                  // +0x10
    int total;                           // +0x14
};

void __fastcall unknown_list_owner_add_00408a30(UnknownListOwner_00408a30 *owner, UnknownListNode_00408a30 *node)
{
    unknown_list_insert_407370(&owner->list, node);
    owner->count++;
    owner->total += node->size;
    node->owner = owner;
    owner->flags &= ~2;
}
