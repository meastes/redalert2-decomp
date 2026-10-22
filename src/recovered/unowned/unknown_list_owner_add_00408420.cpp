// void __fastcall unknown_list_owner_add(UnknownListOwner_00408420 *, UnknownListNode_00408420 *) -- 0x00408420
// Purpose: links a node into the owner's list (+0x08, through the
// __fastcall list insert 0x00407350), adds the node's size (+0x10) to the
// owner's total (+0x04) and records the owner in the node (+0x14).
// No direct callers. Types not identified.
// @ref ?unknown_list_insert_407350@@YIXPAUUnknownListHead_00408420@@PAUUnknownListNode_00408420@@@Z=00407350

struct UnknownListOwner_00408420;

struct UnknownListNode_00408420 {
    UnknownListNode_00408420 *next;      // +0x00
    UnknownListNode_00408420 *previous;  // +0x04
    int unknown_08[2];
    int size;                            // +0x10
    UnknownListOwner_00408420 *owner;    // +0x14
};

struct UnknownListHead_00408420 {
    UnknownListNode_00408420 *next;
    UnknownListNode_00408420 *previous;
};

void __fastcall unknown_list_insert_407350(UnknownListHead_00408420 *list, UnknownListNode_00408420 *node);

struct UnknownListOwner_00408420 {
    int unknown_00;
    int total;                           // +0x04
    UnknownListHead_00408420 list;       // +0x08
};

void __fastcall unknown_list_owner_add_00408420(UnknownListOwner_00408420 *owner, UnknownListNode_00408420 *node)
{
    unknown_list_insert_407350(&owner->list, node);
    owner->total += node->size;
    node->owner = owner;
}
