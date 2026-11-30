# VC6 matching notes

Practical rules learned while matching readable source against the original
with `diff_candidate.py`. Each was confirmed by a byte-exact result; they are
starting points for the next class, not guarantees.

## Types

- Westwood flags such as `opened` are `int`, not `bool` (`mov dword ptr` vs
  `mov byte ptr` stores). Class members that are flags are `bool`.
- A predicate whose callers test `al` returns `bool` (`Is_Open`,
  `Is_Available`); one whose callers test `eax` returns `int`.
- Stack bytes in `ret N` fix the parameter list; doubles and 64-bit values
  take 8 bytes.

## Expressions and statement order

- `x = c ? a : b` evaluates `a` first, then compares and conditionally loads
  `b`. Pick the operand order that reproduces the original's first load:
  `size >= room ? room : size` gives `mov edi, room; cmp size, room; jge`.
- Comparison operand order follows the source (`a > b` vs `b < a`).
- Assignment order is kept: `buffer += n; size -= n;` and the reverse
  compile differently. So does declaration-with-initializer order of locals.
- A value returned from two branches that ends in one register is often a
  parameter reused as the result (`size = total; ... return size;`).

## Control flow

- `if (c) { A } else { B }` lays out A first. When the original jumps far
  for the common case, the source tested the opposite condition first
  (`if (UseBuffer) { ... } return RawFileClass::Seek(...)`).
- A loop whose condition contains a ternary (directly or through an inline
  helper) is rotated: VC6 copies the condition to the bottom. An original that
  re-evaluates such a condition at the top with a `jmp` back was
  `while (true) { if (!cond) break; ... }`; `for`, `while (cond)` and
  `for (;; i++)` with an if-break all rotate (SidebarClass::Draw_It 0x0067CF80
  with the inline ternary StripClass::Max_Visible_Rows; the out-of-line
  0x006820A0 is an if/else).
- Two branch blocks ending in the same virtual call, with its vptr temporary in
  the same register where the eax/edx source-order rotation would alternate,
  were one shared trailing statement that VC6 tail-duplicated into each branch,
  not two calls (AircraftClass Enter 0x004193D0).

## Inlining and translation units

- Two out-of-line functions with identical bodies called from one inline
  expansion (or from the two element loops of one template) are two levels of
  one constructor chain: a wrapper and the constructor it forwards to
  (`D(x, y, z) : Base(x, y, z) {}`). Call sites that read the returned `this`
  to copy a temporary call the inner constructor directly; an inline-expanded
  constructor leaves an inner call whose result is ignored.
- In DynamicVectorClass<T>::Resize the placement `new (array) T[n]` loop
  expands one constructor level more than the heap `new T[n]` loop, whatever
  their source order. A one-level element constructor is called by the heap
  loop and expanded by the placement loop (ZoneConnectionClass 0x0056B330); a
  two-level chain gives an outer call in the heap loop and an inner call in the
  placement loop (WaypointClass 0x007256C0: 0x00434820, then 0x0041B630).
  VectorClass<T>::Resize compiled alone (0x007254F0) expands both levels.

- `/Ob2` inlines across functions of one translation unit, including
  functions defined later in it (`RawFileClass::Close` into `Is_Available`)
  and `inline` helpers with no out-of-line copy (`Raw_Seek`). Accept a class's
  methods as one plan so they compile as one unit, in address order.
- A qualified call (`RawFileClass::Open(...)`) is a direct, devirtualized
  call; an unqualified call on `this` stays virtual.
- An inlined base-class accessor (`RawFileClass::Is_Open` inside a derived
  method) appears as a direct member test; write the member test when the
  accessor has a separate accepted copy.
- A compiler-generated function (scalar deleting destructor) is emitted in
  every object file that needs the vtable; the linker kept the first copy.
  When the kept copy calls the destructor instead of inlining it, it came from
  another file; `#pragma auto_inline(off)` around the destructor reproduces
  it in the class's own unit (Straw, Pipe).
- Whether `/Ob2` expands a function defined later in the unit varies: it
  does in wwmous.cpp and MPMath (`mp_quo_digit`), but XSurface's 7-argument
  `Copy_From` (into 0x774F00) and DSurface's `Restore_Check` (into Lock and
  Unlock) only expand when declared `inline`. Marking a function `inline`
  can also suppress an out-of-line copy the original kept (wwmous.cpp
  `Unblock_Mouse`); an explicit trailing `return;` kept `Calc_Confining_Rect`
  from being expanded into the constructor.
  Found in the rebuild (lanes R15, R33): no rebuild case was decided by
  definition order. wonline's Set_Match_State 0x759DF0, an ordinary external
  definition, is expanded into SetPlayerAccepted, WOL_Wait_Callback and
  Start_Game_Now, which lie before it in address order; moving map.cpp's
  Get_Cell_Zone_Index and Get_Cell_Subzone_Index to the end of the file did
  not stop their expansion into Collapse_Cliff 0x562F50. Where a later
  definition stays a call, check the caller's inline budget and the callee's
  size against the auto-inline cap (Inline252) before its position.
- Found in the rebuild (lane R17): a file-`static` function is expanded into
  its caller where the original calls it out of line (reinf `_Create_Group`
  0x639DA0 into Do_Reinforcements); the same text non-static (main's form)
  stays a call and is exact. A called out-of-line copy of a one-caller helper
  is evidence that the original definition was external.
- Found in the rebuild (lane R20): declaring an explicit specialization of a
  class template member does not stop VC6 expanding the generic in-class
  definition at the call sites in that unit (BlitTransLucent50<unsigned short>
  ::BlitForward 0x487080, whose image copy is inline assembly); declare the
  member in the class and keep the generic body out of class.
- An uncalled out-of-line copy whose body other rows of the same unit expand comes from one ordinary (non-`inline`) external definition: /Ob2 auto-inlines it at its call sites, including callers defined earlier in the unit, and still emits its body at its place in definition order (the link keeps unreferenced code). Do not write an inline twin plus an out-of-line copy. Found in the rebuild (lane R33): wonline Set_Match_State 0x759DF0, Reset_Wait_Events 0x752930, Is_Tournament_Session and Select_WDT_Location lost their inline twins this way with no row lost, and the same mechanism is the likely explanation of main's uncalled byte-identical copies (DECISIONS "An uncalled out-of-line copy in the image whose body earlier rows expand"). It is the same rule as Loco54's never-called helpers in "Out-of-line helpers and global timers".
- Inline header members are emitted at the end of the unit; non-virtual
  accessors the original emits mid-unit were defined in the .cpp.
- `/Ob2` gives each caller one cumulative inline budget. The budget is
  max(floor, k x the caller's own size): plain statements, init-list entries
  and out-of-line calls in the caller all raise it. With 60 equal callees,
  24 + 0.73 per extra arithmetic statement are inlined; a simple store adds
  about 0.27 and an out-of-line call about 0.18. Small functions sit at the
  floor, so their own size does not matter. Later statements count as much as
  earlier ones (the size is the whole function's). Each site inlines when its
  cost still fits; it is not "stop at the first miss".
- **Depth-first, and a nested site pays for the sites still waiting above
  it** (Study152; replaces Inline17's "direct sites first"). VC6 decides call
  sites in source order; when it expands one it decides the sites inside that
  body next, before the caller's later sites. A direct site (depth 1) inlines
  when `cost <= remaining budget`. A site at depth d >= 2 inlines only when
  `cost * (1 + W) <= remaining budget`, where W counts the inline-candidate
  sites not yet decided in the enclosing bodies: a later direct site counts
  d-1 times, a later site in the parent body d-2 times, later siblings in the
  same body 0. Empty inline calls and inline calls that will be rejected as
  too large count in W; out-of-line, virtual and over-the-cap non-inline calls
  do not. Only accepted sites consume their cost, and free callees (Study37:
  at most two plain stores or one call) cost 0. So an empty call before the
  nested sites changes nothing (`E(); B();` = `B();`), one after takes the full
  penalty (`B(); E();`), and a large nested callee (a template constructor,
  Intersect) is pushed out by one or two later inline calls while a small one
  is not. Lab: `build/class-work/Study152/lab/` (a 3/6/12/24-store callee loses
  about its own cost per pending empty call; depth 3 pays 2x, depth 4 3x).
  Examples: WorldDominationTour::Map ctor 0x729330 (exact only with three
  member objects with inline constructors after Territories, which push the
  VectorClass<rc_ptr<Territory>> ctor 0x72BB10 out while Palettes' small
  vector ctor, decided last, stays inline); a DynamicVectorClass member's
  VectorClass base constructor, a helper's own callees, ToolTip() inside an
  inlined Tab helper. Examples:
  - FootClass ctor 0x4C2930 is byte-exact with one extra empty direct inline
    call anywhere in the body, at the start or after the two Adds (no natural
    source found yet). The same draft also has to drop `unknown_424(0)`.
  - A helper that wraps a call turns that call into a nested site. This is
    why MouseClass Load's `New_Cell_Table()` keeps the template ctor out of
    line. The helper works the same whether it is defined before or after the
    caller; VC6 does not "compile it first".
  - Swizzle_Pointer wrappers are direct sites. They spend budget that the
    nested sites would otherwise get.
- What costs budget: any direct call to an inline function, including an
  empty one; an empty constructor or destructor of a *local* object; a
  member constructor that has code. Empty *member* constructors (`Cell()
  {}`, `E() {}`, `~E() {}` members) cost nothing. A local with an empty
  destructor costs about as much as an empty call. A member array of a class
  with an empty constructor (`Point2D InlinePoints[6]`) is expensive: once
  the budget runs out, it becomes a `??_H` vector-constructor-iterator call
  that no original has.
- Individual size cap: a non-template function without `inline` is
  auto-inlined only while it is small: about 5 "statement + if" pairs in the
  lab. Writing `inline`, defining the function in its class, or making it any
  template member (in-class, out-of-class, with or without `inline`) lifts
  the cap to about 60-120 pairs. Spelling does not change the per-site cost.
  The definition's position (before or after the caller) changes neither the
  cap nor the cost. The earlier "a later-defined function only expands when
  declared inline" cases are this size cap.
- `#pragma inline_depth(1)` stops every nested expansion: FrameTimerClass
  `operator long` and VectorClass::Length become calls. It cannot explain a
  unit in which some nested sites inline.
  (Lab and the status of the open cases: `build/class-work/Inline17/`.)
- RA2's object `Load` functions fix
  up each pointer through an inline wrapper,
  `template<class T> inline HRESULT Swizzle_Pointer(T *&p) { return
  SwizzleManager.Swizzle((void **)&p); }`, one expansion per pointer; that
  pushes `IndexClass::Search_For_Node`/`Increase_Table_Size` out of line in
  Load while the constructor still inlines them (UnitClass::Load 47 → 98).
  The number of extra sites needed differs per Load (TerrainClass needs
  exactly one more, through an inline `Add_Object_Index` wrapper over
  `Add_Index`; FactoryClass needed only the swizzle wrapper). Empty member
  constructors do not count. Register choice is separate: a trailing real use
  of `this` changes which register holds it, empty inline calls do not.
- A bit read into a dead argument's stack slot (`mov dl,[esi+0x14]; and dl,1;
  mov [esp+arg],dl`) instead of `test byte ptr [esi+0x14],1` comes from a
  `bool` local declared *before* the condition and assigned inside it
  (`bool active; if (p) active = p->bit; if (!p || !active ...)`); a `bool`
  initialized inside a block does not reproduce it (AircraftClass slot 101).
  When the bit belongs to a member pointer, copy the pointer into a local
  first, inside the enclosing test (InfantryClass slot 219).
- Stack-slot assignment follows scope nesting, not declaration order:
  BuildingClass::Load only matches with its body inside `if
  (SUCCEEDED(result)) { int count; ... } return result;`.
- Access members through the real class, not a cast view of another type
  (`House_View(House)->...`): the extra cast changes register allocation.
- Call arguments are evaluated right to left; an inline helper's argument
  order decides which expression is computed first.
- A `bool` comparison result returned with a bare `setcc al` comes from
  `return x <= 0 ? true : false;`; the branchless "object if it is a
  building, else null" (`sub; neg; sbb; not; and`) from an early null return
  followed by a ternary (SidebarClass StripClass sort and filters).
- In an additive chain a ternary operand is evaluated first; a local assigned
  by `if/else` keeps the source order. SidebarClass's strip row count only
  matches as `int extra; if (flag) extra = 26; else extra = 18; return (y +
  height - top - extra - 7) / 50;` (13 functions fell to this one rule).
- With a local object that has a destructor (a COM smart pointer), the
  budget pressure that pushes its helper expansions out of line comes only
  from direct inline calls made while that object is alive, a second named
  local with a destructor (even an empty one), or an extra `return` path in
  its scope. Plain calls, temporaries, calls nested inside other inline
  functions and inline calls made before the object exists do not count. One
  or two extra sites push one expansion out of line, three or four push two
  (micro-tests in build/class-work/ComPtr/w/micro). The kind of pressure
  decides which expansion goes first: a second named local with a destructor
  pushes out a query's failure-path release, while extra inline calls, extra
  returns and dead comparisons push out the success path. The locomotor Saves
  behave as if one such local exists, InfantryClass slot 288 as if two do;
  no natural source for them is known yet (open).
- Under `__fastcall` a `float` parameter is never passed in a register, so
  the next integer parameter takes `edx`; with right-to-left evaluation the
  `mov edx, imm` then lands between the stack pushes. The sound call 0x713DB0
  is `void __fastcall (int sound, float volume, int priority, void *object)`;
  declaring the int before the float moves `mov edx` after both pushes.
- A two-dimensional table indexed as `table[row][col]` (`[][4]`) gives
  `lea eax,[edx+ecx*4]; mov eax,[eax*4+base]`; a flattened index gives a shift.
- `test` then `jbe` comes from an unsigned `> 0` test, not `!= 0`.
- A `__fastcall` argument passed through untouched keeps the original's `ecx`;
  many seeds miss that parameter entirely.
- `return value += v;` with a `float` return gives `fst` instead of `fstp`.
- A by-reference argument whose temporary is stored *after* `push &temp`
  comes from an rvalue argument (`List.ID(this)` inside a member, `&*node`);
  a named local or a plain parameter stores the temporary before the push.
- The order of the terms in a packed-pixel expression sets the order of the
  channel loads; try all six permutations when a pixel build misses.
- A function out of line at every call site in its unit but compiled in that
  unit is an ordinary non-`inline` function at its own address position; VC6
  still inlines it where its budget allows. `#pragma auto_inline(off)` is only
  for a function the original never inlines anywhere in the unit.
- Keep a local copy of a pointer passed by reference to a call
  (`T *pointer = item; list.Delete(pointer); delete item;`) to keep `item` in
  a callee-saved register across the call.
- 64-bit values stored as two halves (`unsigned __int64` local) reproduce the
  original's split store order; a tail `jmp` into a `this`-taking callee needs
  the callee declared `__fastcall` rather than as a member.
- A counter the original reloads around an increment (load, inc, store, and
  sometimes a reload after a test) is `volatile`.
- `return field = -1;` gives `or eax,-1` then the store.
- Evaluate a lookup into a local before a multi-argument `__fastcall` call,
  or it is evaluated after the stack arguments are pushed.
- Copy-initialize from an explicit temporary (`CellStruct spot =
  CellStruct(...)`) to get the original's build-a-temporary-then-copy
  pattern; direct construction or member assignment does not.
- Split chained constant multiplications (`x *= a; x *= b;`) to keep two
  `fmul`s; one expression folds the constants.
- An init-style function starting with `mov eax,ecx` is a constructor that
  returns `this`; `while (index--)` gives `mov esi,eax; dec esi; test eax`.
- Small functions defined *later* in the unit are still expanded inline
  (XSurface Copy_From, RadSiteClass::AI → Update_Light, Matrix3D Translate).
  Splitting a body into later-defined helpers keeps both the inline
  expansions and the out-of-line copies.
- Switch statements place their jump table and byte index table directly
  after the code; accept such a function with a plan `body_bytes` covering
  code and tables.
- Some out-of-line functions are never called (inlined everywhere): they have
  no entry references and are accepted with alignment-bounded entry evidence.

- A small helper written as an inline function and the same helper written as
  a `#define` macro compile differently: SHA's rotate only matches as an
  inline function.
- Pass-by-value structs change argument passing: RLE_Blit only matches when
  its last parameter is an 8-byte struct with a constructor (`BlitPair`), not
  two ints, an `__int64` or a 12-byte struct.
- A template member that the original implements in hand-written assembly is
  still instantiated generically by VC6 even when the specialization is only
  declared; the generic COMDAT is recorded as kept elsewhere (bound to the
  assembly entry).
- String literals are verified against the original bytes at their bound
  address; a literal whose text differs is refused even when the code matches
  (`"?:"`, not `"CD"`, in CDFileClass::Set_Search_Drives).

## Classes and virtual tables

- Overloaded virtual functions share the vtable position of the first
  overload, in reverse declaration order: declare each overload set
  last-slot-first (Surface).
- A class with an implicit destructor does not store its own vptr in the
  scalar deleting destructor; a user-declared empty `~Class() {}` does
  (BSurface).
- Westwood nests per-class control enums (`LCWPipe::CompControl`); the nesting
  is visible in constructor manglings.
- `memset` is an intrinsic (`rep stosd`) only when declared and listed in
  `#pragma intrinsic` (`shared/crt_string.hpp`, `shared/crt_memory.hpp`).

## Libraries and imports

- Win32 calls go through `__declspec(dllimport)` (`shared/win32_api.hpp`).
- `strcmp` is an intrinsic at `/O2` (expanded inline); `memmove` is a call.
- `operator new`, `operator delete`, `_strdup`, `free` and `memmove` are bound
  through `manifests/symbols.json`.

## Register allocation

Derived from controlled experiments with the real compiler (Regalloc27,
2026-10-27; lab tools in the ignored build/class-work/Regalloc27/).

- VC6 colours def-use webs (not source variables) greedily by priority; each
  takes the first of esi, edi, ebx, ebp not held by an interfering web already
  coloured, else a stack slot (reloaded into eax at each use inside a loop).
  Values not live across a call use eax/ecx/edx. Reusing a variable for
  disjoint values gives separate webs; a dead store is dropped.
- Priority is the reference count: a def or use is 1, `x += y` / `++x` is 1 in
  total, a use inside an if is about 0.5 (nested ifs do not compound), a use
  inside a loop about 1.4 (depth 1), 2.5 (depth 2), 5 (depth 3), minus a
  live-through penalty (see "Register priority is references minus live-through
  pressure" below, Scout1212). The instruction length of the range does not count.
- Ties go to the web spanning fewer basic blocks, then to the one *assigned*
  first. Declaration order and scope nesting alone change nothing; reordering
  independent initialisations does.
- Parameters are live from their first use, not from entry; `this` is defined
  at entry (`mov esi, ecx`) and wins ties. Copying a parameter into a local at
  entry moves its start earlier.
- `char`/`bool` locals live across calls can only use ebx (bl); a second one
  goes to the stack even with esi/edi free. `short` can use any register.
- A copy whose source dies is coalesced with it and their counts add
  (`for (int c = x; ...)` versus looping on `x` changes coalescing). A loop
  index unused in the body becomes a low-priority countdown temporary.
- Constant 0 is cached in a register only if an already-saved callee-saved
  register is free (it never causes a new push); its range runs to the last 0
  it could serve, including byte compares, so it can push a pointer out of ebx.
- A global esi/edi permutation means two long webs are tied or near-tied; a
  statement reorder that changes coalescing can flip all of it.
- Legitimate knobs: order of independent initialisations, a separate copy
  variable versus the variable itself, reading a field into a local once versus
  re-reading, conditional versus unconditional uses, char/bool versus int.
  Dummy uses, volatile, `register`, dead code and allocation-only casts are
  steering and are refused.

## Call-argument scheduling

Derived from controlled experiments with the real compiler (Sched29, 2026-10-27; lab in
the ignored build/class-work/Sched29/).

- Without scheduling (/G6) VC6 pushes arguments right to left, computes each address
  (`lea eax, local`) just before its push and loads ecx (this) last. /G5 moves an address
  `lea` up by one push to pair it and hoists argument memory loads; /G3, /G4, /GB and no
  /G schedule identically.
- In a `__fastcall` function (free or static member), after a callee-pops call (thiscall,
  virtual, stdcall or fastcall, even without arguments) the next call's register setups
  (`lea ecx, object`, `lea eax, &local`, `mov ecx/edx, imm`) come before all of its pushes:
  `call; lea ecx, file; push "ART.INI"; call ctor`; `lea eax, file; mov ecx, ArtINI;
  push 0; push 0; push eax`; `mov edx, flag; lea ecx, result; push getter; call Create`.
  Other callers push first. An `add esp` after a cdecl call has the same effect in every
  caller; a cdecl call without arguments does not. The convention of the function being
  compiled decides, not the callee's or an inlined function's.
- So a register-first setup in a free or static function without parameters (whose call
  sites cannot show the convention) is evidence that it is `__fastcall` (Read_Art_INI,
  Coop_Camp_Unique_ID, 0x6525F0, Conflict::Init_Options).
- A temporary built by an out-of-line constructor and passed to a `T const &` parameter is
  pushed as the constructor's return value (`push eax`) when the source casts explicitly
  (`Add(T(x))`) and as a fresh `lea` of the temporary when the conversion is implicit
  (`Add(x)`). The implicit form also enlarges the caller (more inline budget).
- Independent global stores are sunk towards the next call (between `mov ecx` and `call`);
  their source position before a call does not show in the order.

## Free and charged inline callees, block placement (Study37)

- Free and charged callees (Study37). A callee whose body is at most two plain stores, or a
  single call statement whose result is unused, is expanded at every site and costs no
  budget (it goes out of line only at the caller's absolute size cap). Anything larger is
  charged its whole size, not the excess: one more node (a discarded read, a discarded
  returned reference such as `{ Set(x, y); }` with `Cell &Set`) turns a free two-store
  constructor into one that runs out after 78% of a table. Three stores (CoordStruct, Rect)
  are always charged. An original out-of-line call to a tiny constructor means the original
  constructor was charged (Cell 0x0042AD30: Map tables 288/369, 241/309, 8/40, 7/42, and
  DynamicVectorClass<ZoneConnectionClass>::Resize 0x0056B330 calling it for To).
- The budget is proportional to the caller's size (a fixed fraction of equal sites inlines for
  any table length) up to an absolute cap past which the inlined count falls as the caller
  grows. A callee's cost is its own unexpanded IL; nested sites are decided depth-first and
  pay for the sites still pending above them (Study152, above), except free callees, which always expand.
- A dynamic initializer is `_$E(n+1): jmp _$E(n)` for large objects; small ones are expanded
  into the .CRT$XCU entry itself, which makes their constructor calls depth-2 sites with only
  the entry's floor budget (Map 0x0055B520: 8 of 40 constructions inline).
- Commutative operand order (an addition's operands, two virtual calls in an inlined
  `a * f() + b * g()`) and some schedules are tie-breaks that move when an earlier inline
  expansion in the same function creates more or fewer temporaries (a nested call's
  parameters). A shared inline-header change can therefore alter accepted functions that
  never use the changed path; check it with a whole-tree compile (Study37 w/impact.py).
- In an additive chain every if/else spelling of a conditional term gives the same canonical
  order `(a - c) - extra`; a ternary gives `(a - extra) - c`, and a ternary in a `for`
  condition makes VC6 rotate the loop (condition copied to the bottom).


- An early return guarded by one test stays inline (`jne cont; epilogue`); one guarded by a
  short-circuit chain (`if (p == 0 || !p->flag) return x;`) is laid out after the following
  code. The original's single inline return block reached by both tests (`test p; je R;
  ...; jne cont; R: epilogue`) comes from evaluating the condition into a bool first:
  `bool ok = p != 0 && p->flag; if (!ok) return x;` or `ok = false; if (p) ok = p->flag;
  if (!ok) return x;` (jump threading). TechnoClass 0x6D4180, slot 175 0x6C15D0.
- `return 0` right after a `test eax,eax` branch reuses eax instead of `xor eax,eax` unless the
  return block is shared: identical return blocks are tail-merged, and the shared copy keeps
  the xor.

## Stack frame layout (Study42)

Derived from controlled experiments with the real compiler (Study42, 2026-10-27; lab in
the ignored build/class-work/Study42/, `f.sh` prints a function's frame map).

- Frame variables (address-taken locals, objects, temporaries, spilled webs) are sorted by
  size ascending, then by the number of instructions referencing them in the final code (a
  loop does not weigh more), then (usually, not always) by whose last reference comes
  first. Each takes the first
  compatible slot: dead argument slots in the order the arguments died (objects of at most
  4 bytes; an 8-byte object only a dead double argument), then existing local slots newest
  first, else a new slot. 1-byte objects never share a local slot with wider ones. Local
  slots are laid out from the top of the frame down in reverse creation order; the frame
  is rounded to 4 with the padding at the bottom.
- An argument slot dies at its last read (a load into a register frees it; a copy
  `int t = a;` is forwarded to its use); a never-read argument's slot is never reused.
  No argument slot is reused at all when the local frame would be 112 bytes or more
  (corpus: 161 such functions, none reuses one).
- A variable whose address reaches a real call is live from the first call in its block (a
  temporary: in its statement) to the last one; every call counts as a use and a
  definition. So `g(a); g(b); int x, y; use2(&x, &y);` reuses only a's slot (b is read
  after the function's first call) while `g(a); g(b); { int x, y; ... }` reuses both.
  Other frame variables use exact liveness.
- Empty-class temporaries (`NoInitClass()`) are 1 byte: they are placed first and take the
  first-dead argument slot. HouseClass::Load matches only with BuildingClass::Load's
  `if (SUCCEEDED(result)) { int count; new (this) HouseClass(NoInitClass()); ... } return
  result;`: count's block then contains the temporary and count takes the stream slot.
- Fix a frame-only miss with block placement of declarations, statement boundaries and
  statement order (which argument dies first, which variable is referenced last), not with
  dummy references.
- Open: an original slot that is allocated but never referenced (0x712300's top slot;
  MapSizeGameOption::Describe leaving the dead territory slot unused and putting its
  operator+ temporary in a new slot) is a variable that existed at layout time and lost its
  references afterwards; no source form found yet.

## Block-wide scheduler state (Big49)

  placement miss late in a long block (a `mov ecx, reg` before or after the pushes, an `fstp`
  around them) can come from earlier statements whose code already matches. A value passed
  through a named local (`double v = x * 0.01; f(v);`) emits the same code as the inline
  argument but shifts that state; try locals for a run of similar statements (Write_Basic
  0x6625B0: all twelve [Lighting] values). Dummy statements that move it are steering.


## Named locals and the inline budget (Big49)

- Named locals count in the caller's inline budget though they emit nothing:
  `int value = ini.Get_Int(...); Field = value;` and `Field = ini.Get_Int(...);` compile to the
  same statement, but the first enlarges the caller. When a long reader (RulesClass::AI,
  Combat_Damage) inlines slightly fewer helpers than the original, put one kind of read
  (ints and leptons there) through locals; the band is narrow, so try per-kind sets, not
  arbitrary subsets. Apply one rule per function (every read of a kind), never individual
  statements picked to hit a count (owner ruling 2026-10-27, landed 5ccf5f93).
- VC6 numbers a unit's header-static initializers (`_$E`n) in order of first inclusion,
  so include order inside a unit with header statics is part of the match.

## Macro clamps and member accessors (Big51)

- VC6 compiles a parenthesized member `(x)` in a ternary differently from bare `x`: `x = (x) < c ?
  (x) : c` keeps a copy of the stored value (`fld st(0); fcomp`) and a `je/jmp` pair over the false arm,
  where `x = x < c ? x : c` gives `fcom` and an inverted branch. Westwood clamps are macros
  (`#define Min(a, b) ((a) < (b) ? (a) : (b))`); write them as the macro (Read_Basic 0x00661980,
  RulesClass::General DropPodAngle).
- An accessor that stands in for a member (`T &List() { return *(T *)((char *)this + 0x2270); }`) is
  a direct inline site at every use and spends the caller's budget; the original had a member. Declare
  container members with their real types (shared/vector_class_decl.hpp, shared/type_list_decl.hpp
  give the class declarations without the member definitions) (UnknownIDSource::Read_Basic).

## Switch layout and cross-jumping (Study50)

Derived from controlled experiments with the real compiler (Study50, 2026-10-27; lab in the
ignored build/class-work/Study50/, `lay.py` prints a listing's block layout with the cases
reaching each block).

- Dispatch: up to 3 case labels compile to an ascending compare chain (`dec eax; je`,
  `sub eax, delta; je`) with the default inline after it and the case blocks in descending value
  order whatever the source order. From 4 labels a jump table; it is two-level (byte index table
  plus target table) exactly when 3R > 4n + 12 (R = value range, n = case labels without
  default). Very sparse switches split at the median value. The target table of a two-level
  switch lists targets by smallest case value, default last.
- Jump-table case blocks follow source order; the default block goes after all of them wherever
  it stands; the code after the switch follows the last case (in source order) that breaks to it,
  and cases that return come after it. Partial common tails (`add esp, 4`, `call f`) are sunk into
  the block that falls into the join.
- Identical blocks (identical final code: a different scratch register prevents it, and scratch
  registers rotate after a block with fewer temporaries) are merged into one copy; the copy
  entered by fall-through stays (the first case after a dispatch counts as entered by
  fall-through); otherwise the later copy stays within one switch, and across two switches the
  later copy stays only when the block's tail matches the tail of the block that falls into the
  exit (else the earlier copy stays). Runs of identical consecutive blocks move together. The
  surviving block keeps the deleted copy's label.
- Which identical return a duplicate merges into depends on the other paths: TechnoClass slot
  175 0x6C15D0 sends case 6's `return -1` to the guard's return only with
  `case 0: if (c) return -1; return 0;` (with `break` to the shared `return 0` it joins case 0's).
- Two tests of the same values fold when they read the same variables (`if (s == 3 && t == 1)
  return; if (s != 1 ...)` loses `cmp t, 1`); through inline accessors (`Map.Closing() ||
  !Map.Active()`) both compares stay and the known constant is reused as a register
  (`cmp ecx, eax`). Rereading members folds too and leaves a dead load. (RTacticalClass::Action
  0x62FE30 with RadarClass 0x6331C0 and 0x633110 inline.)
- `d = d - limit + 1` becomes `mov r, 1; sub r, limit; add d, r` in every spelling; recomputing
  from the operands (`d = x - y - limit + 1` after `d = x - y`) gives `sub d, limit; inc d`. A
  named sum (`d = x + y; if (d > h) d -= h;`) gives `add; cmp; sub`; the recomputed
  `if (x + y > h) d = x + y - h;` can become `lea t, [y + x]; ...; sub y, h; add y, x`.
- Commutative operand order (which register an `add` writes) is a function-wide tie-break that
  unrelated temporaries move (0x62FE30's step-4 sum flips only when the slot-48
  `CoordStruct(cell.X * 256 + 128, ...)` temporary is removed); spelling, casts and local copies
  do not change it.
- A virtual call on a member of a named global object (`Map.List.Clear()`) is bound statically and
  inlined; through `this` or a reference it stays virtual. An original virtual call on a global's member
  comes from an inline member of the owner (`Map.Clear_Cells()` with `{ List.Clear(); }`), which also
  spends the caller's budget like the original (Read_Scenario_INI 0x0065EB40) (Big51).
- A no-argument function's convention shows only in its callers: in a `__fastcall` caller, the call
  after it loads ecx before the pushes only if it is callee-pops (`__fastcall`/thiscall) (Big51 ren2).
- Assignment through an inline `operator=(char const *)` evaluates the destination first; the original's
  temporary-first order comes from `x = FixedString<21>("...")`. Parallel arrays indexed from one base
  pointer (`[ebx-0x20]`, `[ebx]`, `[ebx+0x20]`) are members of one object (Assign_Houses 0x0065FBB0) (Big51).

## Small observations (Near48)

- A call that leaves ECX holding the caller's `this` (no `mov ecx` before it) is a free function, not a
  member: a stale ECX is not an argument (0x0051FC50).
- Repeating a member expression through a global pointer (`MissionTimer.Value()` twice) re-reads the
  fields; a reference local lets VC6 reuse them (0x006B0B20).
- Compares on a local int are jump-threaded (a passed test jumps straight to the call); the same member
  read repeated in each test is CSE'd but not threaded (0x006B1F10).

## Out-of-line helpers and global timers (Loco54, Scen55)

- Helpers the original keeps out of line but never calls (DriveClass Start_Driver, Stop_Driver, Hover/Fly
  Start_Drift, ...) are ordinary non-inline members defined in the unit: /Ob2 expands them at every use,
  and the standalone copy is emitted at its own address (Loco54).
- Functions returning a Matrix3D through a pointer keep the pointer form: `*matrix = transform; return
  matrix;`. Taking a base result as `Matrix3D m(*Base(&t, key))` reproduces the original's call of the
  copy constructor 0x0058FE10 (Locomotion Draw_Matrix family).
- Calling an inline timer member directly on a global (`FrameTimer.Value()`) lets VC6 drop the redundant
  -1 test inside it; a reference local (`CDTimerClass<..> &timer = FrameTimer; ...`) keeps it, as the
  original does (Post_Load_Game 0x0065D2C0).

## Members and temporaries (Loco56, Scen57)

- A zero-initialised `double` member is stored as two dword stores, which the scheduler reorders
  independently; a constructor whose init-list store order is off often has a member that is really a
  double (Fly +0x40, Rocket +0x48, Jumpjet +0x68/+0x70/+0x80 constructors).
- A `float` local holding a function result (`float ratio = Slope_Ratio();`) keeps the unfolded
  `fld 1.0; jmp; fcomp` comparison the original has (Drive Is_Level 0x0049FFC0).
- A virtual call on a temporary (`CD().Force_Available(...)`) is emitted as `call [vtable]`, not bound
  statically (Scen57).

## Constants, negations and temporaries (Big75)

- A constant cached in a callee-saved register (`mov ebx, 1`, later `mov eax, ebx`, `cmp eax, ebx`)
  comes from a variable initialised to it: `int players = 1; if (...) players = list.Count();`. The
  equivalent ternary loads the constant inline and never caches it (0x0065C7D0).
- `sete al; test al, al; sete al` for a negated comparison passed as a bool is a bool local negated at
  the use (`bool campaign = mode == 0; f(!campaign)`); `mode != 0`, `!(mode == 0)`, `!!mode` and
  casts all fold to one `setne` (0x0065C7D0).
- A named pointer local (`char *extension = &name[strlen(name) - 4];`) computes its value at its
  statement and moves a cached constant's live range; the same expression inline in a later call
  evaluates late (0x0065C7D0).
- Inline helpers fix the evaluation order of their arguments: `Cell operator-` built through the
  constructor computes Y before X, and a length helper that converts Y then X reproduces a distance sum
  whose inline spelling changes the register webs of the whole function (Create_Units 0x00660320).
- A zero-initialised accumulator declared before an inline `Clear()` gets its own register; declared
  after it, it shares the cached zero's register (Create_Units).
- `f(&CoordStruct(...))` builds the temporary after the later arguments are pushed; a named local
  built before the call stores ahead of the pushes.
- `volatile` is steering when it only moves registers. It is the original's source when the original
  performs the memory accesses only volatile semantics keep: `volatile int zero = 0; zero = 1 / zero;`
  stores the zero, reloads it, divides and stores the quotient (a deliberate fault,
  SwizzleManagerClass::Process_Tables 0x0069FC30; owner ruling 2026-10-28).
- A container method called through a pointer to its owner (`Rules->BaseUnit.ID(x)`) stays a virtual
  call (only a named global's member is devirtualised). An original that scans the container inline
  there used a non-virtual inline helper (`TypeList::Is_Present`).
- A CDTimerClass test through `operator long` leaves `Value()` out of line; `.Value()` inlines it
  (SpawnManagerClass::AI 0x00689C90, with the tail-duplicated trailing-call rule: 84.5 to exact).
- In a long compare-list function, the last `if (list) return X;` of each group stays inline in the
  original only when written `bool b = list; if (b) return X;` (applied to every group); otherwise VC6
  lays the return after the following code and cross-jumps equal returns. Equal single-value returns
  were one `||` list (OwnerDraw 0x005E0010, 0x005E0760).
- The bool-first rule extends to if/else: an if/else whose condition is a `||` list lays the else
  first unless the condition is a bool local. A bool `return a || b || ...` shares one `mov eax, 1`
  block across all lists (Big80).
- VC6 delays a callee-saved push until the register's first use, and saves it only around an if-body
  when that is its only use.
- A return the original sends to the function's final return block was an else-part return:
  `if (id != X) { ... } else return V;` (OwnerDraw 0x005DEFB0).
- For a parameterless function, `__fastcall` versus cdecl moves where the epilogue's `pop` is
  scheduled (Delete_All_Objects 0x00519960 is `__fastcall`).
- Separate stack slots for several temporaries mean they belong to one statement (MapClass 0x0055DEF0's
  redraw is one statement with an inline `Rect - TPoint2D`).
- A separate-unit plan cannot include headers that carry header statics; such functions go in their
  real unit.

## Lobby rules (Netshare183)

- VC6 strength-reduces two arrays onto one induction pointer only when both are members of one object; read
  both through that object (0x5CA540: AIColor at session +0x84 and the slot table at +0x2800).
- When /Ob2 inlines too much in a large body, write its repeated parts as file-static helpers; the budget then
  reproduces the original's inline set (0x5CA000 41-63 as one function, exact with helpers).
- A parameterless function declared `__fastcall` schedules a fastcall callee's ecx/edx loads before the pushes
  (0x5C86E0, 0x5C3040, accepted 0x4D1EA0); it did not help 0x5C67C0 or 0x5C34F0.
- A WideString temporary destroyed before the return copy is a block-scoped local (0x5CCF50).

## Westwood source idioms (published Westwood sources, 2026-10-28)

The published Red Alert and Renegade sources ([WESTWOOD_SOURCES.md](WESTWOOD_SOURCES.md))
show how the original code was written, which is what the rules above are reverse
engineering. Read them for shape; GPL code is never copied, and every shape is still
verified on the target.

- The recovered library headers already reproduce the wwlib text: VectorClass,
  IndexClass, GenericList, Straw/Pipe, Pick_Random_Number, TRect/TPoint2D and the
  timers match member for member. When a lane needs a container or library member it
  has not met, read the wwlib header first; its names and statement order are the
  original's. The RA2-only differences are listed in WESTWOOD_SOURCES.md.
- `wwlib/always.h` is included by every library unit. It defines
  `WWINLINE` as `__forceinline` under MSVC and uses it on `VectorClass<T>::operator[]`,
  `Length()`, the NoInit constructor and `RefCountClass::Add_Ref`/`Release_Ref`; it
  pulls in `visualc.h`, which sets `#pragma inline_depth(255)` (VC6's default is 8) and
  disables warnings 4514, 4244, 4056, 4710, 4355, 4097, 4505, 4711, 4511, 4512, 4100
  and 4786; it defines `NOMINMAX`, `MIN`/`MAX` as the usual double-evaluating macros
  beside template `min`/`max`, and `ARRAY_SIZE`. `bound.h` has the `Bound<T>` template
  (two ifs, not a nested ternary), `swap.h` a `swap<T>` with a default-constructed
  temporary, `incdec.h` the enum `++`/`--` operator templates. Tested (Study158): neither
  idiom changes any open case. `#pragma inline_depth(n)` only caps nesting (default 8,
  the 9th level is called); 255 leaves budget, W thresholds and whole-unit objects
  identical at depth 8 or less (MultiplayerGameMode and BuildingLight units compared byte
  for byte). `__forceinline` expands its site past the budget and its own W, costs no
  budget, still counts as a pending site in W for earlier nested sites, and does not lift
  the depth cap. Plain VectorClass `operator[]`/`Length()` and the empty NoInit
  constructor are already free callees (cost 0, counted in W the same way), so `WWINLINE`
  on them gives the same code as `inline`: no ruling is needed and `__forceinline` stays
  banned. Side observation: free one-call wrapper levels do not multiply W by depth (an
  X under 1, 4 or 7 free wrappers goes out at the same budget); Study152's per-depth
  multiplier was measured with costed levels.
- The MIN/MAX macro under "Macro clamps and member accessors" is wwlib's spelling
  (`MIN(a,b)`, `MAX(a,b)` in always.h); Red Alert's JSHELL.H had template `min`/`max`
  and `Bound` instead.
- Game-code idioms from Red Alert that the class lanes keep meeting: NoInit constructors
  pass `x` to every base and member that has one
  (`AircraftClass(NoInitClass const & x) : FootClass(x), Class(x), SightTimer(x) {}`);
  `Is_Infantry()`-style tests are inline RTTI compares in the header; each object class
  has `static void Init(void)`, an out-of-line pool `operator new(size_t)` beside an
  inline placement `operator new(size_t, void * ptr) {return(ptr);}` and a
  `Read_INI(CCINIClass &)`; nested constants are `enum {FLIGHT_LEVEL=256};`;
  parameter lists are `(void)` and accessors `const`; 1996 flags are
  `unsigned IsX:1` bitfields where RA2's are `int` members and `bool` returns (see
  Types). `Percent_Chance`, `Random_Pick` and `Sim_Random_Pick` are inline wrappers in
  INLINE.H over the scenario and simulation generators.

## Dialog chains (Modem185)

- Chat chain: write the leaf (Show_Chat), a caller with text (Send_Chat(text) calls Show_Chat) and the parameterless
  wrapper (Send_Chat() calls Send_Chat(text)); the dialog proc only gets the original's inline set in that form.
- A helper the original keeps out of line stays out when written with an explicit if/else into a local, while the
  same logic through a small inline accessor gets auto-inlined (Read_Color 0x597xxx vs Player_Color_RGB).
- Each checksum test written as clearing a `match` flag then `if (!match)` reproduces the original's branch layout.

## rc_ptr operator-> (RcPtr192)

- `rc_ptr<T>::operator->` carries an empty null test before the load (`if (Pointer == 0) {} return (T *)Pointer;`,
  a release-empty debug check). It keeps a second-level chain's `this` in a register (`add eax,8; mov ecx,[eax+4]`
  instead of a folded `[eax+0xC]`), keeps the dead `lea` of `(*cursor)->f()`, and charges inline budget, which is
  why operator-> COMDAT copies exist. Get() keeps the plain body; code the original compiles without the test reads
  through Get() (State ctor 0x730830). WDTSel unit: 17/19 drafts exact with it, 11/19 without.

## Out-of-line base vector constructors (Session200)

- When the original expands TypeList/DynamicVectorClass constructors inline but calls the VectorClass base
  constructor out of line, declare the VectorClass constructor without a definition in scope and define only the
  derived constructors inline as explicit specializations; any generic definition in scope (even after the caller)
  makes VC6 inline it. The out-of-line copy is its own row (0x674AF0 VectorClass<Wstring>).

## Waiting sites decide nested expansion (UICmnds206)

- Which depth-2 calls the original inlines is decided by the inline sites still pending later in the caller (W in
  the Study152 rule), not by definition order. UICmnds.cpp commands call the list rebuild 0x6F79C0 (depth 1, inlined);
  its builder calls (depth 2) stay calls only because the command's loop reads the list through
  DynamicVectorClass accessors (Count(), operator[]), each a pending site. Reading raw fields removes those sites and
  the builders expand. The out-of-line 0x6F79C0, with nothing pending, inlines both builders. One accessor too many
  pushes out a later expansion that must stay. Score such functions in the whole-population TU (UICmnds206 ws.py),
  never in a prefix compile.

## Local DynamicVectorClass vtables outside their home population (House208)

- A local `DynamicVectorClass<TechnoTypeClass *>` (vtables 0x7A0F44/0x7A0F64; RTTI says `T const *`) or
  `<BuildingTypeClass *>` (0x7A2F28/0x7A2F08) compiled outside the Factory population fails with "Unsupported
  allocatable data section" and its slot names bind to another copy. @ref both vtables and every slot name to the
  original vtable dwords (House208 refs.py generates the lines; refs_tt.txt, refs_bt.txt).

- (UICmnds210) A function called through a function-pointer type inlines through the constant pointer only when
  the parameter count matches the pointer type; return type and pointee type differences do not block it.

## _$E initializer numbering counts static data members (Session209)

- VC6 advances a unit's `_$E` initializer counter once per class static data member declaration the unit sees
  (static member functions and inline virtual destructors do not count). A header that pulls a class with static
  data (e.g. CDFileClass's search-list statics via cc_file_class.hpp) into a widely included header renumbers every
  unit's `_$E` symbols and the build fails "Function symbol ambiguous/missing: _$EN". Keep such includes out of
  shared headers that units include for unrelated declarations.
- Found in the rebuild (lane R20's countsens.py; owner landing, 2026-11-19): guarding or unguarding one function renumbers the `_$E` initializers after
  it, even for a function with no statics of its own (mapgen Create_Urban_Area 0x586B40). The renumbered rows stay
  exact once renamed, so rename a unit's initializer rows by their evidence (the .CRT$XCU table, then the calls and
  atexit registrations each makes: rebuild/tools/xcu.py) before reading a trial as a loss.

- (TAction211) A coordinate built through an inline `XYZ_Coord(x, y, z)` evaluates its arguments right to left
  (Z, Y, X) like any call; that, with `Cell spot = waypoint - Cell(size / 2, size / 2)`, reproduces the original's
  "Cell temporary" order in the reveal actions.

## Static over-the-cap functions count as pending sites (Queue220)

- In the Study152 budget, a later `static` function in the unit whose size is over the auto-inline cap still counts
  in W (a pending candidate site) at its call; an external function of any size does not, and a small external one
  is simply inlined. Queue_AI 0x623770 is exact only with Queue_AI_Multiplayer 0x623B00 defined `static` in the unit
  (as in Red Alert's QUEUE.CPP): land them together.

- Tail calls: after callee-saved pushes VC6 turns a final call into `pop; jmp` only when the callee is `__fastcall`; a
  cdecl or stdcall callee keeps `call; pop; ret` (Prog_End 0x6909E0 -> Kill_Mouse_Thread, Startup226).
- An `extern` declaration of a global placed after its dynamically initialised definition in the same unit makes VC6
  emit the initializer twice; include the declaring header before the definition (Startup226 header statics).
- String literals outside a unit's own pool (shared "%s", "INTRO", registry paths) need @ref lines: diff_candidate
  shows them resolved, but acceptance refuses the population with "Unsupported allocatable data section .data"; read the
  mangled names from the compiled object (Wonline239, Queue225).
- A class template member's out-of-line copy (e.g. WolDictionary<WideString,bool>::Shrink_Table 0x5CD9A0) is emitted only
  when the member is defined outside the class and some caller in the unit keeps a call to it; the accepted row source
  is an explicit instantiation (`template void X<...>::F();`), as for 0x51E760 (Netshare243).

## /Ob2 inline decision rule (Inline248, read from C2.DLL's P2 inline routine 0x1072D288 and confirmed in lab units)

- Every function has an IL size `s` (its own unexpanded body, call nodes included; lab: a constant global store ~6,
  an empty body ~12; a caller's S ~18 plus its statements).
- Root budget = max(1000, 2*S(caller)); a running total starting at S stops all further inlining past 35000.
- Found in the rebuild (lane R42): the cap's signature in a long dispatcher is a clean cut-over in source order. In
  TActionClass::operator() 0x6ADAE0 (7,752 B) the original expands every TAction handler up to
  TAction_BEGIN_AI_TRIGGERS and calls every later one out of line from TAction_STOP_AI_TRIGGERS (0x6B22B0) on; the
  rebuild's text cut over three handlers later (from SET_TEAM_INFANTRY_RATIO), so its earlier expansions total about
  three handlers' IL less than the original's. A cut-over that moves by whole sites while every expanded body matches
  points at the bodies before the cut (wordier in the original), not at the handlers after it.
- Sites are decided in evaluation order. N_i = inline-candidate sites in the same body from this one to the end,
  itself included (calls with IL available, including empty or later-rejected ones; not virtual or declared-only).
- Reject when s > 40 and s > budget (also depth limit, argument-count mismatch, the 35000 cap). Callees with s <= 40
  are free: always expanded, never charged.
- On accept: if s > 40 subtract s from the budget; then decide the callee's own body with budget / N_i (integer) at
  depth+1 and subtract what it consumed. The division compounds per level (Study152's cost*(1+W) was a linear
  approximation; the "waiting sites" rule is N_i).
- Practical: a tiny charged ctor out of line inside an inlined chain means the budget reaching that level was tiny;
  pending extra sites only divide one level, while each charged inline helper level subtracts its size and divides
  again. Out-of-line probe calls only raise S (the root budget). Measured sizes: CoordStruct ctor 41-52,
  CoordStruct::operator- 71-88. Lab tools: build/class-work/Inline248/lab/.
- Stack packing: wrapping a function's main part in a scope block (an if/else or a guarding if) decides VC6's frame
  slot sharing; a unit's .data must reproduce the original exactly, including statics between used ones (Scroll250).
- Auto-inline size cap (Inline252, lab with real CL): a function NOT declared inline is never auto-inlined above about
  175 IL units (27 constant stores expand, 28 do not; 23/24 with parameter stores), whatever the caller's budget; an
  `inline` function of 252 units still expands. So a callee the original keeps out of line with budget to spare is
  probably wordier in its source than ours. Unit sizes measured in a caller: global store 6, out-of-line call
  statement 4, explicit pointer cast 1; `T *x = new X; Add(x);` is 2 smaller than `Add(new X)` when Add takes T const&.
- Type-count sensitivity (Hdr306; replaces "header hygiene", Span268): a few functions pick between equal-cost
  instruction orders by VC6's internal allocation order, so any new declared type earlier in their unit (a new function
  signature, member or free, or a new function-pointer typedef; not comments, names or a reused signature) can flip them,
  non-monotonically (1-2 new types flipped 0x428370 at 7d270e22, 3-4 did not). Known victims: 0x428370 (path estimator,
  until 29d3eb48), BaseClass::Read_INI 0x42C460. The full-build refusal now names the victim row and first differing
  offset; reproduce by scoring that row in its concatenated population. Fixes, in order: land the header when the victim
  is exact with it (other landings move the count); give the victim's unit the real declarations its own code needs; a
  unit-local declaration in the one population that needs it. Never pad a header with dummy declarations (steering).
- Union members vs pointer casts (Event274): reading an event payload as `*(long*)&Data.Bytes[n]` instead of a union
  member (`Data.LongsCell.Long1`) adds indirect memory expressions that change operand order and scheduling much later
  in the same function (EventClass::Execute's TIMING sum). If a late expression resists every local rewrite, look at
  how earlier code in the function accesses memory.
- Dead stores (Tactical287): VC6 keeps two stores to an address-taken local when the second goes through an inline
  member (`rect.Y = a; rect += Point2D(0, b);`) but merges plain field writes; a "dead store" in the original points
  at an inline member operator. `Rect rect = Rect(x, y, 60, 30)` stores the constants through a register.
- Score in file context (OwnrDraw286): a draft scored as the first function of its file can allocate registers
  differently from the same draft after any other function; always score inside the population file in address order.
- MAX macro (Scenario289, Session275): Westwood's MAX(a,b) expansion repeats the expression (`a > b ? a : b`); a local or
  a template max compiles differently and does not match.
- __fastcall argument scheduling (Scenario291): in a __fastcall function, the register-argument setups after a
  callee-pops call are scheduled before the pushes; "/G5 scheduling ties" around calls in a free function often mean it
  is __fastcall. Also: a single new global `extern` in tag.hpp/id_source.hpp shifts a load pair in BaseClass::Read_INI
  0x42C460, while new function/member declarations do not - put new extern objects in a unit-local header.
- Measured IL sizes (Inline293 lab sweep): CoordStruct(int,int,int) 47-52; UnknownCoord434820(x,y,z) 41-46 (with inner
  ctor 89-94); XYZ_Coord 41-46; Cell_Center 47-52; old Coord_Snap 53-58; Union<Rect> 275-280 (Westwood's int() casts +6);
  TibSun Rect::Size() <= 40 (free). Arguments are decided before the call they feed (Cell_Center before Coord_Snap).
  Coord_Snap is the UnknownCoord434820 wrapper (out-of-line pair 0x434820 over 0x41B630), which puts the CoordStruct
  ctor one charged level deeper - that, plus TibSun's `pixel = f(coord); pixel -= Point2D(...)`, matches all six
  Tactical Render passes.

## Dead byte spill of an object flag (Cell351, 2026-10-31)
A spilled byte of an object's bit-0 flag that is tested once and then dead comes from `bool is_x; if (object != 0)
is_x = object->flag_bit0; if (object != 0 && is_x ...)`, not from register pressure. Seen in Cell 0x471660/0x47BB30,
TechnoClass Detach 0x6D2D10, 0x6F69F0; still open at 0x477B55, 0x477C87, 0x477EF8, 0x47805B, 0x47842A, 0x49B76B,
0x62A8A6, 0x62AB79, 0x6D70AF.

## Element loop versus memset (Cell360, 2026-10-31)
VC6 turns `for (i = 0; i < N; i++) a[i] = 0;` into `lea edi,a / mov ecx,N / rep stosd` (lea first), while memset emits
mov ecx first. When the original clears an array with lea edi before mov ecx, write the element loop.

## Calling convention of a no-argument callee (Netshare383, 2026-10-31)
Declaring a no-argument callee `__fastcall` changes the caller's scheduling even though the callee's bytes do not
change: after the call, a following tail call's register arguments are set before the epilogue pops, and the callee's
result is copied to its callee-saved register at once. Probe by overlaying the callee's declaration as __fastcall: a
shape-100 result whose only miss is the unresolved mangling means a rename spec to __fastcall fixes the caller. Fixed
netshare 0x5CB560 (98.97 over three lanes) and 0x5C34F0 (97.37). Other "scheduling tie around a call" plateaus may fall to it.

## A global read twice, through eax (Netshare390, 2026-10-31)
When the original loads a global HWND/pointer into eax, pushes a call's arguments and then copies eax into a callee-saved
register, the source is `local = global;` followed by an inline call that reads the same global itself (or a first call
that takes the global directly and later calls that take the local). VC6 merges the two loads into eax. Fixed netshare
0x5C67C0 and 0x5C71F0 (87.67, and its inventory bound was short). Stack-frame sharing follows the 2x rule (Netshare387):
VC6 reuses a slot for a non-overlapping object only when it is at most twice the slot's current size, so a frame that is
too large can need an earlier, larger buffer (0x5C7570: `char name[128]`, any 125-200 matches).

## Inline helper with a const-reference argument (Netshare390, 2026-10-31)
Eight repeated add-row/set-item-data pairs in 0x5CA6C0 come from one file-static inline helper. Passing the node pointer
by value scored 97.00; passing it as `NodeNameType * const &` is exact (the reference keeps the caller's load order).

## Calling-convention probe order (NearMiss392, 2026-10-31)
The __fastcall lever also applies to the function itself. When a free function's only miss is register-argument setup
(mov ecx/edx, lea ecx) after the pushes, or a push/mov ecx tie right after a call, probe before rewriting statements:
(1) the function's own convention as __fastcall; (2) each no-argument callee just before the tie as __fastcall; (3) a
free "object pointer" callee as a member (thiscall). Five of about twelve probes hit: 0x711E60 (callee 0x428AC0),
0x519E70 (TechnoTypeClass::Load_Palettes static __fastcall), 0x516E70 and 0x768C70 (self; 82 -> shape 100), 0x542460
(self plus 0x5DA360 as OptionsClass member). Missing @refs for string literals look like a convention miss on scores.
Follow-up (NearMiss395): four more self-__fastcall hits, all free no-argument functions (0x718060 voxel matrices,
0x6F5B10, 0x5C84E0 with its callee 0x5C8420, 0x683BF0). Ghidra cannot tell a no-argument __fastcall from __cdecl,
so every unaccepted no-argument free function is a candidate: probe the convention before anything else.

## Fragile 0x73FEE0 is $L-label renumbering (ConvSweep396, 2026-10-31)
Refresh_Wonline_Players 0x73FEE0 breaks (refused at +0x10A2) because a new declaration in a header it includes
renumbers its compiler `$L` labels: measured lobby.hpp +2, pcx_cache.hpp +7, owner_draw_dialog_control.hpp +1. Put
new declarations for those areas in new headers or behind a guard macro (pcx_cache.hpp PCX_CACHE_DECLARE_LOADS).
Also: populations marked separate_units (1640, 1643, 2179, 2795) need that flag in the plan or the composite compile
reports "accepted 0"; a joined unit cannot take a VECTOR_IMPLEMENT_*/guard macro defined after the header was first
included (move such functions to a separate-units bag); every string literal needs its own @ref in the plan.
The no-argument __fastcall lever pays on recorded near misses (8 of ~20), not on raw seeds (1 of 292).

## Inline budget in practice (InlineLab398, 2026-10-31)
- The Inline248 rule holds in every lab here; two corrections to lane folklore: (1) "small" callees are often
  charged, not free: the HEAD Cell(short,short) ctor is 41-42 IL units, the one-line 0x54FAF0 index 49-50, XY_Cell
  53-54, so a `<= 40` free callee is rarer than it looks; (2) s is the callee's unexpanded size, so a wrapper that
  only calls one large inline stays free and its callee is decided one level deeper.
- Measure before reshaping: lab/g2.py (Spend = k stores + b calls: 2-unit resolution) for callee sizes; in place,
  replace the callee by k stores (the "fk" sweep) to read the nested budget at each site, and add m empty inline
  calls before the final return to read N_i (the flip m gives R_i and N_i from two callees of known size).
- When the original keeps a charged callee out of line at early sites and expands it at a late one, the early
  sites see (R - s_parent)/N_i with a large N_i: the natural fix is one more charged level above it (a small
  inline accessor wrapping the call), not a wordier callee (0x565EB0: `Cell_Subzone(cell, layer)` around the
  clamped index; the callee would otherwise need ~120 units).
- When one of several identical statements has a different inline pattern, first write them all the same way:
  the budget alone often produces the difference (0x5629D0's fourth Get_Height_GL).
- Westwood's Cell is TibSun's `Cell : TPoint2D<short>` with `Cell(int x, int y) : BASECLASS(x, y) {}` and
  TPoint2D member operators returning `TPoint2D<T> const` built with `T(...)` casts: an operator then costs ~64 with
  a free nested base ctor, while the HEAD forms cost 80 or ~60 + a charged Cell ctor. This model makes
  Destroy_Low_Bridge_Span 0x556BF0 and the COMDAT 0x56AA40 byte-exact; adopting it needs ten accepted re-shapes
  (InlineLab398 NOTES "Whole-tree check").

## Auto-inline size cap versus budget (Map405, 2026-10-31)
A callee that is expanded although the original calls it may simply be under VC6's auto-inline size cap: the cap
applies to the callee's unexpanded IL, independent of the caller's budget (padding the callee with k 6-unit stores
flips it at a fixed k however many calls the caller gains) and of where the callee is defined. The natural fix is the
original's wordier body: Spring_Low_Bridge_Destroyed_EW 0x55EA50 goes out of line when its walk writes TibSun's
Is_Low_Bridge test out (`CellClass *cellptr = &Map[tmp]; overlay = cellptr->OverlayIndex; ... while (overlay >= 0x4a
&& overlay <= 0x65)`) instead of calling the bridge predicate. A hand-written `tmp + AdjacentCell[f]` costs ~16-20 IL
more than an Adjacent_Cell call; by-value vs reference, enum vs int, `!= 0` and early declarations cost nothing.
(macOS `seq 0 -1` prints "0 -1": guard k=0 in probe scripts.)

## Function-local statics in a shared .rdata (Iso416, 2026-11-01)
VC6 puts a function-local `static float const` into the unit's .rdata together with the header-static constants, so
one data section holds symbols the original placed apart. The audit verifies such a section per symbol (each bound by
@ref, tiling the section, bytes equal at its own original address) since 53f108001; bind every symbol, including the
local static's decorated `_?_name@?M@??func@Class@@...` name.

## Frame order in very large frames (Iso420, 2026-11-01)
The size-ascending slot order does not hold near esp: the most-referenced objects go first (in the disp8 range)
whatever their size (`ini`, 80 bytes / 93 refs, sits among the scalars in Read_Control_File 0x529870). Beyond that,
ties among equal-weight spills are unstable: independent of declaration order and names, but sensitive to which
temporaries are in the sort (removing one CDTimerClass temporary moves the other). Tools: Iso420 t2/fas.py, fcmp.py,
fref.py compare every frame variable's offset against the original.

## Macros versus inlined calls (Span427, 2026-11-01)
When a header expresses a helper as a macro, check whether the original was a function VC6 inlined: the audio event
code (0x403EB0-0x4068F0) is ordinary /Ob2 C calling Audio_Events_Clear / Audio_Event_Stop / Free_Stopped, which match
byte-exact as calls; the audio_event.hpp macros are not the original shape and their expansion is too big to inline
where the original does (Handle_Stop_Loop needs Stop written as Detach + Release_Samples calls).

## Join reload order follows definition order (Reinf437, 2026-11-01)
At a join, VC6 reloads spilled values in the order the variables were *defined*, latest first: Do_Reinforcements
0x639970 matched when `bool atwaypoint = false;` was defined before `bool drop_pod` and assigned later
(`atwaypoint = wp != -1;`); moving only the declaration changed nothing. Also: `while (true)` stays unrotated where
`for (;;)` gets rotated; a BN_CLICKED test written `(unsigned short)(wparam >> 16) == 0` gives `shr reg,16; jne`.

## "Handwritten assembly" claims need re-checking (Scout444, 2026-11-01)
Two functions our headers labelled handwritten assembly, LCW_Uncomp 0x534B50 and AnimFile::Decode_Frame 0x4249F0,
are Westwood C that compiled exact almost at once from the TibSun/Westwood source (`__fastcall` LCW decoder; TibSun
animfile.cpp). Before parking a row as assembly, compile the TibSun/Westwood C; only genuine inline-asm bodies
(LCW_Comp 0x534D40, XSurface::Fill_Rect 0x7743C0, BlitForward 0x4861C0/0x487080) stay out.

## Boolean conditional forms and bitfield order (Cell450, 2026-11-01)

- `flag = (x == 0) ? true : false;` and `flag = (x == 0);` are not the same to VC6. The plain comparison kept `x`
  live in a register and shifted every spill slot (Set_Under_Bridge 0x4732D0: 76.95 against exact with the
  conditional form).
- Consecutive bitfield assignments hoist their shift/mask temporaries in statement order: match the original's
  store order first.
- A member defined later in the same file still inlines into earlier callers (CellClass::Adjacent_Cell 0x476AC0
  into the bridge functions); do not move definitions to force or prevent it.

## if/else nesting changes stack packing (Mech459, 2026-11-01)

Early returns and the equivalent nested `if/else` blocks do not give the same frame. In Mech Movement_AI 0x5919A0,
wrapping TibSun's "no destination" case and the head-to-set path in `else` blocks cut VC6's locals from 0x6c to the
original 0x5c (+4.7 points). Keep the reference source's nesting before trying declaration-order changes. Also:
TibSun inline.h Direction written as `int x1 = coord1.X; int x2 = coord2.X;` reproduces the original's X-only stack
copies exactly.

## Float-returning helpers, switch-table bounds (Mix462, 2026-11-01)

- An inlined helper's return type moves FP-store scheduling even when no float store appears: Percent_Value 0x7200C0
  returns float (TibSun _Parse_Percentage), and only that gives WarheadTypeClass::Read_INI's fstp-after-pushes order.
- New rows that end in switch tables need `body_bytes` in the plan item; diff_candidate's score counts the candidate's
  tables as extra instructions, so judge such functions by their code lines. diff_candidate's default length is the
  inventory row: pass `--length` with the true extent before calling a function a miss (Loco276's "Ratio member breaks
  0x6F0530 (76.19)" was only a short bound; with --length 255 it is exact).

## Locomotor shapes (Teleport464, 2026-11-01)

- Two vtable calls in an if/else (`if (x != zero) slot59(x); else slot59(Object_Coord(LinkedTo));`) get the
  original's tail-merged `push; call [vtbl]`; a ternary argument does not.
- Named locals fix frame layout in long locomotor bodies: `CoordStruct target = center + offset;` before a member
  store, `Cell where = Coord_Cell(...); CellClass *cell = &Map[where];`, separately scoped pointer locals per block.
- The FootClass flag idiom `bool foot; if (o) foot = o->flag; ...` reproduces the byte spill `mov [esp+N], al`.
- (Egos466) An inline helper's body form changes the caller's branch layout when inlined, even if both forms are
  exact out of line: TibSun's `Y -= amount; if (Y < -20) return true; else return false;` for EgoClass::Advance
  0x4B3670 fixed the Egos scroll loop where a bool-local form did not.

## Named results move stores (NearMiss469, 2026-11-01)

- `int length = Get_String(...); if (length == 0)` lets the two inlined CRC temporaries share a frame slot (0x5014);
  `if (Get_String(...) == 0)` keeps them apart (0x5028) (INIClass::Get_Unicode 0x50EDF0).
- An inline helper that names its returned value (`Cell adjacent = ...; return Map[adjacent];`) moves the copy's store
  after the push and `this` setup at every inlined caller: a change to one helper body re-scores all its inliners.
- RA2 Direction-style code subtracts in ints and negates: `int dy = to.Y - from.Y; atan2((double)-dy, (double)dx)`
  gives the original's `sub; neg`.

## Switch cases do not share temporaries (Loco468, 2026-11-01)

Lab-confirmed (build/class-work/Loco468/lab/t1-t3.cpp): unnamed temporaries in different `case`s of one `switch` never
share a stack slot, while the same code as plain `if`s does, and temporaries inside inlined helpers share even within
a switch. In a big state-machine Process (Rocket 0x63DE90), routing each `LinkedTo->Center_Coord()`-style temporary
through a file-static helper (Ground_Distance, Direction_To, Distance_To) cut the frame from 0x9C-0xAC to the
original 0x84. A real arithmetic helper (`static inline int Square(int)`) adds inline sites and can push a later
constructor out of line, as the original did (CoordStruct ctor 0x41B630 in 0x63DE10's inlined copies).

## Merged calls and member-ctor store barriers (NearMiss474, 2026-11-01)

- Two `htons` calls in an if/else get merged by VC6 into one call, and that merge is what reads an int global as a
  16-bit word; a single call on an unsigned short local always loads a dword (UDPInterfaceClass 0x76CD40).
- VC6 never moves a store above an inlined member constructor: Point2D members act as a barrier for the zoom double's
  low-dword store in the Tactical ctor 0x6A24B0, while plain ints/bools let it rise to the top. Member types can be
  read off store order.

## Shared tails and hoisted loads (Rocket473, 2026-11-01)

- In a switch, two cases with identical endings get merged; the merge can pull post-switch code up behind the
  earlier case. Writing a test as `exploded = f(x); if (!exploded) {...}` instead of `if (f(x)) { exploded = true;
  break; }` kept the case-5 block apart (Rocket Process 0x63DE90).
- When an object pointer is chosen by if/else, VC6 loads a member first and then hoists the load both paths share; a
  single-use local in each branch restores the hoist, one local for every use spills it (labs Rocket473 lab/t6-t7n).

## Dialog procs (Opts476, 2026-11-02)

- VC6 lays out switch cases by value, not source order; source order still changes the inline budget.
- `HWND h = GetDlgItem(...)` as a named temporary, not a nested argument, fixes GetDlgItem call order and registers.
- Of two duplicate error blocks, VC6 keeps as the shared tail the one whose branch has an explicit `return`.
- (Near481) VC6 reorders ungrouped FP sums; only explicit grouping fixes product order: Closest_Object 0x5D5090
  matched with double locals y, z, x and `x * x + (y * y + z * z)`; none of 36 ungrouped orders did.

## Callee conventions and TibSun helpers (Wol483, 2026-11-02)

- A parameterless callee's calling convention moves the caller's epilogue scheduling: Wonline_Main 0x73A300's
  `xor eax,eax` lands before the pops only when unknown_close_all_dialogs 0x753F50 is declared __fastcall.
- Where TibSun calls SendDlgItemMessage and RA2 compiles GetDlgItem + SendMessageA, the original used an inlined
  helper (Send_Dlg_Item_Message); TibSun's inline accessors (MultiMission::Get_Official) fix load order.
- (Abuf490) Tail merging depends on the unit: identical masked/opaque case tails never merge in a one-function file
  but do merge after the unit's earlier functions in the joined population (unvq.cpp 0xA000 case). Standalone
  "tail-merge plateaus" can be scoring artefacts: always rescore joined (HALF 87.5 and 4x2 TRANS 88.2 became exact).

## DynamicVectorClass::ID loops on Count() (Port500, 2026-11-02)

Westwood's DYNAVEC.CPP and TibSun vector.h write `for (index = 0; index < Count(); index++)` in
DynamicVectorClass<T>::ID. HEAD had used `index < ActiveCount`, and that caused the long-standing "count/vector ecx/edx
swap in the inlined ID after an inlined Add" plateaus: PhoneEdit Dial/Add, the HouseTypeClass ctor and
RulesClass::Sides all went exact once ID called Count(). The 144 explicit-instance units still compile `ActiveCount`
under `#ifndef VECTOR_IMPLEMENT_DYNAMIC_ACCESSORS`, so they emit no Count COMDAT. Rescore any miss with an inlined
ID/Add register swap.

## How /Ob2 refuses an inline site (Plan512, 2026-11-02)

Lab-confirmed (build/class-work/Plan512/lab/L1-L9): each call site is decided on its own. A callee expands when its
own source body fits the caller's remaining allowance, and that allowance shrinks with every expansion already made.
Sites are processed in forward order (see "Nested inline sites" below for the exact rule): an inline call placed after a site, even an empty one, pushes that
site's inner callees out of line; the same call placed before it does nothing. The callee's body size is what counts
(named int locals and struct copies count: four named ints flipped Planning_Centered_Rect, two did not); padding the
caller or parent helpers does nothing. To refuse a helper where the original calls it, give that helper a larger,
still-exact body (named locals), then rescore every accepted row that uses it (Plan512 x/fam.py).

## Nested inline sites: the full /Ob2 rule, validated (InlineLab518, 2026-11-02)

Inline248's C2.DLL rule is complete; it also explains Plan512 ("reverse source order") and Plan515 ("~145 units,
nested formula open"). 88 fresh predicted lab cases, all exact at their flip points (build/class-work/InlineLab518
lab/h1.py, r1.py random 4-level trees, v2.cpp), plus in-place probes of Draw_Node 0x619870 predicted to the unit.
- Sizes: s(f) is f's own unexpanded IL; callee bodies never add to it. Root budget B = max(1000, 2*S(F)).
- Sites of a body = calls to functions with IL (inline, in-class, non-inline functions of the unit under the ~175
  auto-inline cap), in evaluation order (an argument before the call it feeds), a loop body once. Over-cap,
  declared-only and virtual calls are not sites and count nowhere.
- For site i with N_i = sites from i to the end of the same body (i included): refuse iff s > 40 and s > R (costs
  nothing, its body is never examined); else charge s if s > 40 (s <= 40 is free), then decide the callee's body
  with (R after the charge) // N_i and subtract whatever that consumed.
- So a depth-1 site depends only on earlier accepted depth-1 charges. A nested site depends on later sites of every
  enclosing body (they raise N) and on its parent's own size (charged before the division). An inline call placed
  after a parent starves the parent's callees; the same call placed before only lowers R if it is charged.
- Unit costs (2-unit resolution): empty body 12; constant store to a global array element 6, scalar global 4;
  parameter store 8; extra parameter 2; `f();` 4, `ext(1);` 6; `return k;` 2; named local `int a = k; use a` +6
  over the direct form; `if (g) store` 14; struct copy through a local 12, direct 6. operator== as
  `if (...) return 1; return 0;` 72, `return a && b && c;` 62 (int) / 60 (bool).
- Reading a plateau: if the original refuses a charged callee and then accepts later charged callees at the same
  depth whose sum exceeds that callee's size, the refused one is one level deeper in the original (a free wrapper,
  an inline accessor or a constructor chain), never a different statement order. Draw_Node: the out-of-line
  0x41B630 at both CoordStruct(-1,-1,-1) sites needs TibSun's `Coord(int x, int y, int z) : BASECLASS(x, y, z) {}`
  over TPoint3D<int> (RA2_COORD_TPOINT3D: wrapper 44, TPoint3D ctor 48 refused at depth 2, call bound with
  `@ref ??0?$TPoint3D@H@@QAE@HHH@Z=0041b630`), and Member_Owner/Planning_Techno_Color (refused at R = 828) need a
  colour helper; with the 62-unit operator== (also exact at 0x61A8B0) the whole call sequence matches. The planning
  population stays 168/168 with RA2_COORD_TPOINT3D and that operator==.
- Tools: InlineLab518 x/meas.py (callee size by a charged Spend flip), x/model.py + run.py (simulate a call tree and
- Applying the rule (Ob2Apply519): the IL size of an out-of-line callee is itself a lever. A byte-identical rewrite of 0x54FAB0 (its result held in a local through an if/else-if/else chain, +13 to 18 units over the two-return forms) moved where Collapse_Cliff 0x562F50's nested decisions flip.
- A delete of a class with an inline empty destructor adds IL but no code, in the nested-if form only; the && form emits a ??_G call (Free_Buildup 0x45E920). Measure a missing spend with Ob2Apply519/prb.py (remaining-budget probe for a joined function).
  compare with the compiler), x/inplace.py (many variants of one function in one unit compile), x/probe.py (the
  remaining budget at any source line of a real function).

## Loop tails and known-value threading (Scout526, 2026-11-02)
- **Separate loop exit (`jne top` plus its own return copy).** Write one shared `return x;` as the last statement of the loop body, reached by positive nesting. Example, from Get_Next_Port 0x5B9F10: `if (transport && mode == 4) { if (!Open) continue; Close; } return port;`. The exhausted path is a return after the `while (tries--)` loop. If the body has two separate early returns, VC6 tail-merges the exit into `je exit; jmp top`. The same loop is inlined in Get_Mangled_Port 0x5BAF50 and Detect 0x5BA2C0.
- **Known-value threading.** VC6 threads a failed `x == 1` sub-test straight past a following `x == 2` test. Where the original still makes the second comparison, assign `x` again between the two ifs (Get_Allocation_Delta 0x5BAC50).
- **Register plateau in repeated loops (codex1 r847, Collapse_Cliff 0x562F50).** Three identical register-allocation diffs, one per half-2 loop, went away when the loops shared one `row_width` local that each loop reloaded in the original's order. The /Ob2 inline decisions had already been fixed through the 0x54FAB0 IL-size lever (Ob2Apply519). Treat a repeated per-loop register diff as a sign of one shared local.

## Frame slots and unsigned loop ends (Scout531, 2026-11-02)
- Unused stack bytes can be the home slot of a struct whose other members stay in registers. In Render() 0x7178E0, a named `Rect rect` filled member-wise keeps X, Width and Height in registers and spills Y into the Rect's own slot. That reproduced the original's 0x34 frame.
- Loop strength reduction keeps a signed compare (`jl`) for every index form: int, unsigned, size_t, an unsigned bound, `!=` and `<=`. Only a pointer compare in the source gives `jb` (Convert_Voxel_Colors 0x716FC0: walk a pointer to each entry's middle byte, with the output pointer declared first).
- Stack-slot sharing: a shared slot can grow to at most twice its size. Making one 4-byte local a 6-byte struct let a 12-byte object share its slot, which gave Detect 0x5BA2C0's 0x188 frame. To diagnose slot problems, compile the joined unit with /FAs and read the frame map (Scout531 t/fa.sh, t/fab.sh).

## Late-day mechanisms (Scout528/530/532, 2026-11-02)
- **Coupled register choices (Detect 0x5BA2C0).** Two distant register diffs can be one effect. Writing `result |= relative ? 0x20 : 0x10;` as `int kind; if (relative) kind = 0x20; else kind = 0x10; result |= kind;` gives the same neg/sbb code but a different temporary order, and that fixed both diffs.
- **FP operand order.** VC6 re-sorts flat `+` chains, but parenthesising one product changes the order it picks (Matrix3D rows, Scout530; +4 to +20 points).
- **Extern re-emission.** VC6 emits a global's dynamic initializer again after every later `extern` redeclaration in the same file. Put such externs in a header the unit includes before the definition. Avoid widely shared headers: random2.hpp changed Pick_Lobby 0x744090.
- **Joined scoring.** A by-value return whose copy constructor is defined earlier in the population auto-inlines. operator*(Matrix3D, Matrix3D) scored 64 standalone and was exact joined, so always score such rows joined.
- **Jump thunks** compile from a one-line forwarding function. Rows that start inside the alignment pad before the true entry hide real functions (Scout528 t/early.py).
- **A member array of a global struct gets strength-reduced; a plain global array does not** (Multiplayer_Debug_Print 0x526D90: frames-behind as session +0x28EC, indexed by the same i as `this->Connection[i]`).
- **Init-list copy vs body assignment.** `List(other.List)` in the ctor init list differs from assigning in the body by two bytes in the clear loop (copy ctor 0x6025A0).
- **/Ob2 levers from the late passes.** A forwarding-only explicit specialization is a free site: later callers inline it and then call the refused callee. A typed `delete` on a class with an inline empty destructor adds a later root site, and one level less of inline depth can win back a refused sibling site (0x5EDB20).
- **Reference locals force a reload.** `int &slot = ActiveSlot; if (--slot < 0) slot = 31;` stops VC6 reusing the compare's load and gives the original `dec eax / jns` (LineTrail::AI 0x539530). The order of member stores then decides which local holds the node in ebp.
- **Guarding a declaration for one joined population.** Define the guard macro in that population's header-statics source. diff_candidate scores only the original's instruction span, so read `--full` when a probe adds calls after it.
- **Repeated bool tests merge.** VC6 always merges two consecutive tests of the same bool unless a different test sits between them, and its later passes do not fold that test away (Queue 0x6279D0, Scout536; a guard that only keeps the second test is steering, so it is a resume point, not a fix).
- **A named source local moves `this`** (Copy_Nodes_To 0x613550, Scout539): `TechnoClass *owner = Owner; PlanningMemberClass *source = node->Member_For(owner);` moved `this` from edi to esi, where it shares the register with the Owner load. This is another case of the coupled-register rule.
- **Inline refusal depends on the remaining budget.** Adding a free inline call after a site can push a nested ctor out of line (PaletteName::Load 0x603380, Scout539 hv/t1). The 40-unit threshold is not the deciding factor.
- **Near-tied register webs follow real use counts** (Scout540). Register ties between two webs, such as Get_Input's this/input and Add_Compressed_Events' index/storedsize, are decided by use counts after optimization. Declaration order, reference copies and dead initializers never break them; only a real change in uses does. If the bytes show no such use, the tie may be unreachable from source.
- **Check @refs before shape work.** MapSizeGameOption::Describe 0x728AB0 gained 3.6 points from a missing `?MapSize_Labels@WorldDominationTour@@3QBQBDB=007af140` @ref.
- **Rect copy-init vs direct init.** `Rect r = Rect(...)` keeps X/W/H in registers and stores them late; `Rect r(...)` stores them early. In Draw_Radial_Indicator 0x451BF0 that was worth 22 points (Scout543). Also bind FP constants by @ref: 0x79D168 is 1/2π and 0x79D160 is 3π/2.
- **Field-address registers in pointer loops** (Scout542). If a loop reads `p->Field` right after `p` is assigned, both on the loop-entry path and at the loop bottom, VC6 keeps `&p->Field` in its own register, and that one extra register shifts the whole function's allocation. Testing the field before the pointer copy and looping with do/while avoids it (LineTrail::Draw 0x5395C0, 65.64 -> 96.94).
- **Inline wrappers change evaluation order** (Scout541). Inline operands are evaluated before plain calls, and two inline operands are evaluated right to left. A temporary that is the destination of a `sub` tends to get ebx, while a read-only temporary gets edi (Get_Obstacle 0x4BBAF0).
- **Pushing ??_G out of line.** Two more /Ob2 sites after a nested `delete` make ??_GWideString go out of line. An explicit specialization defined after an earlier inline use is called out of line. VC6 emits nothing for an explicit specialization of an in-class member that nothing calls (control registry 0x5DEE00).
  - Found in the rebuild (lane R54, 2026-11-20): the same site falls out of line when an earlier charged sibling is wordier, with identical code. In the registry atexit 0x5DEE00, ~WinData expands Set_Wide_Text(0) before `delete WideText`; writing the setter Westwood-style (`if (Text != NULL) { delete [] Text; Text = NULL; }`, `if (text != NULL && *text != L'\0') Text = new wchar_t[wcslen(text) + 1];`) compiles to the same bytes everywhere but costs more IL, and ??_GWideWstring is then called (0x601430). The length-local and `operator new(... * sizeof(wchar_t))` spellings were too small; four dead-branch statements were enough (probe only). Look at the spelling of the sibling sites before the refused one, not only at the site count.
- **Double lvalue in `?:` is copied as integers** (Made_A_Kill 0x713360, Scout549). When a double lvalue is the false arm of `?:` (MIN), VC6 copies it as two dwords; an rvalue arm (an inline returning double, `+x`, `x * 1.0`) is reloaded with fld/fstp. TibSun's `MIN(Experience, Veteran_Cap())` form matched.
- **Growing the root's own body restores a site** (tracker 0x4128A0). Writing `edge.X = center.X + radius;` instead of `+=` enlarges the root, and since the root budget is twice its size this brought back an Append_Bin inline site that a bigger Shift_Bin had pushed out.
- **Inline wrappers as register levers (evaluation order and rotation).**
  - An inline argument is evaluated before a plain call. An identity inline `Rect const &Wall_Rect(Rect const &r) { return r; }` around the first Union argument gave the original's call order (Wall_Update 0x475960, Scout550). This form is a hypothesis: it is not TibSun-shaped, so replace it when a natural source shape turns up.
  - A file-local `static inline` wrapper around every SendMessageA call adds code-free temporaries that bring the scratch-register rotation into step (Fill_Port 0x66D5A0, Scout551). Dead or no-op statements never help, because VC6 drops them before it assigns registers.
- **A dead 3D temporary keeps its 12-byte frame slot** even when its Z stores are removed (Wide_Area_Damage 0x47F6E0, TibSun 3D-coordinate Distance, Scout552). An inline argument temporary bound to a const reference keeps its memory home and its stores, while a named struct local loses both (IonBlast AI).
- **Discarded results keep inline bodies.** `Union(a, b) - origin;` with the result discarded keeps the partial inlined Union body and supplies cheap inline sites that push other callees out of line (Wall_Update).
- **Rebuilt temporaries reorder struct stores** (UnknownBeacon 0x42DD60, Scout555). `dst = CoordStruct(src.X, src.Y, src.Z);` is not a no-op: it reorders the member webs, which moved Z to esi and Y to edx as in the original. The inline-wrapper lever was neutral there.
- **Guarded atexit means a class static** (Scout557, Scout559). An atexit that tests and sets a guard bit, or a thunk that only sets a guard bit, is the destructor callback for a class static data member whose type has a user-declared destructor (empty in Scout559's case). A plain global of the same type gets a bare `ret`. Declare such statics under a unit macro: unguarded, they renumber `_$E`/`_$S` in every includer. A guarded declaration takes one `_$E` number from the whole unit.
- **Small late levers** (Scout557, Scout560).
  - `Cell const &offset = table[i]; cell + offset` gives the cell.X-first add.
  - A bool local read before an unrelated store keeps identical stores in two branches from merging.
  - A static inline helper in an argument list is expanded before the argument pushes.
  - A rebuilt temporary used as an operator operand moves member-load choices across statements, not only within its own statement.
- **Final-pass levers** (Scout561-563).
  - A static inline bounds helper adds an /Ob2 site after a `new`, which pushes a nested VectorClass ctor out of line (Collect_Boundary_Cells 0x56ED10).
  - A member-wise difference stored Y, X, Z, from a copy-initialised rebuilt `from`, splits the loop-sum fix from the subtraction load order (Find_First_Obstacle 0x4BB890).
  - A lone float stored at frame offset 0 of a 12-byte slot is the X member of a 3D local; `Vector3 facing; facing.X = cos(...)` gave IonBlast AI the original 0xB8 frame (84.41 -> 96.30).
- **One-use float copies set x87 operand order** (IonBlast AI 0x521340, Scout566). In a commutative fmul of two memory floats, a float local used only once is loaded first. `float c2 = facing.X; float s2 = facing_sin;` just before each fabs test matched the original's operand order. VC6 propagates int copies away but keeps these float copies.
- **One-use float copies also move integer scheduling** (operator*(Matrix3D, Vector3) 0x591380, Scout572). Reading all nine rotation elements into one-use float locals placed `mov eax, ecx` where the original has it.
- **Comma-assigned pointer in a short-circuit condition** (IonBlast AI 0x521340, Scout571). When an expression is read twice in a condition, writing the second read as `(voxel = expr, !voxel->field)` moves that load's register, and the change carries into the next statement's pointer copy.
- **Push vs mov after a call** (PaletteName::Load, Scout574). The original puts `mov reg, eax` before `push imm` only when the call result lives in a register; ours pushes first. Resume point: find accepted matches that show the mov-first order.
- **Correction to the use-count note (Scout570).** The Add_Compressed_Events 0x627B60 esi/edi tie was broken by the order of independent initialisations, not by use counts. Moving `units = 0; whom = 0;` from the declarations to just after the memset changed where their register lifetimes start, and the function became exact. Try initialisation placement before concluding that a tie is unreachable.
- **One-use field copies stop alias reloads** (Execute_DoList / Process_Receive_Packet, Scout579). Copy a field that is read before several stores into a local used once (`int response = ...ResponseTime`). This removes reloads the compiler makes because it assumes the stores may alias, and can flip function-wide register choices.
- **Late joins change earlier drafts.** A helper accepted later and now joined into a row's unit can start auto-inlining into rows drafted before it; for example 0x62E5C0 now inlines into Process_Receive_Packet. Rescore old drafts against HEAD, and refuse the helper's inlining with an exact, larger rewrite landed in the same plan. Also: diff_candidate does not flag missing string @refs, so run the strict audit.
- **Single-member explicit instantiation emits nothing** under /O2, without a warning; `template class` emits every member. A template member therefore lands with its real caller (Scout580).
- **Byte-identical rewrites that add IL are a budget lever** (Options_Menu_Proc 0x4DD8A0, Scout582). Measure the missing /Ob2 budget with probe pads, then close the gap with natural forms that compile to the same bytes but carry more IL: TibSun store-then-override, nested ifs, named pointers, explicit `!= 0`. Never land the probe pads.

## Float chains and MAX macros (Scout585, 2026-11-03)
- VC6 sorts a flat floating-point `+` chain and reuses repeated subexpressions across it, so neither the term order nor an inline helper stops the reuse. A miss where the original recomputes a squared term (railgun 0x60C050) needs a different evidenced shape, not reordering.
- An expanded TibSun-style MAX macro (`a > b ? a : b` written out at the site) gives `add reg,-N` for a constant clamp, where a helper call gives cmp/branch forms.
- A local `Random2Class &rng` reference held across several random calls changes the register assignment (spark 0x60B670 62 -> 78.8).
- Matrix temporaries (Scout588): VC6 keeps the two Rotate_Vector temporaries separate when the Slope_Vector result is assigned, and shares the matrix temporaries when the slope matrix is assigned in its own statement.
- Including a header that defines VECTOR_IMPLEMENT_* renumbers a unit's guarded-static labels ($S42 -> $S64), and acceptance refuses the result as unbound .bss. Move a global the unit needs into a small header of its own instead (frame_rate.hpp for unknown_a6eb1c, ParticleClass 0x609D10).
- Import-call wrappers (Scout587/589): a code-free file-local `static inline` wrapper around an import changes which callee-saved register caches that import. Get_Item(HWND, int) around GetDlgItem matched 0x466A50 (98.98 -> exact; +4.4 on 0x634670, +13.8 on 0x6340F0). Send_Message around SendMessageA matched 0x596540 and Fill_Port 0x66D5A0. Wrap the import that appears in the tie, every site first, then single sites. The wrappers are neutral on loop-index ties, and in functions near the /Ob2 inline budget they make things worse. They are hypotheses, not Westwood shapes.
- Session members vs aliases (Scout591): reaching a member through the session object (`unknown_session_a3d298.Players`) or through its global alias changes alias reloads and the register choice in an inlined DVC Add. Try both.
- A branch that ends in `break` to a shared tail and a branch that repeats the tail and returns leave different blocks after VC6's tail merging (Net_Join_Dialog 0x5BD070: the guest path repeats the tail).
- A new parameter in a widely included prototype can change unrelated functions (lobby.hpp: Pick_Lobby 0x744090 and Print_CRCs 0x62A360 by 4 bytes each). Moving a prototype into its only caller is neutral.
- Command dispatch (Scout593, Get_Join_Responses 0x5C08A0, 83.7 -> exact): one if/else-if chain over the command lets VC6 keep the compared constants in callee-saved registers across the loop. Separate `if (cmd == X) { ...; continue; }` blocks give the same block shape but different constant registers.
- A dead counting loop (`if (!strcmp(...)) dups++;`, TibSun) keeps the loop and its dead stack store. `x = strcmp(...)` or an empty if removes the loop.
- Reading a bitfield once through the global alias and once through the session member gives the original's separate dword and byte loads.
- diff_candidate does not flag an unbound string literal; acceptance refuses it. Add @ref for every literal the original references (`","` 0x7CE9C0).
- Declaring an import `__declspec(dllimport)` (timeGetTime in Dropship_Screen 0x4A6B90) gives the original's `call [imp]` and register caching of the import pointer: +21 points. A plain prototype calls a thunk.
- Aggregate initialisers instead of memset for local arrays gave the original's stores (+3.3, 0x4A6B90).
- Classes whose RTTI mangling is PAV must be declared `class`, not `struct` (ButtonFadeEffect, CrossDissolveEffect).
- A function-local static with a destructor makes the unit emit its `$E` atexit thunk. Acceptance refuses an @ref binding of that thunk, so the thunk's row must be taken into the plan (0x5C01D0).
- A static inline accessor used as a sprintf argument is evaluated before the other pushes and moves that load into a callee-saved register (0x5BC940).
- Refused first inline site (Scout596, Skirmish_Command 0x6829F0, 78.89 -> exact): when the original calls a helper at one site and expands it at the others, and no IL probe at depth 1 refuses it, move that case into a static helper (depth 2) followed by enough free root sites (here code-free Get_Item wrappers) for the budget to refuse it. `#pragma auto_inline(off)` also refuses it, but breaks the other sites.
- A value read into a local before a constructor call (`mode = Session.Mode;` before `WideString message;`) is held in a callee-saved register across the call, which also fixes later frame-slot order.
- Nested call arguments: when the original pushes a constant after an inner call, make the inner call's result a temporary.
- A free inline function from a header that an earlier function in the unit expanded stays expandable; a member-call form avoids it (`cliprect.Intersect(Get_Rect())` instead of the free rect_intersect.hpp `Intersect(a, b)`, DSurface slot 13).
- A const-reference local to a field (`unsigned long const &received = rec->ReceiveTime;`) reorders the operand loads of the sum it feeds (0x524870, 98.50 -> exact).
- A cached constant register lives until its last source use. TibSun's `if (SUCCEEDED(result)) { ...; result = S_OK; } return result;` keeps the cached zero alive to the end, so it stops sharing a register with a pointer defined late. An early `if (FAILED(result)) return result;` frees it (TechnoTypeClass::Load 0x6DE260, 99.64 -> exact).
- SIB operand order inside an inlined callee is set at the call site, not in the callee: VC6 canonicalises the callee's address tree. Read_INI 0x44AB80 got [ecx+edi] by calling through a pointer copy (`BuildingClass *building = b; building->Turn_On();`).

## What counts as an /Ob2 site (Scout614, 2026-11-03; measurements in build/class-work/Scout614/NOTES.md)
- A site is any call of a user-written function that has IL in the unit, implicit calls included. Each of these is one site: an inline accessor or wrapper; an explicit temporary; a local declared without an initializer whose type has a user default ctor (`CoordStruct c;`); a user-written copy ctor or operator=, also in `T v = f();` and by-value arguments; a converting ctor (base-copy conversions included); a default argument that builds an object; an inline operator (`+=`, `==`). A local with a user dtor adds one site per dtor call, plus one for its ctor.
- None of these is a site: compiler-generated copies, assignments and by-value passing; derived-to-base conversions; field reads; declared-only calls; release `assert` (TibSun's compiles to `((void)0)`).
- An accessor in place of a field read adds exactly one free site and 2-6 root IL units. Most recorded "N sites short" misses come from the original calling user-written inline functions, mostly the position accessor (Position_Coord_004f3f40 / Object_Coord, TibSun Get_Coord/Center_Coord), where our source reads the field. Example: Aircraft 0x416420 under the ComPtr299 comip model, 63.48 -> exact by passing Position_Coord_004f3f40() instead of CoordStruct(Coord). A second family is user ctors, dtors and conversions of value types (Scout605's Coord crossings).
- Not every deficit is a site count. A deficit measured in IL units (Ship Draw_Matrix about 170) or a very large one (Unlimbo 60-70) points to a missing inline level instead.
- Scout614 also ruled out a user-written Vector3 copy for BuildingLight: the original's integer moves are the implicit copy.
- A function-local DynamicVectorClass makes the unit emit its vtable. Acceptance refuses that .rdata unless every slot of the DVC vtable and its base VectorClass vtable is bound by @ref, read from the original vtables (TechnoClass::AI: 0x79D0AC, 0x79D0CC).
- A local DynamicVectorClass whose stores come out as Vector, IsValid, vptr, GrowthStep, ActiveCount, IsAllocated, VectorMax is the ctor followed by an inlined `Clear()` (TibSun's `ActiveCount = 0; BASECLASS::Clear();`, its `if (Vector && IsAllocated)` folds away). VC6 keeps those stores in IL order. The Clear call costs one /Ob2 site, so another later root site has to go (UnitClass::Read_INI 0x706AE0).
- A 12-byte frame gap whose only spilled member is Y is a Rect built with the size calls as ctor arguments (`Rect rect(cell->X, cell->Y, type->Width(), type->Foundation_Height(false));`, DisplayClass 0x499390). The same gap is in 0x4991D0.
- Loop bound shape decides hoisting: `y < ymin + ysize` (with `int ysize = 2 * adj + rect.Height;`) is hoisted into the outer loop's preheader after the guard, which puts the bound in a register and leaves x in memory. A named `ymax` computes it before the guard (Passes_Proximity_Check 0x4991D0).
- TibSun's `Coord(int x, int y, int z = 0) : BASECLASS(x, y, z)` wrapper, built in place for offsets, adds one free /Ob2 site per use and fixes add operand order (Aircraft Fire_At 0x415790). A DVC-style example of Scout614's user-ctor site family.
- Read_INI 0x49CFD0: the surface size is `Get_Width() * Get_Height() * Bytes_Per_Pixel()`, and a CoordStruct built member by member (`homecoord.X = ...`) fixed a later loop's register choice. Including building_type.hpp instead of building_type_class.hpp pulled in an extra dynamic initializer that acceptance refuses.
- Dead frame bytes can be an unused member of a by-value temporary: Fire_At's 8 bytes are the Z of a 24-byte BulletVelocity built through TibSun's copy ctor.
- Braces are IL (Scout626): removing the braces from four one-statement ifs took Sidebar C850 from 168 to 162 /Ob2 units with identical code; an early return gave 158. Write braces as TibSun does when a budget is tight.
- A call refused inside an inlined copy in another function names the callee the source really calls: Recalc 0x6802D0's inlined C850 calls 0x6820F0, which reveals C850's own source.
- Free callees (40 IL units or less) are never refused, even at allowance 0, so a callee the original refuses somewhere is over 40.
- A local's scope decides whether it takes a dead parameter's stack slot: a Cell declared inside `if (best == 0) { ... }` reuses the dead `point` parameter slot, while one at function scope gets its own (Tactical 0x6AA990). Splitting a Point2D into two ints gives the original's scalar slots.

## The per-unit declaration counter (Scout627, 2026-11-03; measurements in build/class-work/Scout627/NOTES.md)
- VC6 numbers symbols, new function signatures and `$L` labels with one counter per translation unit, and some c2 tie-breaks follow that number mod 64. Each `struct X;`, `extern int x;` or `void f();` counts 1, and a declaration with a new signature counts 2. Names, comments, declaration order within a block, and anything declared after the row do not matter.
- Print_CRCs 0x62A360 (three reload-order sites; 20 of 64 offsets are good) and Refresh_Wonline_Players 0x73FEE0 (one site; 48 of 64 good) depend on the counter at their own function. Every declaration before them in the joined population moves them, so include order cannot harden them. When a header change breaks one, land a natural re-roll of the victim's own body in the same round. Check header copies first with build/class-work/Scout627/fragile_probe.py.
- Pick_Lobby 0x744090 depended on where INIClass and CCFileClass are declared relative to each other. Including ini_class.hpp and cc_file_class.hpp first in the wonline unit hardened it (9c4945b18).
- Static data members (CDFileClass's five) declared before a unit's initializers advance its `$E`/`$S` names. The plan's initializer symbol_prefix values must follow them, or acceptance refuses `.CRT$XCU`.
- Seed_Lake 0x57E100 (82.45 -> exact): the grow block as its own `if (success && origin == Cell(0,0)) {...}` after the whole success/else chain gives the original's layout (grow block after the return tail). The spread loop is `while (n < count) { if (node == 0 || !success) break; ... }`, not if plus do/while. An inlined helper written as one float expression (`return a*Rand()+b*s-c*t;`, no double casts or named locals) leaves the random fraction on the x87 stack as the original does.
- Empty inline functions (`static inline void f() {}`) are not /Ob2 sites, even 140 of them; a probe body needs at least one store to count (Scout637).
- A bool-returning accessor gives `shr; test cl,1`; the original's `and eax,1` out of line and `test ah,1` inline mean it returns an unsigned int bit (CellClass IsUnderBridge 0x4788D0).
- Two TibSun `min()` calls supplied the two later /Ob2 sites that make the original call operator+ 0x42ADD0 out of line (Repair_High_Bridge_Span 0x54B560). Fix the call sequence first, then the frame.
- A variable reused as a walk cell whose address goes to an out-of-line operator+ is not merged with a later copy's stack slot. A loop `if (flag) { if (++n >= 4) return; } else break;` gets its own epilogue copy (Scout640).

## Loop-invariant step values (Scout645, 2026-11-03; lab in build/class-work/Scout645/lab/)
- In a loop that stores to an address-taken local (a walk Cell), VC6 hoists the X/Y values of `AdjacentCell[step & 7]` into registers only when `step` is a `?:` of two constants; it tracks the select's value set. When `step` comes from an if/else diamond (`if (c) step = S; else step = E;`), or from a load, call or bitfield, it hoists only the address and re-reads both members on every pass. The diamond is if-converted after the loop optimizer, so it emits the same `neg/sbb/and/add` bytes as the `?:`; only the loop body tells them apart. `int step = E; if (c) step = S;` keeps a branch instead. This gave Destroy_Train_Bridge_Connections 0x553570 (61.84 -> exact) and Repair_Bridge 0x555A60 (63.60 -> 99.75). scan.py lists other original loops with a hoisted address.
- One named local re-read before each test breaks a this/parameter register tie (TechnoClass slot 174 0x6C1380, Scout644).
- VC6 reuses an incoming parameter's stack slot for a later temporary once the parameter is held in a register for the rest of the function (0x553000 `dir`, 0x5539B0 `cell`). If ours gives the temporary its own slot, the parameter is probably not kept in a register.
- Membership tests as plain loops with a `found` flag and the target on the left (`target == list[k]`) thread the original's branch; an inlined ID() compared with -1 does not. Reading `T *item = list[i];` before the value test in a loop over local vectors hoists both Vector pointers and stops VC6 turning the loop into a countdown (TechnoClass 0x6D4400, 72 -> exact).
- Commutative 16-bit Cell sum operand order flips with the function's count of named locals mod 8; position does not matter, a local that is copied away does not count, and declarations before the function have no effect (Scout648, Scout650). Survey an operand-order residue with a probe `Cell probeN;`, then find the natural local; unused probes must not land. `wchar_t *wname = ...` before each call fixed IPX Service's function-wide register rotation.

## The per-function operand tie (Scout651, 2026-11-03; lab in build/class-work/Scout651/lab/gen4..8)
- A commutative tie flips on one phase of key = T + offs mod 8, and the whole compile, frame and registers included, repeats with period 8 unless the /Ob2 budget moves. T counts parameters and referenced locals in any scope, c1 temporaries (a `(Cell)` cast, `f(a+b)`, assigning a Cell return), and one per distinct field of a local struct named directly (`walk.X`). T does not count never-referenced locals, statements, calls, statics, earlier declarations, or one-return inlines such as Facing_Add. offs comes only from inline expansions earlier in the source text; layout does not set it, so a block laid out after a statement can still be written after it. Survey with dead locals and dead inlines; dead probes must not land. The c2 structure behind mod 8 is not identified.
- `Delete(T(id, false))` builds the temporary in the argument and schedules its store as the original does; a named local with the same ctor does not (0x566C30).
- Two Cell-sum mechanisms (Scout652): X-type sites follow N mod 8; Y-type sites ignore N, dead probes and `(Cell)` casts and flip by parity along the function, with each preceding wrapper result copy. Symmetric edits to two families cannot flip only one; an asymmetric source is required (OverlayClass Mark 0x5DA970).

## Locomotion Process and While_Moving forms (Scout654, Hover 0x4FBFC0, 0x4FCBC0)
- A named `int const &result = ok;` used for the first test stops known-value threading of `ok` past later tests. Only a named reference does this; an inline with a const-ref parameter or a value copy does not.
- An X,Y-only copy of a moved Coord is a Point2D move step: `TPoint2D<int> moved = ...; coord.X = moved.X; coord.Y = moved.Y;`. The dead Z goes and the frame comes right.
- A helper that takes the exit coordinate by reference and reads `count` inside, before its call, shares the register the way the original does; the same read in the caller does not.
- An unreferenced row after a switch table needs its predecessor's extent on record, so it lands one round later, with its definition inline in the predecessor's draft for that round.
- Natural free /Ob2 sites that make As_Cell and operator== refuse inside Start: Under_Bridge, Abs, Object_Coord accessors and TibSun's Is_Complete_Turn with its operator- and operator>=. No pads were needed.

## Key probes, refined (Scout653)
- A k probe moves only sites after it, which narrows the earlier "position does not matter" claim. `int q; q;` is a pure T probe with no IL; `int q = 0` also moves S and hits budget flips.
- Copy-propagated locals add nothing to T; `(Cell)` casts do.
- A site stable over every k is an initialisation-order problem, not a key problem: try moving each `= 0` first (0x5629D0 went 82.86 to exact with `int found = 0;` before `xx`).

## Constant webs and Coord differences (Scout655, Ship 0x676F60)
- `(Object_Coord(LinkedTo) - dest_coord)` gives `mov esi,edx`; `movement + Object_Coord(LinkedTo)` gives `mov ebx,edx`. An unexplained register copy around a Coord difference is usually one more inline level.
- A cached constant (-1 in edi) is a conflict rule, not a type rule: compare types do not detach it, but a real pseudo at the difference peak or live across a call evicts it. Constants compete: a second zero use at the head caches zero in edi and moves -1 to ebx.
- TibSun's Point2DStruct: `Point2D(Point2DStruct const &)` built through a nested call reads Y first. `(double)X*(double)X...` Length gives the original FP order.

## Inline budget levers (Scout656)
- `Cell temp(first);` in a small local swap helper is a charged site; `Cell temp = first` is smaller and misses the window. `current.X++` instead of `+= Cell(1,0)` removes sites, lowering N so a larger early charge fits.
- An inline member-wise operator= makes a struct assignment a charged site with no code change. Static helpers are free sites that only raise N.
- The first nested accept can have zero margin: one added site anywhere later flips it, even a spend probe, so the charge must come from existing sites or helper sizes.
- One shared int across disjoint loops gives a shared frame slot; block-scoped locals do not. Naming a count before a call lets `add ebp,0x30` coalesce with the dying pointer. Two side steps written the same way (`facing - 4`) CSE as in the original.

## Frames, FP and statics (Scout657)
- Frame order follows object size: an 8-byte Point2D sorts before 12-byte objects, and a `CoordStruct delta` with Z dead ties with them (0x608440). An inline value helper such as TibSun's `Random_Double(a, b)` moves a `fild` temp into the first-dead argument home; a named int does not.
- Register setups before pushes in a free function mean `__fastcall`, even with no callers (0x53F490).
- Inserting a function with local statics renumbers later `$S` and `_$E` symbols, which shows up as "Unsupported .bss" and "Unaccounted code". Newly emitted inline slots need @refs too.
- To break FP product CSE, use casts in the first sum and fresh double locals in the second; casts or locals in both sums CSE the squares. `double angle = a; angle *= b; angle *= c;` keeps operand order and stops the `fst` forward.
- `dir += x` then `Normalize(particle->fc)`, not `Normalize(dir)`, gives fstp plus reload. `fld st0; fld mem; fcompp` needs a float-typed value and the limit read through an inline returning double.
- T-phase interaction: naming a local can fix a sum order and move a later tie; dropping another referenced local restores it (0x60C050).

## Loops and charge (Scout658)
- TibSun pointer walks can be VC6 strength reduction, so write the real index loop. A vector used in the loop is read before the guard; one used only in the guard sinks.
- A non-inline callee near the 175 cap gives a narrow IL window: more charge per site, and two more locals stop it expanding at all.
- A local helper taking the record and a const& gives a charge without a global operator= changing other rows. Naming values in a helper raises its size, so a later ctor site can be refused (0x565E20).
- `rowx += count; x = rowx` rotated three long webs in 0x563D80.

## Byte reads, blend loops, wparam (Scout659)
- A bool at a 4-aligned struct offset read through the struct object gives `mov ecx,[x]; and ecx,0xff`; the extern bool alias gives `xor; mov cl`; offset +1 is a plain byte read.
- Blend loops: compute `dest = &buffer[out]` inside the loop, write `int in = y*pitch + start_x` before the branch, and `out++; in++` at the bottom with `x` only as the counter. That puts the `lea` after the guard and gives the original induction order (0x68CF90 went 84 to 99.55).
- `unsigned short code = wparam >> 16; if (code == 0)` gives `shr; jne`, not `test reg,0xffff0000`. `int value = (unsigned short)(wparam >> 16)` plus a second `(unsigned short)(wparam >> 16) == 1` keeps wparam intact.
- Hypothesis: scratch registers rotate eax, ecx, edx and the rotation persists to the function end. Code-free temps did not move it, so adding a wrapper is not a reliable lever. Declaration order fixes store order but all six orders left frame slots unchanged on 0x6340F0.

## Y-sum parity and small forms (Scout660)
- Y sum parity ignores k probes. A named pop slot (`CellClass **slot = &stack[count]; cur = *slot;`) plus `visited[..]++` flips it, `= 1` does not; known-zero threading keeps the `++` store a plain `mov 1`.
- A register plus a write-through home can be two variables (zoneptr/zonerow, like TibSun's x/rowx). A pointer assigned before `1 << n` lands in edx because ecx holds the count. `Rect bounds(0, 0, w, w)` after the other inits delays `xor ebp`. `walk -= Cell(1, 0)` gives `dec word` plus a rewrite of the other coordinate. Writing Cell arithmetic through the real operator- raises the /Ob2 charge at the natural place.
- Rewriting a low draft to TibSun flow or correcting it against the disassembly pays more than variants (0x564290 +24, 0x569320 +35).

## Free sites and helper size (Scout661)
- TibSun's one-line `Get_Cell_Data` is IL <= 40, so it is a free /Ob2 site; a long cast form was charged at every use, and that alone flipped a loop Insert inline (0x586340). Inline decisions are monotone in the helper's size.
- `float &first_key = nodes[0].Key;` fixes store order, as in Create_Resource_Patch.
- An inlined copy can differ from the out-of-line row: Grow_Water's score copies use TibSun's RMG_RANDOM_DOUBLE2 order, while 0x582970 keeps `weight*heading+rand*jitter*unit`. A separate inline helper fixes the fxch family.

## Layout, loops and refusals (Scout662; tool Scout662/t/fa.sh + fm.py prints a frame map with reference counts)
- Frame slot order follows reference counts. A join statement sinks arm tails but drops the variable's frame refs by one.
- `switch (found) { case false: S; break; default: F; }` lays F first with S earlier in source; plain if/else and goto do not.
- `for (;;)` and `do ... while (true)` rotate the loop, `while (true)` does not; an inlined `if` in the head stops the rotation.
- Reading a field twice keeps a one-use pointer local alive while CSE still gives one load.
- One extra inline depth moves a nested refusal: an accessor at the same level as 0x54FA60 took 0x566340 to 18 of 18 calls.

## Threading and slot weight (Scout663)
- `if (placed && success)` with a named bool keeps `success` in memory, because threading would have to cross the placed test; it also fixes block layout.
- `while (queue.Count != 0) { if (queue.Count >= 1020) break; ... }`, then the drain loop, then `if (processed > 1) return true; return false;` gives the shared false tail through threading.
- A rotated top-register tie unmoved by k probes was init order: `int attempt = 0` after the random offset.
- Rows accepted in another population can expand through file-local `inline` definitions in the draft, with no allow_split.
- Stack slot order is weighted by references that survive to final code; code-free references do nothing.

## Cross-jump and callee-saved swaps (Scout664)
- Reading both coordinates of a const& into named ints before the arithmetic keeps Y in a callee-saved register and can flip a whole-function callee-saved swap (0x566340).
- In a cross-jump the first copy in layout stays unless a later one falls into the join. Scheduling runs after tail merge. A rotated loop, or a second call at the bottom, adds one frame ref (the copy's lea) without changing the tail. Loop-bottom tests known true fold before tail merge, so the join block stays empty.

## In-place Cell arithmetic (Scout665)
- `tail += Cell(a, b)` and `bias -= Cell(...)` in place of TibSun's field assigns fix eax/edx choices, the literal `mov word [m],0` and the zero CSE; the unused `Y += 0` keeps the temp live.
- `short offset = down ? forward : -forward` replaces TibSun's `backward` local. Recomputing `second.Y - first.Y` instead of naming height keeps abs in eax and gives `lea eax,[ecx+1]`.
- TibSun's int margins are needed on the Plan rows: Rect margins reach shape 100 with the wrong frame order, and int margins also flip the operand tie.
- Correction to the k-probe note: a referenced local (`Rect const &area = rect`) flipped a `[rect+8]/[rect]` load tie that k probes did not.

## Labels, duplicated tests and RMW (Scout666)
- A label's return block moves to just after its last `goto`, even one that folds. Gotos before the last site share one block; plain `return`s after it get inline epilogs.
- Source can duplicate a test: giving each distance arm its own `if (range > 0 && dist > range) return false;` took 0x6C5570 from 80 to 91 and fixed frame slots and ebp.
- 3D `fild` order depends on the key: `double y = c.Y` first, or any extra referenced local, gives Y,Z,X.
- `*x += y` uses three instructions when a scratch register is free and `add [m],r` when none is, so an RMW mismatch means a register web difference, not a statement form. High-byte tests always load a register, so a lone read can look like a CSE web.

## Refusals by counting, constants and self-copies (Scout667)
- To refuse a ctor, count the inline sites after it: survey with throwaway `Nop()` sites, then replace them with real one-line helpers, or move IL into helpers to lower the root budget. Real rows defined later in the unit still inline (Map_Clamped_Gaussian).
- `double const &h = data.f; data.f = h;` keeps a self-copy as integer moves; a plain self-assign vanishes.
- One shared `tries` int gives the shared frame slot. A named `position` before `Map[]` fixes an eax/edx tie.
- An implicit `DynamicVectorClass<double>` needs an @ref for each emitted COMDAT.
- A small `differing_bytes` can be a wrong constant binding the score does not show: 15.0 exists at both 0x7a5398 and 0x7a5ce8; cmp.py plus report.json find it.

## Scratch rotation and duplicated statements (Scout668, 0x6C9260)
- Scratch registers advance round robin through eax, ecx, edx; ecx is skipped when reserved for `this`, and al byte loads do not advance it. This confirms Scout659's hypothesis.
- Tail merge runs after register allocation, so a cross-jumped copy still advances the rotation. If an if arm ends in `jmp` and the register sequence after it is shifted by one, a statement is duplicated in both arms. That took Can_Fire from 82.58 to 96.77 with the land test in each arm.
- Which arm uses `return 5` and which `goto ILLEGAL` picks the surviving copy. Nesting the rest in `if (weapon != 0) { ... return 0; } CANT: return 6; ILLEGAL: return 5;` keeps CANT last with no folded goto.
- A memory `test byte [m],imm8` of a parameter changes the register piece of its later refs.

## Threading, tails and constant registers (Scout670)
- `int limit = f; if (f <= 0) {...} if (limit <= 0)` keeps both tests; two tests on `limit` thread away.
- An inlined real row shows up as one shared cross-jump tail. All four case tails merged only once a combined `||` return was split into two ifs.
- `while (true) { ...; k++; if (k >= 3) break; }` gives `jge out; jmp top`. A plain named temporary (`int id = over[i];`) moves the scratch rotation by one.
- 46 repeated `X = -1` stores put -1 in a register, and later uses go through it, including inline strlen; pushes alone do not.
- Dropping named locals lowers S and can stand in for one more inline site.

## Region and ramp forms (Scout669)
- `(second-Cell(span,0)).X-first.X-5` through operator- keeps the word subtracts on X-field rows; North also needs `bias.X =` rather than `bias +=`.
- `Rect rect2 = rect1` gives register copies. `for (; tries < 200; tries++) { if (result) break;` keeps a head test that do-while rotates away. A single flat do-while with `||` restores frame and index CSE.
- `if (fail) x = false; if (x && y) {...}` as two statements stops a cross-jump. Repeating `Is_Valid()` in both arms keeps a second test that nesting threads away.
- The block scope of one Cell can decide constant caching across a whole function, so test scope before constant probes: `Cell end` declared in each loop body took 0x587330 from 78.56 to 99.06.
- Unused file-local inlines are not budget sites. Count with Nop probes, then replace them with real helpers.

## Forward substitution and threaded flags (Scout672)
- Tree forward substitution is block-local and runs before threading. A local defined in the block before a known-result flag test stays a web, even though threading later merges the blocks: `bool valid = false; int first; if (a && b) { first = start.X; valid = true; } if (valid && end.X - first >= 6)` gives a right-operand-first `sub`. Helpers, casts and negations all normalize to one tree.
- Rotation model: pure eax/ecx/edx rotation where a register still live as a later operand's source is skipped.
- Twin arms need not share a form: each read order is what the rotation at that arm needs (0x582FD0).
- A read through inline `Get_Cell_Data(cell->MapCoords)` keeps the second Y read uncached and the cell pointer in ecx.

## Argument hoists, tails and local statics (Scout671)
- A call inside a ctor argument hoists the whole argument before the pushes; an inline wrapper hoists only the call (0x47C3A0 went 83.85 to 98.91).
- A row written out with loops can exceed the auto-inline cap; its form with helper calls inlines into later rows.
- `lowcolor = X` in each arm plus one `highcolor = lowcolor` after the if/else gives the shared tail; `highcolor = lowcolor = X` does not.
- In a function-local static table, leading constants stay in .data and everything from the first non-constant element on is stored by code.
- shape_file.hpp in a unit without an empty rect row needs SHAPE_FILE_EMPTY_RECT, or the unit gets an extra initializer and acceptance refuses .CRT$XCU.

## Statements first, doubles and literals (Scout673, 0x57ECF0)
- Fix statements first: Seed_River's frame and `this`/zero registers came right on their own, and slot packing followed reference counts.
- A hand-written copy of an inline shows as left-to-right evaluation and a plain variable pushed as ints.
- A second named double keeps a value on the x87 stack (`fst m; fld st(0)`). `fst dev; fadd lo` versus `fstp dev; fld lo; fadd dev` follows declaration order of dev relative to lo.
- A constant left of a compare after folding needs the row written `mean-deviation > maximum`. The same double at two addresses is an extern const double. A dword load before a byte store needs a named int.
- A 1 ulp wrong literal scores 100 but fails acceptance with "Unsupported allocatable data section"; check literals with Scout673's rd.py.

## Second-site inlining and facing ties (Scout674, 0x4F4070)
- A wrapper one level down moves a callee out of line at that site only; it was the only form that did (Scout642 had ruled out charged units there).
- `int n = 0` placed next to a loop init coalesces the zero with the index, which put the index in memory as in the original (73 to 96.57). Reusing locals across blocks fixes frame slots. A live named local holds a register across an arm, so dropping it matters.
- diff_candidate scores unbound string literals as fine but acceptance refuses their .data: rows with strings need the @ref, and /FAs gives the mangled name.
- Constant-facing tie: the first two distinct facings give `add dx,[global]`, the rest `add dx,[esp]`; with three distinct the set decides, and sets containing 0 or 7 stay all global.
- `T result(rect1)` is not the same as `T result = rect1`. A false epilog copy whose next statement is adjacent is removed; one whose next statement is far away stays.

## Case order and spills (Scout675)
- Switch source order follows TibSun (E, W, S, N on Waterfall), not numeric case order: reordering alone took a draft from 22.55 to 50.47.
- `mov byte [eax],0` beside a zero cached in ebp is forced, because ebp has no byte form; it is not a separate statement.
- A spilled pseudo shows as defs `lea ebx; mov [m],ebx` and reads `mov eax,[m]; add edi,eax`. If the original spills a pseudo ours keeps in registers, look for a statement diff first: Seed_River's equivalent came right only after its statements did.
- Arms must start with a differing statement, or identical X/Y stores hoist above the `if`. `for (int side = 2; side != 0; side--)` gives the `jmp` over the loop-top `xor`.

## Dead slots and statics (Scout676)
- `Cell x = Cell(0,0)`, unlike `Cell x(0,0)`, leaves a dead temp slot, which made the 0x4F03C0 frame size exact.
- Early Adjacent_Cell sites refuse op+ through R//N while late sites inline it, so in-function site order alone explains mixed call and inline sites.
- A function-local Cell table with an empty atexit thunk implies an element type with an empty dtor, built from Cell temps; the frame carries one temp per element.
- An inline helper taking double parameters fixes int-to-double evaluation order that an int-parameter helper gets wrong. A reused byte slot can be one bool reassigned.
- Gap: frame order follows sharing groups, not single-variable reference counts. The Study42 sort rule did not predict the 0x4F03C0 layout.

## Promoted temporaries and CSE rank (Scout677, 0x57FF20 from 58 to exact)
- `Rect pre(0,0,0,0)` then `pre = Rect(...)` in each arm makes a promoted temporary, which decides which field pseudo spills; field assigns do not.
- Repeating an expression instead of naming it makes a CSE temp that ranks differently from a named local, and that decides which pseudo wins the register. `x_offsets[direction / 2]` twice with no index local gives the `shl eax,2` CSE.
- `Rect a = src; a.X += 1; a.Width -= 2;` gives `inc` and `sub r,2`; ctor arguments give `add r,-2`. `center = Point2D(a, b)` fixes read order. `base + Cell(-1, 0)` and `base - Cell(1, 0)` differ.
- Rows ending in switch tables need table-inclusive body_bytes.

## Flag reuse and aliasing (Scout678, 0x4F2350 from 88 to exact)
- `flag = !(a && b && ...); if (flag) {B} else A;` places B after the next unconditional jmp and lets A fall into the join; plain `if (!cond) B else A` normalizes and does not move it. Scout678's scan.py lists matched rows with out-of-line arms that jump back.
- A store through a reference blocks later loads from scheduling above it; a direct this-member store does not.
- Aliasing is flow-insensitive: an address-taken local keeps store order against pointer loads even when the address is taken later.
- The threader sees through named bools, copies, inline helpers, joins and De Morgan forms; only a path with the flag unknown keeps a test.

## Frame maps and slot sharing (Scout680, 0x4F03C0 from 63 to exact)
- Scout680's fa.py (a /FAs frame variable map with ref counts and first references) and rm.py (raw original-to-ours slot map) replace blind frame hunting.
- Slot sharing groups reveal source objects. `Point2D delta` with field assigns replaced two ints and explained `neg; neg`: X stays in memory, Y is forward-substituted. Wrapping a body in `else { }` lets a local share a temp and changes a static's mangled scope. Function-block address-taken objects overlap everything in the block.
- Tied temp slots came out right once one temp's ref count was right. `Map[Adjacent_Cell(...)]` without a named cell fixed registers.
- A member rename must use mangling_rewrite: a plain `renames` entry leaves symbol_prefix stale.

## Second frame sort, ternaries and hoists (Scout679, 0x529870 and 0x6D4920)
- Above about 0x80 local bytes a second sort orders slots by density (summed refs of the sharing vars / size). All-tie behaviour: for each lo, mid = lo + (hi - lo) / 2, swap A[lo] and A[mid]; lab/sim5.py reproduces N=35, 36, 37 and 46. Its input is the first-phase order (size, refs, last ref), so a char array's declared size inside its 4-byte rounding changes key order with no code change (`suffix[10]` vs `[12]`: 95.09 to 99.75). Test frame ties that ignore declaration order with array sizes.
- A function-scope buffer overlaps a pre-loop temp, so two loop temps share a slot instead.
- A ternary of named int locals (`i < n ? full : empty`) stays a real conditional until const-prop, so the setcc runs before the arg temps; constant arms fold in place at the push (60 to 91).
- `dec` after a loop guard means a hoisted value: write `for (j = rows - 1; ...)` inside the outer loop, not a precomputed count.
- Commutative imul order can flip on an unrelated temp elsewhere in the function; source operand order does not reach it.
- diff_candidate shows nothing for what acceptance refuses unless bound: the `""` literal (.bss COMDAT), every string, vtables, ??_G, GenericNode and ??1INIClass COMDATs, and `_$E`/`$S` shifts in later rows. Scout679/cs.py lists code sections with no ref.

## Hidden results and budget sites (Scout681)
- `lea ecx,tmp; push y; push x; call` with no result pointer pushed is `__fastcall` with the hidden result in ecx and a by-value struct on the stack; it looks like a thiscall ctor.
- `bool techno; if (p != 0) { techno = p->IsTechno; } if (p != 0 && techno)` explains a dead byte store.
- Double locals inside an inline Length hoist ahead of the rest of the expression and give dot-before-sqrt order. An inline Percent_Chance reads the Rules value before calling Random.
- Coord_To_Pixel with its result ignored expands with the compares dead; a site's depth decides which nested callees stay out of line.
- Point2D-local sums (`Point2D offset(0,2); a += offset; b += offset;`) supply pending inline sites and emit nothing extra. Find the count with Nop probes, then use real statements.
- The Print_CRCs counter depends on which real declarations land with a header change: over one header, k=2, 4, 5, 7 extra decls were good and 1, 3, 6, 8 bad.

## Constant webs by threshold (Scout682, Ship 0x676F60)
- Constant webs compete by use count, not by a pseudo at the peak (this corrects Scout655): one more zero use at the tail makes `xor edi,edi` win, which flips the head immediate and the edge defs. A literal 0 one inline level down counts; nesting it through a helper leaves a local `xor edx,edx`.
- A named `CoordStruct partial(0,0,0)` is block-live, and that alone fixed three slot groups.
- `double x, y, z` in that order with `x*x + (y*y + z*z)` gives X,Y,Z fild order.
- `Point2D offset = ptr[..].Offset` direct-init reads X first; assignment reads Y first. The right operand of != is evaluated first, so `Cell here = pos.As_Cell(); if (here != head.As_Cell())` gives left-first order.
- Scout682's om.py maps each frame object to its original slot, with push depth corrected. scan.py runs a source toggle across all 8 T phases.

## Label locals and inlined members (Scout683)
- A 4-byte local sorted into the 8-byte group is a Point2D with a constant field (`Point2D offset(0, rect.Y + 1)`), and `pixel - offset` supplies sites.
- A separately named pointer plus a repeated expression gives a CSE temp, so the pointer spills at once.
- A charge of about 54 to 130 before a site splits depth-3 sites; it must sit where it does not disturb argument evaluation (a wrapper on Fancy_Text_Print is exact, one on CC_Draw_Shape is not).
- A member with "no callers" may be inlined: WM_CHAR is really `if (flag) Put_Char(wparam)`, which alone explains a last-site call. Check such members before adding pending sites.
- A duplicated case tail can be fall-through. Mixed `jl top; jmp tail` is a for-loop with a guard, not `while (true)`. TibSun's `-30 + pixel.X + 30` is really `pixel.X -= 30; point.X = pixel.X + 30`.

## Frame placement and address-taken order (Scout684, Ship 0x676F60 from 86 to 99)
- Frame objects are placed in descending last-ref order, newest compatible slot first. One named `Cell gate = c.As_Cell();` made a temp share a slot and fixed the frame size.
- An address-taken local's store sits ahead of later reads, forcing a copy: `Cell a0 = ...; Cell b0 = ...; Cell newcell = ...; if (a0 != b0)` keeps the reads first.
- T phase depends only on the total count, not where a local sits, and the distance between two sites matters, not just the total. Identifier renames change nothing.

## Tactical forms (Scout685)
- TibSun's `LONG x, y` with `(int &)` casts raises S just enough for one more inline site, which merged a whole block. `-1 - 15*h` puts the product in a fresh register: name both products before the second call.
- The field choice decides which operand `add` writes. A CSE reload on an edge means an operand-order tie made a word load available from a known dword; fixing the tie brings in the reload and the rotation together.
- A named pointer with an unnamed `ptr->Type` CSE fixed an arm-by-arm rotation; a named `type` did not. Slot sharing across sections exposed one reused pair (`start`, `dims`): 65 to 93.
- Nested expressions in an argument can refuse where a named `Cell cell = ...` expands.
- `bool inrange` set in both arms keeps `setle; test; je`, and the tails cross-jump. `bool clear = f() == 0; return clear;` gives `test; sete`; plain `return f() == 0` gives neg/sbb/inc.
- Right-associated `X*X + (Y*Y + Z*Z)` reaches the x87 order; named doubles and left-associated forms do not. Promoted double locals keep the same order under any spelling.

## Address-exposed joins and copy order (Scout686, Ship and Drive to exact)
- Y and Z reads hoist over an X store only when coordinates come through a local pointer; a repeated member gives the original order, as its CSE temp keeps the struct copy in order. A copy from a CSE temp also survives copy-prop (`lea eax; mov ecx,eax`).
- `mov esi,eax; test esi,esi` needs the join variable address-exposed: `T *object = cond ? a : b; T *&ref = object; T *occupier = ref;`. `T *&`, `T * const &`, `T **p = &o` all work; inline reference parameters fold away. `mov R,eax; test R,R` is the default only after calls.
- A `do` head with a same-condition bottom threads away before copy-prop. T phase is exactly mod 8.
- Scout686's mini.py with mi.sh compiles a small standalone file with /FAs in about 3 s; it reproduced both residues outside the 5.7 KB function. Reduce to a small test when a residue survives many variants.

## Y order and control flow (Scout687)
- Y operand order can follow control flow, not T: `if (range <= 0) continue;` plus a `for` gives scan-first; dropping the guard so the `for`'s rotated guard does the `jle` gives adj-first. T-only probes never reach Y.
- `Point2D point = Point2D(a, b)` keeps the point in the frame; `Point2D point(a, b)` promotes it.
- A named `CoordStruct coord = bptr->Coord;` made 0x6AA300 exact.

## Hoisted loads and early returns (Scout688, Start_Of_Move)
- A member load used in an expression with a call hoists over the call, and that web can take the register the original gives another value. A named reference (`CellClass const &here = Map[...]; here.x + (...)`) fixes it: 62 to 77.
- Inline sites go monotonically with N: one form at seven sites gives refused (ctor, Length), then refused (ctor), then none.
- A pure temporary shares a dead slot and can fix the frame; a named Cell never does.
- `if (!(a != b)) return false;` lays the block far and cross-jumps. `A || B` return goes far; `A && B` stays inline. `if (!ok && !same) { Y; return false; } T; return true;` gives one block order.
- Scout688's seg.py is a call-aligned segment diff that ignores frame offsets; difflib under-reports on misaligned rows.

## Depth budgets and traps (Scout689)
- TibSun's explicit Absolute plus minus can be a Coord_To_Pixel statement with Absolute refused at depth 2; a copy keeps the pixel out of memory.
- For "A in, B out" at depth, with m = b - s_parent, it needs m - s_B < s_A <= m/2. A bigger S can raise B above 1000; charging spend and adding N are not interchangeable.
- `extern Rect x;` after `Rect x(0,0,0,0);` in one TU re-emits a dynamic initializer (stray `_$E85`, refused as .CRT$XCU #2).
- Identical repeated global stores are removed as dead, so zero-use probes must write distinct array elements.
- 0x6A2900 is exact as TibSun's `Vector3 position(point.X, point.Y, 0.0)`, which explains a Z-first store.

## Threaded else and exposed tests (Scout690, Start_Of_Move twins)
- Dropping `else nextface = facing` lets threading produce a far `jle`.
- A stop copy without `xor` needs an address-exposed test: `bool found = ...; bool &result = found; if (!result) {... return found;}`. Plain `if (!found)` folds to a constant and merges with the other site.
- A two-arm `if (train) cando = 0; else if (crusher...) cando = 0;` fixed a join reload and cleared several rotation residues at once.
- `FootClass *unit = LinkedTo;` before a test explains a load ahead of the test. A scoped block around a named `CoordStruct center` fixes evaluation order and frame slot.
- A fild order of Y, Z, X comes from a rotated Length with declarations y, z, x. An inline chain's symbol depth counts toward T: a rotated helper needs the same depth as the plain one. Removing named locals is not always the inverse of adding probes.

## By-value parameters and Matrix3D (Scout692)
- A by-value parameter that is never exposed keeps fields in registers (`to.X` and `to.Y` in esi/edi): write `x = CoordStruct(to.X, to.Y, to.Z);` and `Map[CoordStruct(to)]`. Field-written copies give frame misses (Jumpjet Move_To 35 to 94).
- `f(CoordStruct(cell))` evaluates in place; `f(Cell_Coord(cell))` hoists before the pushes.
- Draw_Matrix: `Matrix3D transform` at function scope, `transform = transform * Get_Slope_Matrix() * basemtx * rotation;` keeps slope temps in the multiply statement. An empty `~Matrix3D() {}` stops the by-value slope helper from inlining.
- Frame order follows final-code refs: code-free references and dead objects never move it, a real extra ref does.

## Pointer copies, halving and missing defs (Scout691)
- A named `CoordStruct const &x = f(); Coord y = x;` is the only form that gives the pointer copy `mov edx,eax`; no inline parameter form does.
- Y/2 at dim+4 with Z at dim+8 means halving in place: `int x = dim.X / 2; dim.Y /= 2; int y = dim.Y;`.
- IL costs: `{}` adds none, a pointer double cast a little, a real call +4, a named local +6; a window can be 2 units wide.
- A reload on a single-predecessor edge means a missing def: `result = 5;` falling into `if (result == 5) return 5;` gives both the reload and `mov eax,5` through threading.
- `CoordStruct half = dim / 2` with an inline operator/ refuses only the second nested ctor, because the zero-divisor ctor folds.

## Declare-then-assign and slot lifetime (Scout693)
- `T r; r = f();` in an inlined helper fixes reload order across arms, and the out-of-line copy stays exact.
- Temporaries and distinct named Cells share one slot by linear lifetime. A repeated store to one slot means separate objects.
- A named copy of a returned struct adds a register copy and rotates following code; `a + (Map[c].f() - b)` removes it.
- A default-first pointer (`p = &A; if (...) p = &B;`) keeps the source live, so `p` cannot coalesce and gives a register compare.
- `Distance(Point2D(a), Point2D(b))` reads the right argument's coordinates before a virtual call on the left.

## FP past rep movs and layout (Scout694)
- A `float const &` parameter on only the first argument of an inline ctor helper exposes that temp, so its fstp stays after `rep movsd` while fld/fchs hoist.
- `fstp` then `fld Y, Z, X` then `fld st(n); fmul` comes from double locals declared y, z, x with `x*x + z*z + y*y`.
- A later row can inline only when its callee is one call deep. A false block follows the memory-last goto. Compare-chain switches lay out default, then cases descending.
- Scout694's crt.py lists $E/$S and init relocs that a local score does not show.

## Array sizes and timers (Scout696)
- A frame slot with no references can be an array's declared size inside its rounding: check accepted siblings first (`char options[132]` in 0x755180).
- Timer residues with a `mov ecx,esi; test ecx` shape come from a Value form that rereads DelayTime on the idle path; named, reference and inline-parameter result copies all fold.
- In a label group at function end, source order of the blocks does not change layout. Some sum ties are not T or offs ties: real statements added at the top did not move them.

## Selector locals and helper temps (Scout697)
- A named selector local can hold a frame slot: replacing it with `if ((a && A) || (!a && B)) { shape = a ? A : B; ... }` flipped two slots. That order ignored ref counts, last-ref, first-def, alignment and aggregate class.
- Moving two tests into an inline helper fixed frame groups; the density sort moved when one ref left a temp group. Temps in a helper appear block-lived (inferred).
- `xy + Point2D(o.X, o.Y)` reads the offset first; a copy-form `Point2D(o)` does not. Removing a named reference can save enough budget to keep sites inline.
- VC6 mangles a free `operator*` as `??D@YI...`; an @ref to it scores 100 locally but is refused at acceptance as unbound. rl2.py lists unbound relocations plan-wide.

## Web weight, narrowing and islands (Scout699)
- A copy local in one branch halves a web's weight and flips esi/edi without emitting code.
- Stepwise `x = a; x -= b; x -= 3` on an unsigned short keeps the 16-bit op on the first operand; `a - b - 3` narrows the wrong operand and hoists a push.
- A 12 B coord written only X,Y through a by-const-ref inline drops the Z store.
- VC6 moves an island ending in `jmp next` past the next barrier when a threaded xor reaches ELSE. A named struct of doubles with an inline member Length spills only the last value; scalars never spill.

## Hidden counters and regimes (Scout698, Dropship 0x4A6B90)
- ebp is never a base without a disp, so `[Data+ebp]` carries no order information.
- Some sum ties ignore T, self-assigns, plain calls and plain loads, and move only with statements that make a CSE or IV temp, even after the site: they behave like a hidden counter.
- Dead local count sets regimes almost regardless of position (0-9, 10-11, 12-20, 21+ on Dropship); probes inside one arm do not act like probes at the top.

## MIN spelled out and Point2D forms (Scout700)
- TibSun's MIN/MAX macro spelled out with the repeated expression differs from a named `last` (94 to exact).
- A zero constant takes the register of the web defined just after it unless the source assigns that web first.
- `Point2D p; p.X = q.X; p.Y = q.Y - v;` gives lea/sub and the original registers; `p = q; p.Y -= v` gives shl/neg; `p -= Point2D(0, v)` keeps lea but loses the registers.
- An ebp frame in an /O2 row plus a dword-compared global in a tight loop points to original inline asm: stop drafting.
- Low seed scores can be stale; redraft before parking.

## COM coordinates and prior rows (Scout702)
- Is_Moving_Here takes a plain CoordStruct: the conversion operator hoists X,Y,Z into three registers ahead of the test (39 to 85); `MapCoords.As_Coord()` made it exact.
- A named `bool flat = otype->DrawFlat` flipped three register webs. `Point2D point = offset() + xpoint` with `point -= clip.Top_Left()` gives the original register order.
- With /Ob2 a row in the same unit inlines at its call sites, so a missing out-of-line ctor at a site can point to an earlier row's form: one row can be exact in five forms that differ only at the inlined site. TU position does not decide this.
- `Rect rect = Rect(0,0,0,0)` versus direct init changes which temp shares a slot and splits the zero web.

## Named bools and joins (Scout703)
- `A && B` tests hoisted into named bools from named locals stop threading from dropping a useless compare. A `jne` from one chain into another chain's assign blocks is `if (Count() || p == 0 || p == 1 ...) { same chain }`, not two chains.
- A vptr reload after a nested virtual argument means a separate statement: within one expression tree VC6 CSEs `*this`.
- `mov eax,K; jmp` into `cmp [r],eax` is a join on a named value.
- Scout703's sh.py is a structural diff with registers and frame offsets normalised: the fastest first read of a new draft. tp.py + ts.sh run a T phase scan.

## First function of a TU (Scout701)
- VC6 does not tail-merge two identical tails in the first function of a TU; any function before it, even a trivial one, turns the merge on. Blank lines before it or functions after it change nothing. Check this for rows that differ only by a merged tail.
- Local constants count as locals for T: plain `const int` locals act like probes, `static const int` do not.

## Case joins and add destinations (Scout704)
- `mov eax,K` plus a backward `jmp` from a case body means source copies merged after register allocation, such as per-case `if (result < 5)` with one case falling into default; a join on one local cannot produce that layout.
- A statement adding `this` refs can flip this/cell in ebx/ebp, and any non-`this` IL in the loop flips it back, so the weight looks like refs over span.
- `else { if (!pressed) call }` gives a threaded jump past the call while keeping setne/test.
- X+Y is canonical in VC6: Y+X, split sums and named copies give the same code; the add dest flips only when an operand stays live past the add.
- A float length temp folded into its one use lifted Fire_At from 62 to 71.

## Pointer reads and negation pairs (Scout705)
- `CoordStruct base = house->BaseCenter; Coord_Distance(base, center)` gives `lea r,[member]; mov edx,r` pointer reads; the same copy written directly folds (62 to 78).
- `bool const &on = e; bool off = !on;` keeps a second flag test after a failed chain.
- The order of a virtual-call `==` pair flips once two `bool x = !y` values exist anywhere in the function; ints, compares and copies do not count.
- `double dy = -delta.Y;` fixed fstp order and a tail push order. A constant used inside an inlined body in a loop joins and hoists the web of the same constant in the outer function.

## Float lengths and evictions (Scout706)
- TibSun `TPoint3D<float>::Length` with `(double)X*(double)X` casts spills X and Y to the struct and keeps Z on the x87 stack. Sum order z,x,y comes from `double s = Z2; s += X2 + Y2;`. Unnamed int Length casts give the X2 and whole-sum FP CSEs on their own.
- A long pseudo is evicted around cold arms and reloaded later; reloads seem to add weight, so one eviction can cancel the next (inferred). TypeList::Pick turns off the count CSE, as its inline `this` hides the member read until after CSE.

## Reload order and first fit (Scout707)
- Loop-region reload order is the reverse of the symbols' first occurrence in the IL, not declaration order. A code-free reference placed before the other's definition flips it.
- `Point2D delta; delta.X = offset.X; delta.Y = offset.Y; int dy = -delta.Y;` took a row from 64 to 99.9.
- A temp's slot follows first fit: a block-lived named or `$S` result conflicts with the earlier temp and pulls an 8 B double into its 12 B slot.
- In /FAs listings a pointer load hoisted above a guard can mark an unmerged return path.

## Temps, call order and arm folds (Scout708)
- `CoordStruct x; if (a) x = f(); else x = g();` shares one return temp across arms; a ternary keeps two.
- `Random_Pick(0, X)` computes the Random `this` after the pushes; `Random()(0, X)` before.
- A named `float length = (float)sqrt(sum); return length;` inside an inline Length sinks the fstp past the next load.
- A member-style inline for a field read stops CSE across a virtual call (83 to 94).
- Per-arm `faceto = Dir_To_256(...)` keeps the `and eax,0xff` that a single assignment folds into movsx. `int facing = 0` before the first test gives a shared zero web.

## Reassignment and zero webs (Scout710)
- Reassigning one variable (`here = Map.f(here, ...)`) gives a `mov ax,dx` X copy and a shared slot; a new named Cell does not.
- Wrapping distance in inline helpers keeps Center temps block-lived; three distance sites in one `||` statement otherwise each hold their own temps (frame 0x80 to 0x54).
- `default: break;` on a switch can give the zero constant a register web across the whole function.
- Tail merging and a far earlier vptr register can flip on a local changed much later: treat these as the hidden-counter class.

## Dying locals and FP operands (Scout709)
- An add destination can come right when a call result is a dying local inside an inline: `static inline int Bridge_Height(coord, int &ground) { int height = call; ground = height; return height + j; }` gives `add eax,ecx`; direct forms stay flat.
- `double gravity = Rules->x; velocity.Z -= gravity;` gives `fld; fild; fsubp` on a Vector3 (89 to 99).
- An inline's return slot adds frame bytes and moves temps: the assigned form and the return-ignored form differ by the return slot.

## Real helpers and arm order (Scout711)
- The real Process_DD_Result with its early returns, called before `result == DD_OK`, lets threading produce far arms; hand expansion does not (76 to exact).
- `Rect area(r.left, r.top, r.right - r.left, r.bottom - r.top)` keeps a width read ahead of a flag test; a plain int forward-substitutes into the arm.
- Statement order inside an arm decides the `and` destination register. `if (flag) {arm} else {...}` lays the flag arm after the ret; `if (!flag)` does not.
- A loop written `if (cb) cb(); while (...) { if (cb) cb(); }` supplies the fourth zero use that hoists zero into a register (58 to exact).
- A spelled-out MAX with `shift = MAX(a); shift -= MAX(b);` closed a register swap. Writing `box.Y =` into a Rect local fixed a `push; sub` tie.

## Temps within one statement (Scout712)
- Two temps inside one statement or one inline conflict even when the first is used up before the second is born. A coord whose Z store is dead vanishes from code but still takes a 12 B slot.
- `CoordStruct(Point2D(call), height)` evaluates the Point2D first, against right-to-left; a by-const-ref helper keeps height first.
- A this/position ebx/ebp swap tracks final-code base refs only: dead reads, aliases and inline params do not count.
- `R|G|B` reassociation does not follow source order; it looks register-need driven.

## Phase scan first, long compare lists (Scout713, Scout714)
- A first-read tie (`mov cx,[K+ecx*4]` vs `mov cx,[eax]; add cx,[edx]`) unmoved by about 60 helper forms was a T-phase tie: run tp.py before more form variants. Rows parked before Scout651 may hide the same tie.
- A repeated return in the one arm that would fall into the tail moves the whole case past the ret, and the copies cross-jump.
- `(Cell)` casts cost frame slots. Declaring a loop counter before the value it is added to swaps which register the `add` writes.
- `bool c12 = list; if (c12)` sets arm layout for long compare lists. `x != old_x || y != old_y` after up-front copies threads away compares on unchanged fields. One if/else-if chain with one trailing call tail-duplicates it into each arm; a per-arm call merges with a `jmp`.

## Statement shapes and budget (Scout716)
- An inline's statement shape sets its IL size and so the /Ob2 budget of its callers; put a per-population macro around it when other units need the old shape.
- `if (p) delete p` where `delete p` was meant changes the tail register and the IL. `(style & (unsigned char)7) == (unsigned char)7` gives `and ecx; cmp cl`. `RGB()` folds before IL and adds no budget.
- Slot and reload ties can depend on whether a double local is an FP-register candidate.

## Add destinations and depth (Scout715)
- Apparent tail-merge copy differences can be add-destination ties on an inlined Add, with the merges following from them. Phase period can be 32 in local count, not 8, in a large function; a Point2D temp counts as 2K only for sites after it. Calls and labels do not move those fronts.
- Rows out of line at the first case of a huge function, when budget is ample, mean an inline wrapper around the statement.
- `bool const &x = obj->Bitfield;` gives a dead byte store. `CoordStruct(coord)` as a by-value argument hoists X, Y, Z ahead of `Checked()`. `jl` on a loop over a static table means an int index loop, not a pointer loop.

## comip levels and budget probes (Scout718)
- Real comip levels decide the inline budget: `_QueryInterface` with its else arm, GetIID, Attach and an inline `_Release`, with the dtor calling `_Release`. One inline source then gave expand-release, expand-ctor and call-both at three rows.
- `clsid == CLSID` through the shared GUID operator== counts as a site. Hand-expanded blocks can hide real calls: calling the real row took another row out of line and fixed three rows.
- Empty inline probes after a suspect site measure the budget shortfall in about three compiles (kp.py, thr.sh); never deliver them.

## Real helpers hiding in units (Scout717)
- A row spelling out a long inlined list may hide a real predicate seed in the same unit: calling it shrinks callers' IL below the auto-inline cap. 0x5ED180's missing budget was a real call to the unit's mask builder.
- A new row that other rows inline needs body_bytes in the plan, or the composite pass splits and those rows are missed.
- A charged helper level over `if (Count) Get(...)` keeps a first lookup out of line; a by-value key fixes key stores.

## Pending sites and op- (Scout719)
- A nested argument does not divide the budget: in `f(a - b)` the op- gets all of it. One pending inline site after op- in the same body sends it out of line; wrapper depth with single-site bodies does nothing.
- Temps inside an inline wrapper always go to shared locals. Case layout follows source order, which limits the earlier by-value note.

## Unit rows as inline sites (Scout720)
- Unit rows can hide as inline sites: 0x5E7230 and 0x5E7620 are tests expanded inside 0x5E7EB0, and in Get form they reproduce its mixed lookups.
- `T *const &found = record; if (found)` stops known-zero threading past a record test. A root-level `unsigned int key` holds its slot, so later keys take a new one.
- A missing first-lookup call can be pending sites: about 38 empty sites without a helper level, 5 to 8 with one. Row wordiness moves the charge at its inline sites.

## Rect members and FP order (Scout721)
- `Rect(-2,-2,3,3)+point` is an inline over the out-of-line sum and corner ctor. `rect.Intersect(x)` as a member supplies the 16 B result copy that a free call does not.
- Vector3 Length with `double z, y, x` locals loads the FP stack as Z,Y,X. A `double dist2` with a `(float)dist2` final use flips which operand gets loaded.
- `StageClass(noinit)` with a plain CDTimerClass member stays inline where a wrapper goes out of line.

## Later rows and real calls (Scout722)
- A row can inline a later-addressed row: 0x5EDB20 is really a callback enumeration plus a direct call of 0x5EDD30, and that depth division keeps a nested row a call.
- An arm that looks spelled out can be calls of real unit rows. Pending inline sites decide which rows go out of line.

## Double locals and by-value Rects (Scout723)
- `double angle` plus `double scaled = distance` inside inline Move_Coord fixes the frame by 8 B: the double makes a Y spill and a call result share a slot.
- An inline taking `Rect box` by value and intersecting inside gives crossed Rect slots with no named local.
- `Cell offset(ox, oy)` and fieldwise stores each fix only one add destination; a ctor for X plus a separate Y update fixes both.
- `test ah,N` where `test esi,imm` was expected means the test is on a masked value, not the raw one.

## Consumption before a dtor (Scout725)
- Missing IL can be consumption before a ??_G site rather than a bigger dtor: `int size = (wcslen(text) + 1) * 2;` plus a per-arm `next` kept the delete out of line, where an `if (p) { delete p; p = 0; }` form stopped the dtor inlining elsewhere.
- Rect ctor charges can be the root budget: which Rects are field-assigned reproduces the arm pattern. A `while (length && w > max) text[--length]` loop gives the hoisted pointer and rotation.

## Repeated calls and short rows (Scout726)
- A call repeated inside an inlined loop means the call was passed as an inline argument: `Get_Unit_Count(x.Get_All_Totals(), x.UnitCount)` re-evaluates per iteration. A row defined later in the file still inlines.
- Reusing `i` for an outer loop, rather than a separate named counter, can fix frame slot order (97.12 to 98.14).
- `Timer(0)` picks the out-of-line long ctor 0x4DE1E0 with no change to row 0x6682C0.
- `return Anims.ID(anim) == -1 ? true : false;` keeps Is_Anim_Done and Show_Credits exact where the plain comparison does not.
- A shared-header overlay can change a fragile row's inlining: guard new declarations under a macro defined only by the new source (RA2_STATS_UNIT) and run fragile_probe.
- Real functions hide behind short inventory rows; check accepted-coverage gaps (Scout726 gaps.py) and carry body_bytes plus bound_evidence.

## Charged forms of exact rows (Scout728)
- A free callee under the 40 IL limit becomes charged with one extra statement: `bool done = ...; return done;` gives identical row bytes but makes the inlined caller call it out of line. A call site missing from a caller of an already-exact row means looking for a wordier form of that row.
- Pending-site budget shows up as a region, not a count: Presentation needed a<=3 and a+b>=5 (a sites at the end, b between two named sites). One free wrapper per string fetch met it, and only `Fetch_Text(label, file, line)` kept the register ties; `(label, line)` gave 93.99.
- A block-scoped redeclaration of a local in the last else moved two frame slots. A `char *` local picked the original induction variable. `int id2 = Players[i]->ID` fixed a load order and about 50 diff rows.
- Build_Hicolor_Pixel with constant args: the original evaluates shifts r|b|g, not header order.
- Original bugs to keep: the fame test reads hallfame[i].score with i stale at 10.

## Strength reduction and reused Rects (Scout727)
- An uncollapsed `row - row_base` can be `for (int index = first; ...)` with `(index - first) * height` written twice: VC6 distributes and strength-reduces, one imul feeds two slots, no CSE of the subs. No row variable exists.
- `int length = wcslen(text); text_28 = new((length + 1) * 2);` is the Set_Wide_Text form that holds in all its users.

## Frame maps and web evidence (Scout730)
- Map real target slots against our variables (Scout730 fm.py, em.py) before permuting declarations: it finds split variables directly. One variable's last three refs were a separate Rect in another slot group, and fixing that moved the density sort.
- A function-scope Rect overlaps slots across switch cases, so a later 28-byte object skips it and takes the next-newest slot. Case scope gave no change; function scope gave the original's order.
- Stack reads from a Rect home are not proof of an escape. A non-escaped Rect with spilled X and Y has the same loads, but the allocator sees different webs: escaped reads leave temporaries that keep a value out of esi and give `lea`; spilled webs give in-place `add` and `mov cl`/`test cl,cl`.
- A zero constant web needs a use inside its range, not one that survives to final code. `master ? master->alternate_cd : false` in one arm threads a literal 0 and flips X/Y from ebp to zero. Dead `= 0` initialisers and uses after the arm's join do not count.
- A bare `return 0` cross-jumps to the epilogue of the last `return 0` written in the source, whatever the layout order, and case blocks stay in place when moved in the source. The block carrying the shared epilogue schedules separately. A single-site probe sweep (rz.py) found this where diff scores stalled at 99.91.
- `Size = Size >> 1` versus `old_size >> 1` swaps which copy gets the load.

## Reload order follows a location count (Scout729)
- Spill reloads at a join have an order. When all predecessors end in the same reload it appears to sink into the head block and the remaining reload cross-jumps, giving one head block and a lone `inc [mem]` at the tail (inferred from output).
- The flip follows a per-function count mod 32 of static memory locations named, read or written, dead reads included. Alias names for one address count separately: the key is symbol plus offset. Locals, copies, calls, new externs, folded constants, parameter reads and frame size do not count. Distinct immediates and strings move it irregularly. The commutative `|` order of Build_Hicolor_Pixel moved with the same probes.
- So a stubborn head block or `|` order can be a location count fault, not a loop-form fault: for(;;), while(1), do/while and goto were all flat.

## Dead conditional writes as evidence (Scout731)
- Some conditional writes survive early dead-code removal and change register choice with no code left in the output. In 0x5E9410, exactly two `if (kind == C) { x = x; }` give 100; one does nothing, three or more drop to a 49 regime. The target must be a threaded variable with a non-constant right side, under a condition on it. Constant right sides, empty ifs, dead reads and unconditional writes fail. Never deliver these; read one as a sign that real source has two more conditional defs of that variable, and look for those.

## Twin locals that do not exist (Scout732)
- A `linked` local in a twin may not exist. `LinkedTo->...` twice in one expression tree gives the same load, which does not CSE with earlier reads; a named local was CSE'd upward.
- `x = MIN(T, factor*T)` as the macro, with the member in every operand, kept a `fld`/`fstp` spill before the second call and a reload in the arms. An if/else or mixed ternary sinks the load past the call.
- `(0, x)` in a comparison forces a load before a later call: a quick probe for this fault, never delivered.
- A ctor out of line at one deep site while Cell conversions at that level stay inline is a level fault, not a size fault: the model (RA2_COORD_TPOINT3D plus coord.As_Cell()) had to change.
- An argument evaluated ahead of an outer call inside `new X(...)` is an inline accessor call.
- Inlined Query_From plus Attach gives the comip site with an explicit Release; a later site with the pointer known zero folds to `setl`/`dec`/`and` with no source change.
- Dropping `else` after an early `return` gives a second Cell local its own slot rather than overlapping the sibling scope's.

## Late-removed compares and loop forms (Scout734)
- A computed value stored and never used can be kept by a compare VC6 removes late. With one use `range` is forward-substituted and the store loses part of its expression; two uses keep the full value. Missing refs also shift frame slots.
- `for (; tries < 6; tries++)` with `break`s gives a plain `jl head`; `for(;;)` and `do/while` copied the head up to the first test.
- `flags & 0x100` tested twice stays a CSE temp and is not threaded; `int under = flags & 0x100` threads the second test away and spills.
- Dividing a Vector3 by a double gives fdivr with a qword zero and matches Z = 0.
- A by-value CoordStruct argument hoists X, Y, Z ahead of a virtual call evaluating the other operand.
- `!found ? fallback : Cell(x, y)` gives `lea eax` / `mov eax,[eax]`; through an inline it adds a second temp slot.
- `for (int j = i + 1; ...)` plus `i++` coalesced j and i (91.52 to 99.75). `i < start + count` rather than a named `end`, and named int offsets, fixed schedule ties.
- An inline ctor in a unit emits the vtable, so check_plans needs @refs for every slot; the failure reads "Unsupported allocatable data section".
- A ternary in an argument tail-duplicates the call.

## VectorCursor virtual operators (Scout733)
- TibSun VectorCursor has virtual `operator bool`, `++` and `--`, not inline wrappers over Valid/Next. That removes 6 pending root sites per use, so List() inlines and its charge sends the cursor ctor and operator= out of line. Took 0x72A880 from 62.65 to exact. `.Valid()` on a local object devirtualises and inlines, so it does not remove the sites. VECTOR_CURSOR_VIRTUAL_OPERATORS guards the form.
- `TRect::Set(0,0,0,0)` gives one zero web; a `TRect(0,0,0,0)` temp spreads zeros across registers (64.8 to 92.57).
- A by-value inline parameter gives a bitwise struct copy with the temp's address pushed first.
- A named block-scoped cursor leaves the ctor's eax return unused, where a temp feeds it to operator=.
- A plain vtable bound from an inline class needs @refs for every slot under the emitted manglings; the audit names only the vtable.
- Tools: Scout733 rp.py (remaining budget at a source line by binary search), cn.py (diff masking esp offsets and jump targets; raw score misleads when the frame shifts).

## Temps, slots and switch signedness (Scout735)
- `Setter(char const *)` through an implicit Wstring conversion gives each temp its own frame slot; a named Wstring shares one (90.30 to 98.25).
- `char const *a, *b` declared in a loop body overlaps a later inline's locals; at case scope they do not.
- A found path jumping past an assignment means `if (!remember) x = saved;`.
- `switch ((unsigned short)wparam)` gives signed `jg`; `wparam & 0xffff` gives `ja`.
- A temporary `(Point2D(a.X,a.Y) - Point2D(b.X,b.Y)).Length()` in an inline may overlap a caller slot; a named diff cannot (frame 0x34 to 0x2C).
- TibSun `Is_Complete_Turn(towards, by)`: the `by` const-ref temp is built before `towards` is evaluated.
- Nested `if (a) { if (b) ... }` produces a hoist that a combined `&&` does not.
- Repeated triples with depth-2 calls out of line are usually an inlined row. Check existing rows before spelling the code out.

## Cursor rows and pending sites (Scout736)
- A ctor refused at a budget of about 1596 must sit one inline level down: depth-one refusal is impossible there. A free wrapper returning the object makes its ctor out of line while later cursors stay inline.
- Postfix `cursor++` is a pending site; prefix is not. TibSun's postfix wrapper is a free site.
- Sites can have a two-sided window: 3 to 14 pending sites before the main loop both refused one inline and allowed the first of two dtors.
- Natural sites come from accessors: Get_Filename, Map::Get_Origin, Get_Play_Rect, Get_Back_Rect, INIClass::Load(file), Territory getters.
- tp.py T-phase scans also move the budget, so give the base a wider margin first.
- `(*cursor)->ID` compare followed by `T *item = *cursor;` gives the re-read of array and element (61.90 to exact).
- A hole fully covered by one normal row is skipped by gaps.py: use gaps2.py.

## __fastcall argument list order (Scout737)
- The first two dword arguments in list order take ecx/edx, and a by-value struct goes on the stack wherever it is listed. `(Point2D, Point2D, int, int, bool)` and `(int, int, Point2D, Point2D, bool)` share an ABI but differ in evaluation order. With register args listed after the structs they are set before the pushes, so struct dwords reload one at a time through eax. A call site that never loads edx means the same thing: every Planning `int unused` parameter was this.
- A local can sit in the stack home of an enregistered parameter; a "point written into the start slot" is a local, not a write to the parameter.
- Depth-2 refusals after several larger depth-1 expansions name an inlined row. A lab with extra sites at the end of the caller raises the budget rather than lowering it. Scout737 sb.py measures how many units of spend a refusal needs.
- `return f(a->x, a->y, a->z)` is free; naming the three locals first makes it charged.
- `bool f() { return a && b && c; }` emits `mov eax,1` / `xor eax,eax`, callers `test al,al`.
- An inline Length with `int x = X; int y = Y;` keeps an FP load order that a direct `this->` read flips.
- A function at the tail of a unit, such as Planning_Pixel, need not be an inline.

## Implicit operator= and zero webs (Scout738)
- Implicit CellClass::operator= stays an out-of-line call in a small caller and expands inline only in a large one (a budget effect). It copies each named bitfield with an xor/and sequence, every alternative of a union, and a struct of bitfields as one dword. Unnamed bits are not copied.
- A variable with a zero init and no re-init on its loop (`int i = 0; for (; i < n; i++)`) keeps zero in a register for neighbouring stores. `int y = 0` placed after a test rather than in the for gave a second zero web (75.3 to 80.25).
- `new` size order: `h * w * sizeof` gives `imul` first, then the lea chain.
- Copy loops by index give a biased pointer and a dec counter.

## Frame density and forwarders (Scout739)
- Frame slots sort by final refs divided by size, descending, 1-byte bools included, so bools interleave with 16-byte slots.
- An address-taken local at function scope is live from the function's first call. Moving an inline's `if {...}` to an early return puts its locals at function scope, where they conflict with a temp: that fixed a caller's frame without touching the caller.
- A body of just `return Wrapper(...)` always expands, even through an inner inline. A reference local plus a named result charges the budget and keeps direct argument order.
- Inline budgets look thiscall-sensitive: a member stayed out of line at the tail while a free helper with the same body inlined.
- Spilled variables get second-chance registers at first use after a death, and register ties flip when the refusal pattern changes: fix calls before chasing registers.

## Nested tests and row depth (Scout740)
- `if (a) { if (!b) {...} }` versus `if (a && !b)` around an inlined row changes the inline budget: `&&` at the last two of four sites took 0x685600 from 81 to 99.44.
- A byte-repeated bounds test with some calls to the same address is one inline at two depths: inline at depth 1, out of line one level down.
- Fetch_CellID() temporaries in a row explain separate frame slots when that row is inlined in a caller.
- `int ramp = ...; int base = ...; value = *table[ramp] + base;`: naming the right operand before the sum keeps the left operand's load order (75 to 98.49).
- A statement first in the then-arm and alone in the else arm is hoisted above the test with no else block, but it changes register allocation; a dead one does not.

## Free __fastcall and level helpers (Scout741)
- A "member" body at a tie, with its register setups after the pushes, goes exact as free `__fastcall`. It took zero-argument node members from 97 to exact; probe it first for any Planning member.
- A CoordStruct-derived type with a forwarding default ctor keeps ctor 0x41B630 out of line one level down, while == still reads the temp slot directly. An inline returning CoordStruct does not do this.
- Row-exact forms that refuse at depth 4: `Point2D pixel = f(coord); return pixel;`, `::Rect rect; rect = ...; return rect;`.
- A named local in a depth-1 accessor can flip the register regime: `PlanningBranchClass *branch = Branches[index];` took a row from 90 to 97. Naming `owner` before an argument call moved `lea` CSE back into ebx.
- Dead `int` probes and dead static reads moved inline budget here, not ties, so a jump in a tp.py scan may be a budget effect.

## Same-unit twins and record shapes (Scout742)
- Follow a same-unit TibSun source (smartdeform.cpp) closely before reasoning about registers. An apparent scalar-replacement fault was the record's real form: `Add(UndoInfoStruct(point, value))` with a Point2D member and assigning ctors keeps the point's home memory where the record inlines; plain X, Y, Value fields do not. Spread 58 to 99.49, Deform_RMG 65.88 to 99.52, and two Resize COMDATs came exact with it.
- A direct `cell->MapCoords` read differs from by-value Fetch_CellID(): the temp keeps X in a register, turning `sub word [slot],bp` into a register sub.
- `lat_rect - r.Top_Left()` with an inline Rect::operator- went 57 to exact; the out-of-line form spills the whole Rect and shifts the frame sort of unrelated slots.
- If/else and a ternary colour differently, and each can win in a different function. `if (Login(s)) return true; return false` keeps constant webs that `return Login(s)` loses (71 to 88).
- `if (c) SetFocus(GetDlgItem(w, a)); else SetFocus(GetDlgItem(w, b));` cross-jumps to `push a; jmp; push b`; a ternary argument does not.

## Refusal chains (Scout743)
- A temp in the by-value argument of an inlined callee overlaps that callee's locals; naming `CoordStruct coord = obj->Coord();` first took a frame from 0x44 to 0x38.
- A row refused at one site and expanded at another can be the same helper: a refused callee leaves its spend, so the next nested site expands.
- Fewer depth-1 sites after a parent let nested sites expand.
- `bool f() { return a == b; }` gives `mov eax,1` with callers on `test al,al`; `if (...) return true` gives `mov al,1`.
- `const &` aliases count toward the inline size and emit nothing. Do not use them as padding.
- A plan may replace a row in a seed population; a hand-written population needs allow_split.

## Calling convention and scheduling (Scout744)
- A function's own `__fastcall` changes /G5 scheduling across the body: `lea ecx; push eax` against `push eax; lea ecx`, `mov eax,1` before or after the pops. If only scheduling differs, probe the root's calling convention.
- Root-to-helper moves supply budget: moving k units costs 2k of root budget, plus k if charged early. Earlier sites out of line with later ones inline can be budget after all.
- Weight of a constant web drops when its uses move into a conditional block; a plain block keeps it.
- Reading a global directly in an inline, rather than through a local copy, allows threading of its range tests at the call site.
- A virtual slot called directly from a local object cannot sit in a helper taking that object by reference: evidence for keeping the loop in the root.

## Early returns and helper-owned locals (Scout746)
- `if (!a || !b) return 1; ...; Dialog next; return 1;`: the early return carries extra dtor copies, so vptr uses keep their register weight, then the copies cross-jump away after allocation. This fixes the regime that the conditional-block form loses.
- A refused inline whose result is never tested means the source discards the value: `add(x); return true;`, not `return add(x);`.
- A named local inside a small helper dies at the helper's end; a temporary in the caller gets a different order and slot.
- A WideString in the same block as an expanded inline's locals gets its own slot; `{ }` around it shares the slot.
- By-value WolArrayList arguments expand wlib's copy ctor into operator= into clear; the scalar deleting dtor is refused at depth 4 by pending-site budget.
- A zero register web reaches across a join only with `if (event != 6) {...} else { break; }` nesting; flat `if (event == 6) break;` drops it.
- Explicit `continue` right after a final `goto X` folds to `jne top` and pulls X adjacent.
- ms_message_box.hpp pulls shape_file.hpp's static unknown_empty_rect in population-4122, adding a .CRT$XCU initializer and renumbering `_$E210`.

## Real accessors as budget (Scout745)
- "Free sites" a row seems to need are usually the unit's real one-line accessors, sitting in seed rows. Spelling them out (Event_At, Stop_Type, Mission/Target, Clear_1c) made rows exact with no lab sites.
- `int planned = event != 0 ? (char)x : 0` gives `movsx; test eax,eax`; plain casts do not.
- `if (n == 15) return 2; return -1;` gives the sbb form and threads in an inlining caller; a ternary does not thread.
- `(object && techno) ? (TechnoClass *)object : 0` reproduces a direct jump past a Kind_Of ladder.
- shared/wwmouse.hpp adds a static initializer that local scoring does not show; use shared/mouse.hpp.
- At some sites empty sites do nothing but a real extra expansion flips the refusal: spend, not sites.

## Data symbol count, second confirmation (Scout748)
- Commutative `add a,b` and `lea [a+b]` operand order flips with the number of distinct data keys in the function (Scout748 read period 32; Scout749 found thresholds, not a period, up to +80 in OnChannelJoin, and position in the function does not matter). Stores, reads, address-of and strings count; function symbols and repeated symbols do not. A separate cluster follows function IL size. Dead arms of an inline with a folded condition count and emit no bytes.
- Stores before an inline memset keep their immediates: `x = 0; name[0] = 0; memset(...)` compiles with `rep stos` ahead of the stores; with the memset first the stores reuse eax/al (89 to 94, the twin's order).
- A byte-order 3,2,1,0 12-byte copy was a real by-value helper inlined, named local plus return.

## Inline depth limit and cross-jump tails (Scout747)
- Hard inline depth limit: depth 8 expands, depth 9 refuses, even the trivial placement new. Budget refusal only hits sites before the pending spend, so later sites out of line with earlier ones inline points to depth, not budget. Moving a callee one level deeper makes site 1 inline and later sites call.
- A plain function must be under the auto-inline size limit: a helper shrinks its IL and the row stays exact.
- `break` versus `return 0` at case ends decides which block keeps a cross-jump tail, and the outer `break` after an inner switch counts too (92.95 to exact on 7 KB). If a tail merges at the wrong end, grid these first.
- A lone reload that no flat form gives can be a real row inlined, with `result` from the row.
- `setne/test` came from TibSun's three-way `if (music && ...) else if (music) ... else if (!music)` with a bool local.
- `char *`-free point arrays copied as 12-byte structs have no ctor; a named double lands above the arrays at any scope (Scout749 EBolt).

## Threading and the auto-inline limit (Scout751)
- VC6 threads a bool test away when all its predecessors are constant, through inline levels and by-reference or by-value inline params. Ternary, `||`, do/while(0), goto and dead stores all still thread. Only an address-taken local stops it (`bool const &ok = H()`, `bool *p = &found`). So a surviving `xor al,al; test al,al` suggests an address-taken local that folds late.
- A row just over the auto-inline limit can drop under it through a real helper: a tail of `Close_Wonline_Wait(flags)`, or `BucketCount` read directly rather than Get_Size().
- `else` chain versus flat `if` on arms moves the cross-jump keeper and budget by a small unit.
- `calls.py` (target and candidate call sequences side by side) finds refusal patterns faster than score diffs.

## Compiled callees and web references (Scout750)
- A row compiled earlier in the unit inlines with its callee already expanded, so the callee can't be refused inside it. A fresh `inline` copy of the same body can be refused, emitting the callee at its original address.
- Flat early returns put a later local at function scope, stopping it sharing a slot with an inlined block's temp. A bare `{ }` does the reverse.
- Dead twin statements can keep a row over the auto-inline limit with its bytes unchanged.
- Whether a parameter or the zero web gets a register can come down to about two references.
- Refused inlines belonging to another population need their row moved in with allow_split, or they fail as "Unaccounted emitted code section bytes".

## Lifted helpers and hidden schedules (Scout752)
- A repeated loop lifted into a real helper inside a callee lowers that callee's cost and adds a nested spend. It took a row from 96.55 to exact and changed refusals in other callers.
- Free pending sites count, and wrapper sites weigh more than ctor and dtor sites. The budget tracks root size: 20 plain stores flip decisions.
- An `unresolved` entry in diff_candidate can hide a /G5 schedule difference: byte-compare the object (Scout752 sdiff.py) before planning.
- "Unaccounted emitted code section" names no symbol: Scout752 comdats.py lists emitted COMDATs to diff against a baseline.
- A row with zero callers and an inventory gap can be the real inline behind a repeated pattern; check gaps before spelling a helper out.

## Join reloads and vanishing compares (Scout753)
- Second-chance join rule (inferred from probes): jump-table edges keep a spilled variable's register mapping; an extra forward jump from a block without the mapping drops it at the join and the use reloads into a fresh register at the head block; a fallthrough predecessor without the mapping gets the reload at its own end.
- `T *target=attacker; if (attacker==0 && <global read>) target=0; if (target)...` leaves no bytes but keeps `target` a distinct web, so a later `attacker` use reads the home slot. The condition must be a global read: a member read folds early, and a parameter read maps that parameter into a register.
- The order of compensating reloads rotates with distinct static keys; dead reads at head and tail give the same result, so it is key count, not budget.

## Reference params and direct counts (Scout755)
- A reference param that folds directly (`In_Bounds(cell->MapCoords)`) reads through the object; a reference local reads through its pointer. VC6 does not CSE X and Y between the two. A `lea` of the field ahead of direct reads with re-reads after means this split (75.63 to exact).
- `cells.ActiveCount` versus Count(): direct member reads give `[base+count*4-4]` and `ActiveCount--` CSE'd with the index; Count() adds a copy web with `mov eax,edx` / `dec eax`.
- A repeated loop can be an inlined generator row (4-arg Clear_Region_Cells). `Fetch_CellID()` twice in one expression gives one temp slot per path; a named by-value local does not.
- `MAX(10, x)` as `10 > x ? 10 : x` gives `jge`; the reversed order gives `jg`.
- Spend position does not matter up to the first refused site.

## Later rows inline, and charged windows (Scout756)
- A same-unit row defined later still inlines, so many "local helper" copies can be real row calls.
- Refusal at a late site follows R/N: natural tail sites flip a next-to-last call, only charge flips the last site. Scout756 need.py measures the gap.
- A narrow window can come from one charged form: Get_Region with a named reference closed a 44-80 unit gap and refuses at depth 2 elsewhere.
- Moving a real expression into a helper moves budget even when the helper's charge is small.
- The real Range struct form of Map_Random_Range fixes fstp order when inlined.

## Case source order and site division (Scout754)
- Case source order is a first-class budget lever: layout stays by value for most orders, but moving one case last took a dialog from 78 to 88 in one step. Probe it before chasing IL.
- Grouping a callee under a free wrapper saves its whole charge. Spend after a site's last user is free for that user; a new site instead divides its budget.
- A small lab with a site through a free Mid behind a charged Lab measures any callee's IL to about 2 units.
- `while (BucketCount > Min)` versus `Get_Size() > Min` is a /G5 load-order flip visible in a COMDAT.
- A row emitted as a refused inline must carry its callee as an inline too.
- Two-level Remove_Head into Remove(T&,int): the free outer level lets the inner Get be refused while the two-arg stays accepted.

## By-value returns and global reads (Scout757)
- `Cell const &exitcell = f()`, binding a reference to a by-value return, gave better reads (75.48 to 77.37).
- A global read twice in one call (`Cell(Map.X, -Map.X)`) is CSE'd without field forwarding, so the temp's store and reload survive; a local copy forwards and loses them.
- `short x1, x2` in a Direction(Cell, Cell) helper gives the 16-bit load with a late movsx.
- A nested virtual call hoists the outer vptr read above the argument call; a named result moves it after the call.

## Wrapper levels and pending-site sides (Scout758)
- A depth-1 call can stay expanded however many sites are pending: an out-of-line first-site call means a wrapper level, and then pending sites flip it.
- Sites after a helper divide its budget; sites before only affect earlier refusals. Probe them separately.
- Moving a raw call into a helper shrinks root IL and so the budget: an empty probe and a real helper are not equivalent.
- `bool const &ok = A() ? B() : false;` keeps the surviving al test and puts B at depth 1.
- A back edge reload can cross-jump into the last pre-header load, so a jump landing mid pre-header points to reload order.
- A global `@ref _x=addr` in one row rebinds that symbol for every row in the unit and shows only as a single ~ call line elsewhere.

## Stack-object count and reused cells (Scout759)
- A stack-object count mod 4 flips late store forwarding and register webs far from the probe, up to 8 points on one row. A one-field struct temp counts 1; an int, a non-copy pointer or an unconstructed Cell counts 0.
- A surviving dead store, or `add word [slot]` followed by a movsx reload, can mean an address-taken function-scope variable reused across cases. `mov ecx,[eax]; mov ax,cx` has the same cause.
- A `Y - 0` from `Cell(1, 0)` keeps a temp's Y store where `Cell(x - 1, y)` copy-propagates it.
- An inline in a call's argument list moves its temps and constants ahead of the pushes, into callee-saved registers; naming it first does not.
- `if (a || b) X else Y` lays Y first and makes X last-written, so the tail keeper moves with source order while layout stays put.
- A real template inline (Random_Pick) reverses the load order compared with `Random()(a, b)` written out.
- A Cell whose last reference comes after y's takes y's slot. Temps inside one small inline share 12-byte slots; plain temps do not.

## Distance forms and tail webs (Scout760)
- A `bool const &` temp of a bitfield reproduces `and cl,1; mov [esp+N],cl`.
- Two distance forms can sit in one function: a by-value second parameter (`lea edi; mov edx,edi`, Z spilled) with out-of-line Length, and a const& difference with inline double-local Length.
- `CoordStruct scoord = source->Coord` beside a by-value `tcoord` gives a hoisted `lea` plus `add edx,0x88`; a reference local does not.
- A zero web can hinge on one zero use after a join; removing other zero uses leaves it. A coord tail web can flip on one reference near a threshold, and added references to the competing CSE do not move it.

## Loop weight and wrapper asymmetry (Scout762)
- Source loop nesting counts even when bytes do not change. `do { e = W(); if (e == K) P(); } while (e == K && !leave);` threads to the same code as a one-level `continue` form, but the extra depth raises W's weight, moving a zero web and a global's register far from the loop (90.64 to 95.75).
- An import called only through an inline wrapper reloads after a directly called one at a pre-header. A jump landing mid pre-header on a reload points to this asymmetry first; weight, declaration order, first reference, data keys and named locals did not move it.
- `mov [m],0` versus `xor edx,edx`: a by-value return helper forwards a temp field, an in-place temp keeps the immediate.
- Register webs need refs that survive to allocation. Threaded or folded tests add none; only a real loop level adds weight.
- diff_candidate can read 98.75 on an exact row when only switch table `$L` relocations differ: trust check_plans.

## Tail duplication and push depth (Scout761)
- Check push depth before calling a store dead: `[esp+0x1c]` under a live push was a function-level variable.
- One statement after an if/else can be tail-duplicated into each arm, each ending in `jmp`. A one-register rotation across arms points at this.
- `int i, j` reuse across loops fixes frame slot grouping.
- Object count is strictly mod 4 and position-independent; dead keys count per function only.

## Named call results and known cases (Scout763)
- Naming an int call result before a comparison (`int h = f(...); if (h < coord.Z)`) rather than calling inside the `if` kills a zero web and fixes temp slots and store order in the block.
- `Cell const &center = f()` moves Cell X and Y add order together; under that form dead-arm data keys flip single add sites with a period of about 32. Mixed X/Y orders are key dependent.
- Threaded outer loops do nothing: a loop level only counts with a real back edge at weighting time.
- `break` jumps from known cases thread past a following `if (result != 4)`.
- macOS: overlay folders hb and hB collide on this filesystem.

## Add orientation (Scout764)
- A trailing `mov mapped,reg` can be a spilled variable's second-chance register at a join, when the add has the other orientation. Add orientation is chosen regardless of source order and varies site by site with key and object counts; stack objects move key thresholds non-monotonically.
- Unequal forms of a repeated statement let one arm's register web move into the other arm.
- Reloading a variable at a loop head is decided at the join: without the mapping a scratch register stays free, which keeps a CSE alive.

## Twin inline templates and by-value helpers (Scout765)
- Check the twin's inline templates first: `Random_Pick` instead of `Random()(a, b)` at four sites flipped a whole tail register web (84.94 to 96.28, masked 0). Not universal.
- Separate block-scoped loop counters, as the twin writes them, fix slot grouping. Splitting `ittype` into `ittype1`, `ittype2` fixed ring add order.
- A separate search loop with `bool found`, whose test threads away, leaves the same code but changes which `return` tails merge (91.66 to exact). `if (index == Count)` keeps a real compare.
- A by-value helper parameter moves a temp's address use out of the statement, so the temp can share a dead slot: a frame 8 B short went exact.
- diff_candidate masks data: a wrong literal with an @ref can score 100.00 and only acceptance refuses it ("Unsupported allocatable data section"). Read bytes at the bound address.
- check_plans refuses a rename spec and source plans in one run. fragile_probe must run under the project Python; system python3 reads `fail` on every line.

## Frame sort model (Scout767 sim.py)
- The second frame sort is K&R qsort on -sum/size. Its input is slots ordered by size descending, then the head variable's refs ascending, then last ref ascending. This reproduces 23 of 25 slots on Explosion_Damage; use it to compute which ref change a slot swap needs.
- Length with z, y, x double locals reproduces the `fld st(0)` web with Z loaded first.
- A second assignment to a float can be a separate variable when its slot is reused by a temp.
- `lea eax; mov ecx,eax` appears with two read struct copies of one member.

## Callee conventions and threaded zero-caller rows (Scout766)
- A callee's own convention changes /G5 scheduling after the call: last stores stayed ahead of the epilogue pops only with a no-arg `__fastcall` callee. Probe callee conventions when an epilogue interleaves.
- Tail cross-jumps stop when arms end differently in source order.
- Scratch registers rotate with hidden temporaries: one named pointer local before a call cleared a 15-row rotation.
- A chain ending in `x == N ? a : 0` can be a threaded inline of a zero-caller row with one more arm.
- 0x73FEE0's bad declaration window is about -15 to +17 around that row.

## Named results and template direction (Scout768)
- Naming a call result before the next call flipped a callee-saved tie on two strength-reduced cursors (85 to exact). An extra plain call or a live read also flips it; dead reads and a conditional call do not.
- Calling one level down protects a head site from later spends; an alias helper for that call is not the same.
- Template comparison direction is per site: `a > b ? a : b` versus `a < b ? b : a` chooses `setle`/`setl` and `jg`/`jge` independently; argument order can fix a site without a second template.
- Slot grouping depends on the position of a variable's last ref: declaration order does not move it, but moving `++i` before a dtor does.

## One-reference colour edges (Scout769)
- A swap of two callee-saved colours can sit on a one-reference edge. Probe by replacing one reference with a global, site by site, or adding one read: this separated the fault from form changes in about 20 compiles.
- Reference sensitivity is live-range based: removing a variable's last use flips colours where removing earlier uses does not. Too few refs spills the variable to memory.
- Named copies after a threaded chain are coalesced; a copy between the chain and its test stops threading.
- Inlined rows can hide behind hand-expanded tails: check the unit for rows with the same statements.
- A wrong form can read high only because branch targets realigned: check loose and the row diffs.

## Tail refusal and blocks at colouring time (Scout770, Scout771)
- A last site gets all remaining budget, so added root statements only grow it. Wrappers that move real statements out of the root flip it naturally; a 2^n grid of wrappers and accessors at about 2 s per compile finds the state.
- Moving a wrapper boundary swaps two sites: refusing one frees the budget that expands another.
- A named by-value event, `EventClass join(...); f(join);`, reorders big frame slots and gives `lea esi` rather than `mov esi,eax` on the ctor result.
- Repeated stores that cross-jump to one instruction still exist as blocks at colouring time: an else-if chain and a `||` test give identical bytes but different register ties.
- diff_candidate can score 100.00 with a wrong binding; only check_plans shows it.

## Colouring-time blocks and return counts (Scout771)
- A `||` split into repeated arms produces no byte change but adds blocks before colouring, which can flip a tie. Probe with a lab `if (zz1) zz2 = 1;` in the span of one competing web. Scout769's one-reference probes may partly measure this.
- A third `return` sends an early return far and pins saves in the entry block; with two returns the early return stays inline with its own epilogue and saves sink below it.
- Mid-function `push ebx`/`pop ebx` is ordinary (244 accepted rows): treat it as an outcome.
- An int from an inline `if`/`return` at an argument position allocates differently from `x != 0` or `x ? 1 : 0`, which fold alike.
- A byte-typed non-bool parameter takes an int with no conversion; bool never does.
- diff_candidate shows truncated string names, and `@ref` with a truncated name scores 100 yet is refused at acceptance: read full names from the object's symbol table.

## Hidden accepted rows (Scout773)
- A parked row can hide an accepted row of the same unit behind hand-expanded code. Evidence: a pointer held in a callee-saved register across a call where the member would normally reload. This gave +16 points at once on a 3 KB row: sweep parked rows for it.
- `money >= cost` versus `cost <= money` keeps call order and sets `cmp` operand order and `jl`/`jg`.
- Declaration order of two spilled variables sets their reload order after `rep movs`, slots unchanged.
- `setcc; test al,al; jne epilogue` with no `mov al,1` means `return hit`, not `return true`. `sete/test` survives only while the bool is live on the false edge.
- Scout773 sbs.py: a difflib realign on register-normalised rows reads better than the aligned diff when blocks shift.

## Alternate forms of accepted rows (Scout772, Scout774)
- An accepted row can have a second exact form that matters only when inlined: a named `char *other = f(entry->Name);` kept 0x672F90 at 100 and took a caller from 89.14 to 94.42. When a row is inlined in a parked row, try alternate forms of the accepted row too.
- Right-to-left argument order explains `x++` scheduling: a wrapper reading the entry before `names++` fixed it.
- A default-ctor site after a by-value local acts as a pending site: it refuses a depth-4 callee and keeps a later depth-3 one.
- A charged site can flip a later site even when itself refused.
- Row-local 100.00 can hide breakage in callers: score caller rows before freezing a header-level form.

## This-key parity (Scout775)
- `[reg+reg]` orientation of a strength-reduced index can follow a parity-like tie on this-based memory references before the operand's first read; it does not follow T, data keys or declarations. Candidate for Exit_Object's add sites, untested.
- `int i = 0;` at the top joins the zero constant web with a loop index; `i = 0` after an inline memset splits them.
- A dead zero-trip loop still counts as a this-key where a folded arm does not.
- Inline expansion of a dtor at an early-return site can flip distant ties through its local reads: a confounder when reading orientation.
- Scout775 hid.py TARGET LEN lists accepted rows under 200 B whose normalised stream sits inside a target.

## Expression temp spills and byte arguments (Scout777)
- `if (W(current) < W(next))` with named int copies of both arguments, loaded before either call, gives the temp spill `mov edx,eax ... mov [slot],edx ... mov edx,[slot]; cmp eax,edx` (85 to 99); a named weight local does not.
- Passing a table int to an `unsigned char` param directly gives `mov dl,[table]`; a named int copy gives a dword load and `push eax`.

## Library templates and scratch rotation (Scout776)
- A hidden library template can be the missing spend: real ATL CComObject::CreateInstance and its folded FinalConstruct arm took a row from 73.93 to exact. Check for a real library wrapper before hunting labs.
- Moving real reset stores into a root helper before the first site flips later refusals by changing root size.
- A named read just before a call changes scratch rotation: allocation runs eax, ecx, edx, so a whole-function rotation can come from one hoisted read.
- `cond ? f(x) : ""` initialising a Wstring gives a copy ctor plus temp-flag dtors; slot order wants the implicit WideString conversion.
- Root sites move refusals monotonically: a deep site refused with a later shallower one accepted can't come from the root; the site lies between them.
- Moving a local class view into a header can renumber `_$S`/`_$E`, shown only at acceptance as "Unsupported allocatable data section .CRT$XCU".

## Loop exit values and member-wise statements (Scout778)
- When a pointer's exit value is computed in the inner guard (`add ebp,edx` before the loop), the source is `source[index]; index++`, not `*source++`.
- A named `int offset = ...` before an inner loop, used as `target[offset + column]`, gives `[ecx-2]` cursor code with the base calculated before the guard; a named pointer does not.
- `W/2, H/2, +X, +Y, +dx, +dy` order means member-wise Point2D statements.
- `mov edi,[home]` just before an `if` at the tail means a new variable, not the parameter reused.
- To load an array element before a virtual call, declare `int house = ...; int sum = ...` in that order.
- `if (name == 0 || *best == 0)` threads the first test past the second.
- Tool traps: `grep -v` on an @ref misses because `$` is an anchor, use -F; with two conflicting @ref lines the row-local score can read 100 while acceptance takes the first binding; a false inventory end shows as "expected_bytes 24".

## Inlined early returns and by-value homes (Scout779)
- `if (!g) return 0;` and `if (g) {...} return 0;` are byte-identical as a row; inlined, the first puts the failure path ahead of the arm (`jne far`), fixing a block layout that looked like a moved loop.
- A struct by-value param keeps param homes out of the frame pool; with int params a memory local takes an enregistered param's dead home. A target frame 16 B larger with a local in its own slot points to Point2D by value.
- `return a != 0 || b != 0;` at a tail gives `xor eax,eax` / `mov eax,1` next to `mov al,1` returns elsewhere.
- A real wrapper over the last statements moves IL out of the root and can refuse several earlier sites at once (60 to 85).
- `T *const &` on a wrapper param rereads the caller's memory local at each use with no copy register (87 to 97.82).
- The kept return tail tracks the last return in source; a keeper mid-function stays unexplained.

## comip bodies and temp contexts (Scout780)
- Giving comip's `_AddRef` a body lets budget alone call a pair of rows in one block and inline them in another (68.83 to 78.05 with Length).
- The generic `UnknownComPtr<IPiggyback>` gives the target's inline destructors with Release_Held; a specialization does not.
- `(contact==0 || proceed==true)` keeps a bool's store and `cmp byte,1`, because threading crosses only the contact test.
- Temps in `if` `&&` chains share a slot; temps in a value context or `?:` do not.

## Tail copies and the scratch cursor (Scout781)
- A single statement at a function end reached by fall-through is copied into every predecessor after allocation, so all copies share one register: the likely source of repeated final statements, including twin doubles (to 1664/1664).
- Scratch registers roughly follow a cursor across blocks: a block's first register depends on the previous block in final layout order, not source order. `if (!x) { ...; return; }` first can fix a block head.
- `else { Cell what ... }` lets a local share the first slot with earlier sibling arms.
- In tube blocks the count is read after the coordinate is built, and `CoordStruct(exit, 0)` in place keeps the Z immediate.

## Eviction forms and fild slots (Scout782)
- A one-call inline wrapper over a whole body keeps a pending callee out of line at both sites of an inlined member (70.80 to exact).
- Named `int` or `short` flags get the eviction form: a register at the arms and an edge reload. bool stays in memory in the same function.
- `(green)|(blue)` in that order evaluates blue first; `(blue)|(green)` or `|=` spills differently.
- A fild temp sits at +4 of an 8-byte double slot, explaining a one-dword frame hole next to it. A 12-byte temp can overlay 4-byte class-object slots.

## Depth refusals and slot maps (Scout783)
- A function auto-inlined at depth 2 stays a call at depth 3: one real wrapper level kept a static out of line where root pressure never did.
- fa.py with /FAs gives names per slot and vs.py gives variable to true slot with push depth removed: these found fixes on a 6.7 KB row. A top-level `coord` used by one arm plus a new local in the end block sets 12-B slot order; block-scoped `{ for (int i...) }` loops swap two 4-B slots.
- `Point2D delta` plus `double x, y` in a 2D distance puts dx and dy into a 12-B slot.
- `(b + a) / 2` versus `(a + b) / 2` flips one site's add orientation and register web.

## Dialog proc forms (Scout784)
- A whole-struct copy keeping a dead field store (`RECT area = client;`) can change who wins a register. Dead `Rect at = screen` fields appear as a surviving width store.
- An inline helper taking (parent, control) evaluates right to left.
- `(unsigned int const &)x` keys use x's own home; `(unsigned int)x` makes a temp slot.
- A helper-returned ternary as a call argument gives two tail-duplicated calls.
- `int result = -1; if (...) result = ...; return result;` gives the shared tail with eax set first.
- HIWORD's `(unsigned long)` cast gives `shr` with no `and`.
- A zero constant web ends where a variable initialised to 0 coalesces with it; declaring it earlier turns `cmp x,ebp` forms back into `test`.

## Written-out helpers and table scores (Scout785)
- A row's file-local inline helper can be written out with no byte change in that row, yet flip an esi/edi tie in callers that inline it (85.07 to exact).
- diff_candidate reads 91 or 95 on an exact row with a large table: score the code length only.
- "Unaccounted emitted code section bytes" can mean an out-of-line inline with no binding; Scout785 cov.py OBJ PLAN lists such sections.
- On aligned frames an unaccessed low dword is not a 0-ref variable, since 0-ref slots sort high. pm.py compares slot partitions independent of frame shift.

## Cross-jump exemplars (Scout786)
- Scout786 cj.py lists accepted rows with `cmp; jmp` landing on a jcc, which finds real source shapes for cross-jumps.
- Nested fall-through running to one `break` keeps this copy and the later copy jumps back; an explicit `break` keeps the later copy. `return 0` on only one of two copies blocks the merge; on both it merges to the later keeper.
- After a `Rect at = screen` struct copy, a field read through `at.Height` enregisters and drops its store, while a never-referenced field keeps its store.
- `at.Y += ...; at.Height = height;` keeps height live, so the at.Y load takes edx.
- Removing an explicit `ValidateRect; break` from an arm lets the tail copy fix that block's scratch register.

## Return registers and switch tails (Scout788)
- `mov eax,edi; pop...` at every return means `result = x; return result;`: conditional returns jump to one final block (46 to 56).
- Moving a large case last can leave its layout position unchanged while moving inline decisions. The after-switch tail is pulled up with its loop and stays attached to one case.
- A bool set true and only conditionally cleared gives the eviction reload `mov bl,[slot]`; a read-only copy folds.
- Register choice in a short block can be two things: a scratch cursor for temporaries and separate colouring for named values. A lab statement rotates only the first.

## Pending-site survey (Scout787)
- On a row whose extra instructions sit inside one inlined callee, add lab Nop sites, read the window (3-8, 5-8), then fill it with natural accessors: 87.40 and 85.26 went straight to exact.
- Inlined rows in a family supply budget a private draft had to fake.
- Dropping one inline `operator==` site in a loop frees budget for a ctor at an earlier site (94.38 to exact).
- `if (Y < -20) return true; return false;` keeps a row exact and flips `jns`/`jmp` to `js`/`jmp` in its inlined caller.

## Threading order and hoisted constants (Scout790)
- A kept `test r,r` after `add` means the block still had a label when the js peephole ran.
- A second `if (save)` stops threading only when its condition differs at IL level (`== true`, `& 1`); casts, `!!`, `!= 0`, wrappers and named copies all thread.
- Passing `&local` or a reference to an inline does not keep the local in memory once inlined.
- A constant hoist such as `mov bl,0x80` needs ebx already in use.

## Flag forms and regional colouring (Scout789)
- `bool forward = true; ... result = K; forward = false; break; ... if (forward) {...} return result;`: threading removes the test everywhere except the case with a non-constant flag, and the after-switch tail lands right after that case. TibSun's `char call_default` is this.
- `result = K; return result;` in one block folds to `xor eax,eax` or `or eax,-1`; in a later block it gives `mov eax,edi` tail copies.
- An inline boundary stops threading: `T *data = Get_Record(window); if (!data)` keeps the zero init and test; plain `Get(key, data); if (!data)` threads past it.
- Targets colour per region: a variable can hold a register only in one switch tree.

## Batch labs and store order (Scout791)
- Scout791 lab.py and lc.py compile hundreds of whole-body variants in one TU as vK functions and parse /FAs: 700+ variants of a 1.8 KB body in 34 s. Confirm hits with s.py.
- VC6 reorders stores within a block, so source store order is not preserved. A one-call `mov r,imm` hoists past exactly one neighbour in every form tried.
- Any `T &r` local inside a block moves a store ahead of memset setup, whichever store it aliases.
- In a sum with a folded if/else or ternary, the operand tree is canonicalised before source grouping: named copies and order are neutral.

## All-flag tails and cold import webs (Scout792)
- `result = K; call_default = false; break;` at every site with one final `return result` gives unfolded tails; a direct `return result` after a def in the same block elides the def into eax. Const prop runs before tail duplication.
- Replacing a by-value key `.Get((unsigned int)x, p)` with an inline Get_Record(x) removes a dedicated temp slot.
- `LRESULT r = -1; if (p) {... r = Send(...);} return r;` gives `or eax,-1; test; je epilogue`.
- `push K` in a branch before a shared call comes from two full call statements cross-jumped, not a ternary argument.
- A two-use import CSE web in one cold arm can flip a global edi/ebx colouring; cold reference counts do not.
- `if (node) return true; return false;` in a bool inline threads into `if (!Present(...))`; `return node != 0` keeps `setne`.

## Guard loops and zero stores (Scout793)
- `if (n>0) { i=0; do ... }` gives a literal guard compare on the zero web and stops a for loop evicting a memory `result` into a register.
- A zero store to a memory home right after `test eax,eax; jne` becomes `mov [m],eax` when no zero register is live.
- `i=0` bounds a zero web: a later zero use starts a second one. A zero web can depend on a store inside a loop that no longer uses it in final code.

## Neg forms and last-arm sites (Scout794)
- `x = call() == 0` in both arms of an if/else, with the next statement after the join, gives a cross-jumped `mov r,eax; neg; sbb; inc` and raises that variable's rank. A shared variable with `== 0` after the join gives `xor; test; sete`.
- `int v = f() != 1; g(v, 0)` gives `dec; push 0; neg; sbb; neg`.
- A case arm last in source supplies pending sites to earlier arms: paint last did with 2-4 sites what paint first needed 22 Nops for.
- `while (n) { if (w <= limit) break; ...; }` inside `if (n)` keeps a single bottom `test; jne`.
- Colour flips can come from register-count or graph effects, not weights: 100 extra reads were flat, dropping one named local flipped.

## Direct-member offsets and bound Unions (Scout795)
- `Point2D(x, y) - Point2D(radar.X, radar.Y)` with direct members gives X through a CSE'd `lea` and Y through `[this+off]`; `pixel -= r.Top_Left()` routes Y through the base pointer.
- A nested Union's sum tie flips when the inner result is bound to `T const &`; a by-value local adds copies and loses.
- An X-offset read through a named ref folds into the base web; a Y or Z read adds one web ref.
- First-attempt rows can hide wrong operator shapes: 73.96 to exact in a few variants.

## Position scans for colouring (Scout796)
- A lab 2-use local inserted after every statement (233 positions, about 12 minutes, state signature) finds which arm controls a global colouring when weights are flat; it found a natural fix in one pass.
- Named argument locals at a many-argument call can swap two global registers with no change in the arm's bytes; both locals were needed.

## Cross-jumped arms and induction bias (Scout797)
- A duplicated reachable else arm that gets cross-jumped still counts: it won a loop-hoisted register (82.63 to 98.70).
- Zero-store order for flags follows reference counts; a `flag = true` after an inner if/else counts once and VC6 duplicates it into both arms.
- Index-form entries bias the induction variable to the most-used field. `i = 0; if (i < count)` puts pointer inits after the guard and keeps the later count test, which `if (count > 0)` threads away.
- A named local receiving `a - zero_ext(b)` evaluates b first; the same subtraction in a condition evaluates a first.
- Direct struct members at distinct offsets let a store move past a load; pointer casts do not.

## Semantics before colour (Scout798)
- A higher-scoring draft can have wrong semantics: a variable reassigned in one arm was missed by five lanes. Read each arm's register writes against the target before trusting a score.
- Frame differences can be pure reference-count swaps.
- A position scan should cover 2+ use labs just after a call; a 1-use lab at the same spot differs.

## Member forms as spend (Scout799)
- Member `a.Intersect(b)` versus free `Intersect(a,b)` is a natural budget spend: one or two sites flip a later site's inline to a call, all three overshoot.
- Cell_Center (by-value Cell) under Coord_Snap has no ctor temp; Cell_Coord (const &) adds one plus frame and calls.
- An unused bool result of an inlined Coord_To_Pixel lets its nested pure inline vanish, so identical sites expand differently.

## Kept fst (Scout801)
- A block-scoped float stays unrounded on the FPU stack; inline helpers taking float, double or const&, and members of a local float struct (split into scalars), do not produce a kept `fst [m]` followed by stack reuse. A float read in a later block gives `fstp` then `fmul [m]`. `(float)` casts in a population row do not change it.

## Case-scoped buffers and dictionary members (Scout800)
- A large buffer declared inside one case block shares its slot with an inline temporary in the post-switch code; at function scope the frame grows by its size.
- Calling an inline WolDictionary member (Get_Value, Get_Pointer) leaves Key_Hash out of line as in the target; a hand-written Find inlines the hash.

## Frame alignment switch (Scout802, lab)
- A function that would get `and esp,-8` (double locals) drops to plain `sub esp` when one local aggregate with 4 or more scalar members (int[4], struct of four ints, short[4]) carries about 13 references. 13 references over only two members, two Point2D locals, a three-field CoordStruct (even at 19 references), four named scalars or address-taken scalars do not flip it; removing a call elsewhere can. When the target has no alignment, look for a real small array or 4-member struct local.

## Index loop versus pointer walk (Scout806)
- `for (int i = 0; i < count; i++) p[i] = f(p[i])` is strength-reduced to a biased pointer and down-counter initialised after the `jle` guard, and leaves a callee-saved register free for a longer-lived variable. A pointer walk with its pointer set before `for (i = count; i > 0; i--)` keeps the init before the guard and spills it.

## YR twin adoption (Scout803)
- Reading a member through a nested struct member (`a.b[i]`) instead of a plain member reverses the add operand order (0x630B70).
- A vector-constructor static array needs `@ref ??_H@YGXPAXIHP6EX0@Z@Z=0040aed0` plus a comment-only emission row for the element constructor (0x4B25E0); a function-local static with an empty destructor needs its `_$E` row (0x66A280).
- ra2-decomp's YRpp property reads (PositionCoord) map to our inline accessors such as Position_Coord_004f3f40(), which produce the visible CoordStruct temp.

## From the ra2-decomp guide (2026-11-06)
Credit: gibbo101/ra2-decomp AGENTS.md ("What has worked", "Known dead ends"), measured on YR gamemd.exe with VC6 SP3; compared with these notes in build/ra2decomp/rules-compare.md. Techniques new to these notes, as hypotheses: confirm on our target and add the address where one is seen. Where they disagree with an entry above (inline budget, declaration steering, rewording, out-of-line sites), the entry above stands.
- Declarations: varargs callees are `__cdecl`, and caller-popped pushes around an ECX call can belong to a following varargs call. A pushed double whose low dword is 0x60000000 is a widened float literal (write `1.4f`); an st0 returner is `double __cdecl`. `setne` on a call result means the callee returns `unsigned char`; `cmp; sbb; inc` marks an unsigned operand. `or ecx,-1; or eax,-1; push; push` is a by-value default argument such as `Point2D(-1,-1)`.
- Evaluation order: for double `a * b` the right operand loads first. `V[Count++] = x` stores the element first; an inline `operator[]` or `int n = Count; Count = n + 1; V[n] = x;` stores the count first. An instruction one place off around `?:` can need the shared operation moved into each arm.
- Branches: a sparse byte-index switch drops break-only cases and falls back to a compare chain; list every in-range case and send no-op cases by `goto` to a label after the switch.
- Frames: a small buffer declared in a loop body gives `push ecx`; at function scope it does not. Two frame objects pinned together are members of one local struct (steering here unless the struct is evidenced).
- Inlining: the last switch cases of a very large function can be scheduled less fully, and a leaner earlier case fixes the tail. Template inline helpers can crash VC6; write one overload per type. `member.Type::Type();` in a constructor body builds the member in statement order with no null test; placement new adds the test.
- Constructs: `(char)(x & 2) >> 1` keeps `and; shr`. A `(float)` cast on a double gives `fcomp dword [mem]`. A bare `ret` in a non-void function is an empty body with C4716 disabled. Inline helpers keep their null tests when the test is the `while` condition; a body `break` lets VC6 fold them. Old for-scope: give each loop variable its own name. A constructor storing base then derived vptr does its work in the base constructor. A guard re-tested at each use is a function-local static in an inline accessor. A self-jumping free `operator==` comes from a non-const member `operator==`. A run of header-static initializers starts a unit's address range; the run after the last function belongs to the next file. Byte-identical instances take symbols in COMDAT emission order. One address called with two argument types is two overloads the linker folded. Consecutive statics with destructors share a `$S` guard byte; a function definition between them starts a new byte. A pushed file and line is `#line N "path"`; a first-character test is `if (*name)`.
- Headers: MSVC never reuses a base's tail padding. VC6 has no `__declspec(align)` or anonymous unions; a 4-byte bool is BOOL. An override differing in constness adds a vtable slot. The linker folded every `return 0` body into `_purecall`, so a `_purecall` slot may be a real `return 0`. Files with asserts compiled out get `#define NDEBUG` before their includes. Dword reads of a short global happen only at offset 0 of an extern aggregate or a 4-aligned .bss definition (.bss ordered by a name hash). A member function writes `::Name` for a global the class shadows. Inline structors in shared headers of classes with vector members shift every includer's `$E`/`$S`; define them in the owning file.
- Dead ends: no parameter type turns pushed immediates into register pushes; `delete this` in a deleting destructor adds a virtual call and a null test.

## Declaration order of real locals (Scout810)
- VC6 numbers locals in declaration order; that order picks spill slots, the load order of register-held locals and the operand order of commutative adds between them. TrackBarHandler 0x5FB270: the twin's order 98.62, `maximum` and `thumb_pos` declared ahead of range/value/minimum 100. A permutation of real locals is natural source. Scout811 swept it over ten near misses at 86-99 (perm.py) and it moved none: where VC6's weight-based slot order decides, declaration order does not break the tie. Expect it to help only where weights are equal.

## Cell comparison form (Scout812)
- Member `Cell::operator==` and `TPoint2D::operator!=` written `X != r.X || Y != r.Y` (the YR twin's form) sit one inline level shallower than a free `operator!=(Cell,Cell) { return !(a == b); }`. The extra level shifts VC6's temporary numbering at every comparison, which flips each later DynamicVectorClass::Add's `Length()+GrowthStep` operand order and the tail merges after it (Plan_Route 0x707F60: 91.20 to 99.90 under RA2_COORD_AS_CELL). Check this on parked rows in populations using the free form.

## Compiler version (Scout812, Scout816)
- The original was compiled with VC6 SP3 (C2 build 8447; the project used RTM 8168 until 2026-11-06). The two back ends agree almost everywhere; known differences: SP3 keeps the count-store-first order in some inlined DynamicVectorClass::Add tails (Plan_Route 0x707F60), and SP3 emits an unsigned loop exit (`jb`) for a signed counter compared with an unsigned bound where RTM emitted `jl`; the original source there compares signed. A row that plateaued under RTM on a scheduling or register tie may simply need SP3.
- Scout820: reading a vector through the owning session object (`Session.Players`) instead of a global alias of the same vector flips the inlined Add's growth-sum operand order (0x760C00), the same nested-member rule. Reading a field directly instead of calling its inline accessor can free the budget a later inline expansion needs (Read_Game_Modes 0x5B8490).
- Found in the rebuild (lane R53, 2026-11-20): the operand order of an expanded vector member is not set by vector.h or by the access form. With one header and the same `Session.Players.Add` text, exact rows show both growth sums (Host_Game 0x7459A0 `add eax,ecx`; MPCooperative 0x5A5720 and 0x5A6040 `add ecx,eax`). The image's out-of-line copies (21 Add, 177 Resize rows, all exact under the TibSun/YR body) are uniform: every struct-element Resize copies through `lea ebx,[eax+edi]`. Only an expanded copy differs (WDT_Write_Map_Ini 0x72A880 `[edi+eax]`). A local reference to the vector or to Session, 1-8 unused int locals, and 1-4,096 declarations before the includes all leave both sites unchanged. Main reached the image with a separate global at the vector's address (Scout820). The rebuild cannot use that, because it would give one object two definitions. Work these rows as function-context ties (data-key count, temporary numbering), one function at a time, not as a header change.
- Scout824: reading a bitfield struct's bits (`Occupy.Building || .Vehicle || .Monolith`) instead of the byte mask (`& 0xE0`) still merges to one `test al,0xe0`, but the extra IL uses raise the base pointer's register weight and can move `this` to the original's register (Desired_Load_Dir 0x704730, esi to edi).
- Scout826: the twin's uninitialised locals plus a chained `y = x = 0;` before the switch fixed a zero-register rematerialisation (ebp) that initialised declarations could not (Calculated_Cell 0x49A700).
- Scout838 (C2.DLL root routine 0x1072E7FB): the root inline budget is 2*S clamped to [1000, 35000]; the running total starts at S and refuses sites past 35000. A callee's IL size is held in a signed 16-bit word, so lab spend probes above 32767 wrap negative and are always accepted.
- Scout855: moving one case body into a file-static helper that /Ob2 inlines (the twin's `Choose_Campaign()`) changes the register reloads at a later loop back-edge even though the inlined code is the same; a twin's file-static helpers are worth reproducing even when they inline away (Select_Game 0x5135F0).
- Scout854: a counter-fragile row can depend on the declaration numbers of the data it references (where that data's extern or its header is first declared in the unit), not on its own text or on rows near it. Putting the unit's includes together at the top of the first row, as the original .cpp has them, and using the real literal instead of a stand-in extern gave those declarations fixed early numbers and made Generate_Urban_Buildings 0x587CF0 stable.
- Scout857: an operand order can depend on a class's symbol index, i.e. how many declarations precede the class in the unit (GetObstacle 0x4BBAF0: a window about 9,600 declarations wide, reached in the original by its full SDK include set). Declarations after the class have no effect. Dummy declarations are steering; the natural fix is including the headers the original included.
- Scout857: a caller's loop shape in an accepted inlined helper (`for (i = 0; i < count; i++)` vs the twin's `for (i = 0; ; i++) { if (i >= count) return ...; }`) changes temporary numbering at the inlined site and flips a later add's operands in the caller (Try_Diagonal_Shortcut 0x428CF0 via Follow_Path 0x427060).
- Scout865: frame slots sort by density (references per byte) with ties broken by declaration order; an anonymous fild spill counts. Slot sharing follows the size and kind of temporaries the expression form creates (an 8-byte Point2D difference shares a call's return buffer where a 12-byte CoordStruct does not); nothing inside a loop shares with an address-taken object of the same loop.
- Scout863: a stand-in `extern double const` for a constant the original wrote as a literal (here 1/UINT_MAX, pooled at 0x7A5DD0) is a memory operand VC6 cannot fold, and it changes register reloads in the caller that inlines it. Check every extern-constant stand-in against the pooled __real literal at the same address.
- Scout870: with literal FP constants VC6 reassociates products (two constants fold into one, a negative constant turns an add into a reversed subtract, a constant can move to the end); explicit parentheses keep the written order. Which form the original used is a per-site shape choice (Angle_Score 0x582970 exact only parenthesised; Randomized_Cell_Distance rows exact only unparenthesised).
- Scout874: VC6 SP3 at /O2 drops unreferenced function-local `static const int`s but emits all of them, in declaration order, under /Z7 or /Zi. Runs of such constants in .rdata (Dropship's block at 0x7A0990) are evidence the unit was compiled with debug info; it did not change that function's code.
- Scout878 block relocation rule (labs in build/class-work/Scout878/): a run of blocks entered only by jumps and ending in an unconditional transfer, sitting between a block X ending in `jmp T` and T, is lifted and placed after the next unconditional transfer after T, so X falls into T; a run whose last block falls into T stays. Identical copies are merged before layout (the later survives), so a duplicated tail can trigger the rule; a copy differing by a propagated constant (`push 0`) is not merged. A goto target is laid out after its last goto. A flag tested after the if with `if (!flag) A else B` keeps the chain in place where `if (flag) B else A` relocates it. A spilled variable that forces a reload at a join makes an arm end in a jmp and get moved to the function end.
- Scout885 (measured IL, VC6 SP3): VectorClass ctor 138-140, DynamicVectorClass ctor 76-78, VectorClass::Clear 74, Add 142, Delete(T const &) 60, Delete(int) 102-108, Add_Head 182-194, VectorClass operator= 186-188, Is_Present 78; destructors, DynamicVectorClass::Clear, operator[], Count and Length are free (40 or under). Westwood's forms differ only by small body-text amounts.

## Symbol-count windows for register ties (Scout886, 2026-11-07)
A register tie between two equal-weight sums can follow the number of symbols created before one operand's local (locals, inline parameters/locals, and distinct global data keys incl. global struct fields and string literals; not `this->` fields, functions, double literals or immediates). AnimClass::AI 0x421710 flips on count mod 32 in [13,29]; symbols declared after the local do nothing. Measure with a dead-local calibration (Scout886 cal.py), then look for a real inline helper that supplies the count; dead probes never land.
Limits (Scout891): in some rows (Exit_Object) the window follows the total symbol count regardless of position, and two ties can want incompatible counts; in small functions extra symbols change the frame size first (Place_Tiberium), and some ties are not count-driven at all (0x5E9410). Calibrate before assuming the mechanism.

## Direct field reads change later sum grouping (Scout894, 2026-11-07)
Direct reads of a local struct's fields (`cell.X`, `cell.Y`) earlier in a function let VC6 reassociate a later `(X + Y) - b` into `(Y - b) + X`, losing a sum shared with a test; the same reads through inline member accessors do not. When a sum/operand-order miss sits after direct field reads, try the twin's accessor form (RTactical Action 0x62FE30).
Second case (Scout898, Infantry Scatter 0x504120): the same direct reads decide whether a later product reuses its operand's register (`imul edi,[g]` vs `mov eax,[g]; imul eax,edi`); the head of the function, not the product site, decides. Compile the twin text with its own headers and cut regions out to find which region decides.

## Early return vs wrapping block changes store scheduling (Scout901, 2026-11-07)
`if (p == 0) return X; <body>` and `if (p != NULL) { <body> } return X;` emit the same branches but schedule differently: with the early return VC6 kept copy stores in source order against later loads through `*p`; inside the wrapper block it moved a store past the loads (AI_Building 0x4E9660). Try the twin's block structure when a store order is the only miss.

## A user-declared base destructor makes a ctor site charged (Scout903, 2026-11-07)
Under /Ob2, a constructor of a class whose base has a user-declared destructor is a charged inline site; with no such destructor it is free. TechnoClass NoInit 0x6C1F10: eleven CDTimerClass members built on BasicTimerClass (user dtor) spend the budget, so the VectorClass ctors stay out of line as in the original. When ctors in an init list inline that the original calls, check the members' class hierarchy against TibSun/YR.

## An inlined callee's source form sets the caller's ties (Scout899, 2026-11-07)
When a helper the original never calls is inlined into a big caller, the helper's own source shape (locals, references, loop form) feeds the caller's symbol counts and register ties. Dropship_Screen 0x4A6B90's two ties were set by Find_Type_Index 0x4A6B50's form (inlined at five sites): re-rolling the callee (still exact on its own) fixed the caller. Before inventing sites in the caller, check which accepted rows are inlined into it and try their natural alternative forms.

## Westwood `return(expr);` parentheses in inline accessors (Scout913, 2026-11-07)
In inline accessors, Westwood's `return(expr);` and a bare `return expr;` can schedule the caller differently once inlined (Bullet Draw_It 0x4610D0: 100 vs 98.91, fixing two distant misses at once). Use the Westwood spelling from TibSun headers verbatim, parentheses included, before concluding an accessor shape is wrong.

## Merged vs separate empty case labels (Scout911, 2026-11-07)
`case a: case b: break;` and `case a: break; case b: break;` emit different jump tables: merged labels let VC6 thread both entries past a later known-value test, which keeps the switch variable in a register across the table; separate labels give each entry its own target (and, in Take_Damage 0x6CDC40, the original's reload). When a switch row misses only on a reload or table target, try splitting or merging empty labels as the twin writes them.
Refinement (Scout914): `return(expr);` changes scheduling only when expr already has the function's return type (a double sqrt returned as double, a `(double)(...)` cast); with an implicit conversion around expr the parentheses are inert. The effect is per site and can go either way, so copy TibSun header text site by site; never parenthesize a whole header.

## Field signedness decides immediate caching (Scout929, 2026-11-07)
A struct field's signedness can decide whether VC6 caches a test immediate in a byte register: AudioEvent +0x18 as signed `volatile int` lets an inlined loop hold 0x80 in bl (`mov bl,0x80; test bl,al`), unsigned does not. Header-bisect minimal TUs one declaration at a time; field types from the twin headers are evidence.

## Spill-slot assignment order (Scout944, 2026-11-07)
For equal-size spilled webs, VC6 creates frame slots in processing order (first web processed -> first new slot), and a later temporary joins the newest compatible slot. Among webs first defined inside the same loop, the earlier in-loop first definition is processed later (dead definitions count; definitions outside the loop do not). Use a /FAs frame map with ref counts (build/class-work/Scout944/fa.sh) before trying declaration shuffles.
Further (Scout946): moving declarations changed no slot in five rows (first definitions and weights decide); a dead initialisation of another variable adds no ref to the target web; address-taken locals in one block scope never share a slot even with disjoint live ranges, while compiler temporaries share with either.
Density (Scout969): frame slots are laid out sorted by density (total references divided by slot size), denser slots at lower addresses; the sort is not stable, so exact density ties fall to slot creation order. Count references per slot (build/class-work/Scout969/fa.py) before reordering source.

## Frame-slot model (Scout972 lab, 2026-11-07; build/class-work/Scout972/MODEL.md, lab/, lab.py)
Measured with VC6 SP3, superseding the partial rules above where they disagree:
- R1 processing order: frame variables (spilled webs, temps, address-taken locals) by size ascending, then refs descending, then earlier last reference. Declaration and first-definition order do not matter (40/40 and 30/30 random checks). Scout944's in-loop definition rule did not reproduce in isolation: for webs defined in a loop and read after it, the later use's argument evaluation order decides.
- R2 slot choice: first compatible of dead argument slots (first-dead first), then existing slots newest first, else a new slot.
- R3 size classes 1B/2B/4B/8B/>8B = 0..4; a variable joins a slot only if within one class of the slot's largest member (so 12-byte temps can only join slots holding an 8-byte member).
- R4 a local whose address reaches a real call is live over its enclosing block from the block's first call.
- R5 argument slots are not reused when the frame with reuse would be 112 bytes or more.
- R6 frames over 128 bytes keep pass-1 slots and re-sort them by (sum of member refs) / slot size, densest lowest; R7 the sort is the K&R qsort (middle pivot, Lomuto, strict <) over pass-1 creation order, which decides density ties.
- R8 placement runs from the frame top downward in reverse list order.
- R9-R10 `and esp,-8` is triggered by a non-address-taken double kept in memory with about 4+ uses; then double slots are 8-aligned and rounded up (4-byte holes).
R2 refinement (Scout978 lab): dead argument slots are offered in R1 order too (access size asc, refs desc, earlier last reference); "first-dead first" is only the last tie-break; a bool read as a dword sorts as 4 bytes; R3's class rule does not seem to apply to argument slots.
Further (Scout980 lab, build/class-work/Scout980/MODEL2.md): T1 tail merging runs after frame layout and the merged-away copy's references still count (a duplicated `return a;` tail adds a layout-time ref); folds before layout do not. T2 dead stores are removed before layout (no ref) but still change register-allocator order. T3 a reload group at a loop exit is ordered by the register allocator (priority, first appearance breaks exact ties), not by a frame tie-break.
T1 limit (Scout982): VC6 does not cross-jump multi-block tails that end in a return, so duplicating such a tail in source leaves extra code; only single-block identical tails merge.

## Shared epilogue and jump threading (Scout989, 2026-11-07)
VC6's shared return epilogue is the one ending the last block in the layout. A block can sit after the shared exit only when its join is jump-threaded past the next test (a flag known false on that path): `if (!p) {..flag = true..} else {B} if (flag) {R; return 0;} return 0;` puts B after the exit with its own epilogue copy, and early returns land after R. This refines the "last bare return written" rule, which holds only where VC6 does not thread or move blocks.
R4 refinement (Scout990 lab): an escaped local stays live past its block when a pointer variable is assigned inside that local's scope (from a call result or a load) and dereferenced later; it stays live up to the last such dereference. Passing the pointer to a call does not extend it; assigning it after the block does not.
Condition temporaries (Scout994): the 12-byte temporaries of an `&&` chain share one frame slot when the chain is an if condition, but interfere (one slot each) when the chain initialises a `bool x = ...;` declaration, with identical code; use the form that gives the original's slot count.

## Multi-path flag set: one statement gives the register form (Scout997)
A flag set on several paths (register on the set paths, memory home reloaded at the join) gets that form only from a single `if ((a || b) && !c) flag = true;` statement; two separate set statements leave it in memory, and term order matters. Seen at UnitClass::Assign_Destination 0x7053F0 (useplan).

## Header include order inside a joined unit (Scout1014)
A row that becomes a unit's first includer of a header moves where that header's include guard fires. Defines that later rows place before their includes (VECTOR_IMPLEMENT_*, accessor and delete-variant switches) then come too late, and a template member is only declared, so a neighbouring row calls it out of line (Destroy_Null_Connection 0x5CEBA0 68.12). When a new row breaks a neighbour, bisect its includes one header at a time before suspecting the inline budget; move the defines to the new first include point.

## new[] size reuse is matched only to `a[n - 1]` (Scout1019)
After `int *a = new int[n];`, VC6 reuses the computed `n*4` for an `a[n - 1]` index (any spelling of -1), not for -2 or -3, and never for a variable defined after the call. When the original recomputes the address after the call, name the value separately after the allocation (`int total = count + 3; ... a[total - 1]`) so it is a distinct value (OwnerDraw 0x5E5150).

## Memory-resident loop variables block strength reduction (Scout1020)
If the target's inner loop recomputes `base + index` in each arm and reloads base/offset with no pointer induction variable, the source variables were memory-resident (address-taken, struct fields or similar), not register candidates; a named local index is always strength-reduced to a stepping pointer (CacheBMP 0x68C040 diagnostic).

## Initialisation form changes the inline cost (Scout1024)
`Rect area = Rect(a, b, c, d);` and `Rect area(a, b, c, d);` cost differently under VC6's ~175-unit auto-inline cap: the copy-initialised form brought a by-value Point2D helper (0x536C70) under the cap where the direct form did not. If-return chains with no else and a trailing `return 0;` are cheaper than if/else chains, which restores a neighbour's inline decision when the budget is at its edge.

## Function IL size gates inner-loop reassociation (Scout1022)
A function's own pre-optimisation size (not the unit's, not code position) can decide whether an inner loop keeps `base + index` address arithmetic or strength-reduces to stepping pointers: CacheBMP 0x68C040 matches only within a narrow size window (calibrated with a dead `if (0)` block: 11-21 extra increments). When a loop's shape is right in a diagnostic padded variant, look for natural code-neutral source (inline helpers, accessors that fold) that the original carried; never deliver the padding.

## Frame layout counts final instructions, not IL references (Scout1039 lab)
Lab-verified (614/614 functions; build/class-work/Scout1039/lab): R1's reference count is the count of references left in the final instructions. A split read-modify-write (`p += 7` on a memory web: load/add/store) counts twice; a reload the allocator removed (reused from a register) and uses served from the def register do not count; memory webs get no loop weighting. Homes of split webs (stored at the def, reloaded at a loop exit) are ordered by the loop-exit reload order, which comes from the allocator: for non-constant definitions it is reverse definition order; it does not follow use counts. On real accepted bodies this still leaves R1 at about 77% of held-out tie functions (Scout1032/1039); not a 95% rule, so use it to read a target's frame, not to predict one.

## Split-web reload at an emptied if-join counts once per incoming edge (Scout1041 lab)
A register web with a frame home that needs a reload at an if-join with no statement of its own gets one reload per incoming edge at layout time (VC6 merges them into one `mov reg,[home]` afterwards), so the frame order uses store + edge count, not the 2 references the listing shows. Lab reading (14 shapes, build/class-work/Scout1041/lab c0-c29): one edge per then/else block ending at the join plus one for the condition-false exit; a short-circuit condition is one exit; an inner if after another statement adds an edge; a statement after the if (`if (A) S; T;`) removes the effect; loop exits count once unless the pre-test bypasses the reload block. Seen in 0x411D80 and 0x710BB0. Adds about 1 point on held-out ties; use it to explain a target's frame order.

## Register priority: what counts (Scout1047 lab)
Lab facts (build/class-work/Scout1047, q.py threshold labs): (1) a use that cross-jumping merges after allocation still counts in full (`if (G){k(1);h(B);} else {k(2);h(B);}` weighs like two uses); (2) uses removed before allocation do not count (a repeated test of an unmodified local, `else if` on the same value, dead stores and expressions), which is why neutral probes never flip ties; (3) loop temporaries that cross no call can hold esi/edi during allocation and end in eax/ecx/edx, leaving a callee-saved register unused and unpushed, so a "missing" competitor can push a named web down (a two-pointer `previous = cursor` loop pushes `this` off esi); (4) conditional weights depend on context (if/else arm ~0.5-0.67, `if (G) h(B);` without a call ~1.0, a call arm followed directly by another if ~1.4, nested if ~0.9, loop body 1-2). A greedy 3^depth-of-final-refs rule predicts only 46% of held-out functions (85% of forced pairs); use these facts to explain a tie, not to predict one.

## Inlined DynamicVectorClass::Add orientation is a whole-function count effect (Scout1065 lab)
Whether a growth site emits `add G,L` (sum in the GrowthStep register) or `add L,G` is not decided by element type, Add text, caller or local register pressure (756 corpus sites). Functions with 26 or fewer named locals (counting constant-folded, address-taken and inlined callees' locals; not unnamed temporaries) give G; from 27, the order depends on the number of distinct memory locations read, repeating every 32 (the same family as the mod-64 declaration counter). Stack-local vectors give L. The generic Add text in vector_class.hpp is the right single form (438/440 functions); do not change it tree-wide. Lab pairs: build/class-work/Scout1065/lab. When a row's last diff is the Add orientation, look for the natural local or read count the original had, not a different Add.

## A named constant local is propagated after reassociation (Scout1074)
With literal constants VC6 reassociates an index such as `row * 2 + ID * 60 + col` into `(row + ID*30)*2 + col`. When the count is a plain named local (`int columns = 2;`, used at its natural sites: the loop bound and both index expressions), the constant is propagated only after reassociation, giving the original's `a*2 + (b*k')*4` form and its spills. StripClass draw 0x67F800 became exact this way. The reverse also happens: a draft that keeps a constant in a register where the original uses immediates may have a named local the original did not.

## Division by a negative constant depends on the destination (Scout1078)
VC6 rewrites `x + c*h/-2` as `x - (|c|h)/2` when the result goes to a plain int local, but keeps the `shl / sub / neg / shl 1` form when it goes to a struct member (`top.Y += 30 * h / -2;`). Accepted Rectangular_To_Isometric 0x6A2740 keeps the neg form the same way (`iso.X += y*60/-2`). If a target shows the neg sequence, the original wrote into a member.

## Each return statement takes its own scratch-rotation step (Scout1082)
When several by-value struct returns differ only in the register used for the copy, the original probably had one shared return: each `return` is its own web in the eax/ecx/edx rotation. Storing each result into one local and `break`ing to a single `return local;` reproduced Pixel_To_Cell 0x6A6BD0's registers. Also: a struct copy's constant-zero member (`tmp.Z = coord.Z` where Z is 0) becomes a register web; a literal 0 lets VC6 cache the constant in a callee-saved register across a call for a later store of 0.

## Reading an operand into a local first fixes a subtraction tree's order (Scout1079)
VC6 canonicalises `a + b - c - (flag ? 26 : 18) - 7` into the `c`-first tree in every if-form spelling (48 leaf orders tried). Reading the strip top into a local before the 26/18 term is assigned (`int top = abcd64; int reserved; if (flag) reserved = 26; else reserved = 18; return (a + b - top - reserved - 7) / 50;`, YR twin Max_Visible_Cameos) gives the original's reserved-first order with the if-form registers; assigning `reserved` before `top` reverts it. Ternaries give the right tree but load the flag early (eax/edx swap). Sidebar slot 34 0x6819A0 became exact this way.

## What advances the scratch cursor (Scout1086 lab)
VC6 gives eax/ecx/edx to two kinds of temporaries. Cursor temps (single-use loads, new arithmetic results, array elements, one half of a struct copy) take the next free register after the previous cursor temp, eax -> ecx -> edx, skipping busy ones. First-free temps (a value tested by a branch, a value with two or more uses, a memory read-modify-write) take the first free register and do not move the cursor. No step: values loaded into fixed registers (call results, ecx/edx arguments, cdq), immediates, in-place results, locals across calls, register-variable `i--`, dead code, unused results, move-only inline bodies. The cursor runs in source order through the whole function and is not reset at calls or joins. To shift a later load without changing the listing, make an earlier load first-free (a second use or a branch test), or use a cross-jumped duplicate tail (still counts after merging). Held-out prediction ~68% per load; use it to explain a shift. Lab: build/class-work/Scout1086/lab.

## A flag-collapsed return keeps duplicated arms apart (Scout1099)
When several arms of the original end in the same `return expr;` but each copy uses a different scratch rotation (ecx/edx, eax/ecx, edx/eax), the original wrote the return once behind a flag: `bool rock = false;` ... each arm `if (Is_Rock) rock = true;` ... `if (rock) return rock_z + adj - 1;`. VC6 colours the single return block, then copies it into each arm after colouring (jump threading), so the arms keep distinct registers and do not merge. Separate `return` statements in each arm merge in ours instead. TechnoClass Get_Z_Adjust 0x6CFEA0 81.20 -> 91.41 this way.

## A named double local forces `and esp,-8`; a float local does not (Scout1099)
VC6 aligns the frame to 8 (`and esp,-8`, `this` moves out of ebp) when the function has a named `double` local. Declaring the local `float` removes the alignment; without /Op the value stays at full x87 precision and spills as an 8-byte compiler temporary (`fstp qword` then both dwords pushed), which is what the original shows. Compiler temporaries never trigger the alignment. By-const& facings, double-returning helpers and unnamed angles did not remove it. Walk 0x71E220 57.72 -> 74.48 (`float angle` in Move_Coord).

## Declaration-count ties are windows mod 64, not shifts (Scout1114)
Rows that flip with header declaration changes (Print_CRCs 0x62A360, AI_Build_Defense 0x4F1190, Sidebar 0x6809F0/0x6819A0) are register or reload ties between two symbol numbers compared mod 64: one a header-declared symbol the function uses, one local. Calibrate with K `struct P;` lines before the function (lab only): 0x4F1190 has one bad window (k 25-50 at +0x332), Print_CRCs three sites (26/64 good). Declarations before both symbols move one window edge, declarations between them move the other, so window width changes too and per-edit bookkeeping cannot predict a combination: measure each combination (build/class-work/Scout1114 combo.sh). A redeclaration counts 0, a new overload 2, a typedef 1, a template forward declaration 0. Held header edits land together when the combination keeps every row in its window (Scout1114 r1).
- Found in the rebuild (lane R20, DoType; lanes R21, R33): evidenced content can flip a row by count alone. do.hh's
  DoType grown from TibSun's 16 sequences to RA2's 38 flipped wonline Draw_Player_List 0x73FEE0 and sidebar
  SelectClass::Action 0x6809F0, which use none of the new values. The probe that tells a count flip from a content flip:
  add N unrelated declarations to the old header and record windows on both sides (over the 38-entry header: +1..+5
  Draw_Player_List off, +6..+9 both exact, +10..+11 Encode_Game_Options off, +12..+15 exact, +16..+17 Draw_Player_List
  off, +18..+23 exact). Such rows are parked as "exact form, count-sensitive" with their windows (DECISIONS, third part
  of the flip rulings) and come back by themselves: Draw_Player_List was exact again under wonline's new includes
  (lane R21) and again after its inline twins left (lane R33). `rebuild/tools/countsens.py` retries every listed row
  at a landing that changes a header; nothing is padded to move a count.
- Found in the rebuild (review session, 2026-11-19): weigh the probe by body, not by count. The compiler's counters
  advance by what a declaration creates (a new signature 2, a typedef 1, a redeclaration 0: Scout627, Scout1114;
  defined locals rather than declarations: Scout1296), so N bare `struct P;` lines and N evidenced members or
  enumerators are not the same move. Record a probe of matched weight where it is cheap before calling a flip
  count-only.
- Found in the rebuild (lanes R21, R22): rows that are not count-sensitive say so quickly. MapRegionClass::Build_North_Ramp
  0x573680 (1..30 probe declarations) and Run_Lobby_Session 0x743720 (0..60) kept the same difference at every count:
  their causes were a missing `short` local (ra2-decomp's twin) and an out-of-line ArrayList::get, so run the probe
  before spending time on header order.

## SEH (`__try`) functions lay out their frame by variable name (Scout1135)
In a function containing `__try`, VC6 does no density re-sort and no slot sharing: every named local gets its own slot (even register-allocated ones), and every statement temporary keeps a slot even when eliminated (each `x = Rect(..)` temp leaves 16 unreferenced bytes). Scopes stack top-down: function scope, nested blocks depth-first in source order, one group of parse-time temporaries, inlined functions' scopes (in inline order), then inlining temporaries. Within a scope, locals sort by a 16-bucket hash of the name, ascending from the top; within a bucket the later-declared variable sits higher; use order never matters. The bucket (Scout1137, 86/86 measured names plus random scopes) is `h = (h<<2) + (h>>4) + c` over every character as 32-bit unsigned, then `bucket = (h ^ (h>>16)) & 15`; `build/class-work/Scout1137/hash/bh.py NAME...` prints buckets and `bh.py -o` predicts a scope's top-down order. Statement temporaries always form one group below the whole named-scope tree, in creation order, never shared (all option variants); every `new` leaves a 4-byte temp (a pointer initialiser costs its named 4 plus that temp; corrected by Scout1139), `delete p` costs 8, `GetExceptionCode()` in a filter costs 4, and `T const &r = T(..)` puts its temp in the named scope. Named locals declared inside if/else branch blocks form nested scopes placed after the parent's whole list; each inlined function's own temps sit right after its own scope. So renaming a local is a real frame lever in SEH functions (WinMain 0x68E280: `retval` in bucket 12/13 placed the return code between path_to_exe and dir). The ordinary frame notes do not apply to SEH functions.

## x87 term order follows whole-function variable weight; flat + chains are re-ordered (Scout1169)
VC6 reorders an unparenthesised flat `+` chain into its own order: every permutation of `X*X+Y*Y+Z*Z` compiles identically, inline and out of line; parentheses stop the reordering. The x87 operand order of such terms follows how heavily each variable is used across the whole function, so two loops that use separate velocity objects can differ from an original that shares one: TibSun's single function-scope `TVelocity3D velocity; velocity.Set(0,0,0); Set_Yaw; Set_Speed; ...; Set_Pitch` per iteration fixed Shrapnel 0x462C50's operand orders, a hoisted vtable load and a scheduling tie at once. Declaration counts, dead locals and dead statements never changed these orders.

## A by-value Point2D cursor keeps two frame slots and an in-memory increment (Scout1198)
When the original keeps X and Y of a depth-buffer position in two adjacent frame slots and increments X in memory inside a pixel loop, the source walked a by-value `Point2D zpos(xstart, y - TacticalRect.Y)` with `zpos.X++` (WaveClass Draw_Laser 0x722CB0 and Draw_Sonic 0x7225B0 slow branches), not a per-pixel `Point2D(x, ypos)` temporary or an int `xpos`: VC6 merges an int position with the loop counter into one induction variable and the frame comes out 8 B short. Both rows' frames match with the cursor (0x40, 0x3c).

## Write `coord.As_Cell()` where the twin does, not `Cell(coord)` (Scout1204)
A coordinate-to-cell conversion through our `Cell(CoordStruct)` constructor and through TibSun `Coord::As_Cell()` produce
different code in a joined unit: Get_Obstacle 0x4BBAF0 sat at 97.80 for that one expression and went exact with two of its
three uses written as `As_Cell()` (TibSun point.h TPoint3D text under RA2_POINT3D_TIBSUN). In any near miss with a
coordinate-to-cell site, try `As_Cell()` first.

## An inlined accessor on a by-value temporary stops CSE of unrelated global loads (Scout1210)
Reading a returned-by-value RGBClass through its inline accessors (`line.Get_Red()`, RGB_DECLARE_ACCESSORS) makes the
temporary address-exposed, and VC6 then re-reads unrelated globals (the hicolor shift words at 0x852FB8...) after each
construction; direct field reads let it CSE them. Draw_Depth_Antialiased_Line 0x4AC650 re-reads `mov cx,[0x852fb8]` in all
four loops only with the accessor form.

## /Ob2 inline budget, measured costs (Scout1211)
Root budget 1000 IL units per caller; a site inlines while its cost fits the remaining budget divided among the inline sites from
it to the end of the body (N). Measured: DynamicVectorClass ctor 134; an empty `TypeList() {}` is itself charged (52-60);
CDTimer/TTimer(NoInit) ctor 52; a class-typed array (any length) 50; PauseTimer default ctor 56 (60 with TibSun's
`CDTimerClass(int set=0)`); `FixedString(NoInit) {}` 0. An address-only inline accessor in the body counts as a site (raises
N). The caller's own body size does not change the root budget. Lab tools: build/class-work/Scout1211/ (pat.py reads per-site
inline/refuse patterns; one score can hide different patterns).
Root budget is size-bound: B = max(1000, 2S), S the caller's own IL. Adding non-site IL (stores) to Draw_Placement_Cursor 0x473F20
makes Find_Object inline once S rises ~48 units, position-independent. Code-neutral evidenced spellings can supply IL: ra2-decomp's
`CoordStruct coord = CoordStruct(MapCoords, 0);` is byte-identical and adds 18-30 units (Scout1211).

## Register priority is references minus live-through pressure; a losing long web is split and its register lent (Scout1212 lab)
A web's colouring priority is its weighted reference count minus a penalty for the register candidates it is live
through: about 0.25 per other candidate referenced in a conditional block of its range, about 1.3 per candidate in a
depth-1 loop block (lab grids: B needs nA + K/2 uses to beat A past K `if (G) H = 1;` blocks, nA + 2.75K past K
`for` loops; straight-line calls or stores anywhere, 1 to 2,400 of them, never change it). The penalty is subtracted,
not divided (thr = nA + K/2 for nA = 2..8), so Chow-style size normalisation is the wrong model. Candidates that
count: named locals and inlined helpers' locals live in the region, loop counters, a repeated constant (`push 1` or
`H = 1` in several arms is one web spanning them), a tested value kept live into its arm; not one-reference
constants or plain global loads (lab L: `int t = Hk; h(t); h(t);` in eight arms costs 2 uses, `h(Hk); h(Hk);` costs 0, two locals cost 4). Colouring is greedy in that order; a web that finds no free register over its
whole range is split: pieces where a register is free take one (its frame home is written at the split), the rest
lives in memory with scratch reloads, and the freed register serves shorter webs and reloads in the busy region.
Minimal reproduction lab/K/k_2_00.cpp: `int endy = g(count)` as an outer loop bound with two uses after the loops
gets esi in prologue and epilogue only, esi is lent to a `yoff` reload and the inner counter inside the loop, the
tail compares `[endy]` from memory and `mov esi, ecx` restores it after the loop; the short in-loop `ypos` that
finds every register taken in its one region is spilled whole. This is the Draw_Sonic 0x7225B0 original (ebp lent
to xoff/yoff/ypos, endy restored from [esp+0x20]) and the AA line's `this` (esi for Lock/fail-Unlock, ecx for
Stride). When our draft keeps the long web in a register unsplit, its own form is not the lever (every long-web form
is inert): look for the candidates the original had live along that range (a local or helper temporary live across
the loop, a repeated constant, a value carried from a test into an arm) and for weaker in-loop webs in ours. A real
local live across a loop costs every web live through it about 1.3 per loop block, which is why one named local can
reorder long webs (the count-calibrated-locals effect).
Refinement (Scout1212 lab M): the penalty counts callee-saved candidates (values live across a call or a loop) referenced in any
block of the web's range, weighted by block frequency: about 1.3 per candidate in an unconditional block, 0.25 in a conditional
arm, more in loops. A local used once (scratch) or loads without a local cost 0; "straight-line code never counts" means plain
code, not candidates in straight-line blocks.

## MIN/MAX macro clamps versus if-clamps (Scout1212)
A `MIN(a,b)`/`MAX(a,b)` macro clamp keeps both operands as temporaries across the compare and stores the result once at the join;
`if (x >= b) x = b;` spills x at both definitions. The macro operands are callee-saved candidates that can push a loop bound below
the in-loop webs (Draw_Sonic 0x7225B0: four macro clamps make the original lend ebp to ypos and the xoff/yoff reloads; 42.65 -> 61.38).
When a target computes the clamp bound first and stores once, write the macro.

## One declaration, several exclusive loops: one frame symbol with summed references (Scout1212)
A variable declared once at an outer scope and assigned in several exclusive loops is one frame symbol whose reference count is the
sum over its webs; it is processed earlier and takes the first dead argument slot or an earlier local slot, and its later webs join
it. Per-loop declarations give separate low-count symbols that scatter. When the target's dead argument slot holds the same loop
variable from several branches, the source declared it once (Draw_Sonic 0x7225B0: y, zval, points declared at branch scope,
61.38 -> 68.12). A dead argument slot goes to the spilled web with the most memory references among compatible ones.

## Frame-slot sharing is path-based memory liveness; order is size class, refs, last reference, with an allocator residue (Scout1215 lab, 2026-11-10)
Measured on 440 accepted exact functions (small non-aligned frames; build/class-work/Scout1215 corpus.py/stats.py,
simulator fsim.py over the /FAs listing's CFG). Two symbols may share a slot when their memory live ranges (store
defines, load uses, byte-granular, computed over the control-flow graph) never overlap: webs used only in exclusive
branches share even when their instruction index ranges overlap (Draw_Sonic 0x7225B0: `right` with `dest`), so
linear first..last intervals and listing "last line" proxies are wrong models; use a liveness pass. Processing order
holds as Scout972 R1 states: size class ascending (95% of cross-class slot pairs), references descending within a
class (86%; 89% among register-web homes), earlier last reference on ties (80%; 75% among webs). Loop-weighted
counts are worse on every subset, and declaration order is not the key (39-43% on ties). The 11-14% residue is the
homes of split register webs (stored at the def, reloaded at loop exits), whose order the allocator sets
(Scout1039): Check_Map 0x569B60 orders mzone(12), from(5), this(7), file(6), which no final-count key gives. A
joiner takes the newest compatible slot (84% of web joiners; the rest are upstream order errors, not a different
choice). A by-value 8-byte struct passed to a by-value callee is scalar-replaced into two independent 4-byte webs
(the named symbol keeps one member, a `$T` the other, not adjacent; lab s8.cpp); a `double` stays one 8-byte symbol
and is processed after the whole 4-byte class; a cursor whose member is incremented in memory (`zpos.X++`) stays one
8-byte symbol. Dead argument slots have no proven rule yet (77 takers: newest-dead 18, lowest-address 16, both 16,
neither 27 under memory liveness of the parameter); the two hand-checked rows (Draw_Dashed_Line 0x773C30, Draw_Sonic)
fit "newest-dead compatible slot, parameter live while its value sits in a register". Use the simulator to read a
target's frame (which symbols the original grouped, which slot a web joined), not to predict one: on Draw_Sonic the
best key reproduces our own layout at 503/528 same-slot pairs and the original's at 482/528.

## Reloads merged from several edges count once per edge in the frame order (Scout1215 lab, 2026-11-10)
Refines Scout1041 and explains part of the "allocator residue" in frame-slot order. When a register web with a frame
home must be reloaded on several incoming edges of a join (the failed arms of an `&&` chain, skipped if-arms), VC6
inserts one reload per edge at layout time and merges them afterwards into one block that contains nothing but the
reload (`$L9490: mov ebx,[from]` falling into the join). The frame order uses the pre-merge count: such a reload counts
once per predecessor edge; a reload at the head of a block that carries a statement (a call, the loop increment, a
loop header) counts once. Check_Map 0x569B60: `from` has 5 listing references but 2 + 1 + 4 + 2 = 9 at layout, above
`this` (7) and `file` (6), giving the original order mzone, from, this, file; removing the fprintf arms one by one
(build/class-work/Scout1215/lab/CM) moves every variant exactly as the rule predicts. Isolated split webs otherwise
follow size class, refs desc, earlier last reference (204/204 lab functions); the loop-exit reload group is emitted in
reverse definition order with the last-defined web reloaded at its own later use, and webs without a pre-loop use are
reloaded at use in use order. On 440 accepted functions the per-edge count raises web order agreement from 74.0% to
75.1% (exact layouts 56 to 60 of 127); implemented as key `r1b` in build/class-work/Scout1215/fsim.py. Still open:
ties whose last reference is a loop-exit reload (Load_MFCI 0x77A4C0 orders by the last reference inside the loop) and
Draw_Sonic's third slot.
Addendum (Scout1215 lab W3): when two equal-reference webs are reloaded together after a loop, the one whose first use inside the
loop comes earlier takes the lower slot; definition order and post-loop use order never change it; webs only carried through the
loop are reloaded in reverse definition order; webs unused in the loop are reloaded at their uses in use order.

## x87 store scheduling against integer stores depends on code before the block (Scout1216)
Whether VC6 /G5 lets an x87 `fchs/fstp` chain slide past independent integer stores (e.g. a struct `rep movsd`) depends on code
before the block, periodically: each extra local defined before the block and consumed by a call (or a distinct global store) steps
the schedule through a cycle of three states; plain calls, loops, function size and code after the block are inert. Treat it like a
declaration-count window: find the original's state with evidenced forms, never with filler (Draw_Voxel 0x6FF690 / slot 311 0x7005B0).
Correction (Scout1216 unit 3): symbol numbering is not the counter (unused declarations are inert); the lab's period-3 stepping is the
scratch-register cursor choosing eax/ecx/edx for each copy. Once registers match, the residue is the scheduler sliding fstp/fld past
independent stores, perturbed hash-like by address-taken temporaries before the block (Draw_Voxel 0x6FF690 stays 99.54).

## The loop-exit restore group of lent webs is emitted in descending web weight (Scout1217 lab E)
At a loop exit where several lent webs are restored, the reloads run in descending web weight; a depth-2 use of an enclosing-loop
counter ranks it first; candidate counts in its range do not move it (Egos 0x4B37C0 frame/step order; build/class-work/Scout1217/lab).

## Candidate text for docs/VC6_MATCHING_NOTES.md (owner's call; from Scout1218, 2026-11-10)

### A narrowed subtraction chain's operand order is a whole-function property of its variables (Scout1218)
In `zval = (unsigned short)(MaxValue - a) - b - 2` VC6 picks which of `a`, `b` goes into the 16-bit first
subtraction (and which is folded as a word memory operand) by a whole-function property of the two variables, not
by the written order or by local register residence: Draw_Sonic 0x7225B0 writes the forward chain with zpix first
and the two backward chains with endy first; our draft gives starty first / endy first, and a named copy
`int position = zpix;` before the forward chain fixes the forward order but flips BOTH backward chains (where the
copy is unused). Declaration count (0-8 header `struct X;` lines) and the inline `Get_Scroll_Delta(int position)`
spelling (its parameter copy is substituted away for a plain variable argument, also with `return(...)` and an
unsigned member) do not move it. Integer twin of the x87 term-order note (Scout1169); when such a chain is the
last diff, look for the variable's other uses across the function, not at the chain.

### The original's third Draw_Sonic slot (Scout1218, refines Scout1212 "summed references" and Scout1215)
Draw_Sonic's slot 0x08 is opened by `xstop` declared once per Direction arm (4 + 4 = 8 references, processed after
y 13 and xoff 12); zpix (4) only joins it as the newest compatible slot. Together with per-loop `dest` (TibSun form,
4 references per web, so starty 7 opens 0x0c next) and the backward fast loop tail written in the forward loop's
statement order with signs flipped (`zptr -= zwidth; dest -= stride; zval++; points--;`), 68.12 -> 71.04, frame
slots 0x00-0x0c = the original's membership. Still open (strict refs-desc violations no count key gives): starty(7)
created before the equal-count forward xstop, a 4-5 reference backward web opening a slot before right(5), and
index8/zwidth opening one before surfptr/yoff; declaration order and position are inert.

## Narrowed chain order is an inventory tie, landed by an evidenced local elsewhere (Scout1218 round 2)
Lab (build/class-work/Scout1218/lab/C): for `(unsigned short)(M - a) - b - 2` the later-defined operand takes the
16-bit first subtraction; a named copy flips it and every other chain on that variable; use counts, address-taking,
`base_z` locals and every inline `Get_Scroll_Delta` signature are inert (a plain variable argument is substituted,
no parameter copy). With several chains in one function the order flips with the OTHER chains' spelling at
identical code (one `base_z` site vs two), i.e. a tie over the function's temporary inventory. Draw_Sonic
0x7225B0: TibSun's `int zy = y - TacticalRect.Y;` in both slow loops (feeding the `Point2D zpos` cursor) sets all
three chains to the original's order, 71.04 -> 79.12 (build/class-work/Scout1218/keep/sonic_H2_7912.cpp); TibSun's
full `int xpos; int zy;` cursor gives the chains but loses the slow loops' memory layout (58.03).

## A depth test written twice keeps the base in a register and dissolves a constant web (Scout1218 round 3, Draw_Tile 0x52C230)
In IsometricTileTypeClass::Draw_Tile's inner loops the original computes `BaseDepth + *SrcDepth` twice (TibSun
isotype.cpp 2386-2388: once in the `if (*DepthPtr >= (unsigned short)(...))` test, once in the store), not through a
`pixeldepth` local (2086 form): with the twice-written form VC6 loads BaseDepth into ebp per iteration and uses
immediates for the three `+= 2` pointer increments; with the local it folds BaseDepth as a memory operand and
materialises the constant 2 in ebp (`mov ebp, 2`). Loop 0x1094: bucket 0x1000 62/119 -> 99/119, draft 51.29 -> 53.49
(build/class-work/Scout1218/keep/draw_tile_U1_5349.cpp). When a loop shows a constant held in a callee-saved register
where the original uses immediates, look for a repeated sub-expression the original spells twice.

## Free-register choice order (Scout1217 labs, ~90 functions)
Webs needing a callee-saved register are coloured in priority order (weighted refs desc, definition order on exact ties); each takes
the first register free over its own range in the fixed order esi, edi, ebx, ebp. A freed register is reused in the same fixed
order (no LIFO/LRU free list, no preference for the previous occupant). A copy `B = A` does not coalesce by itself; a counter `i = 0`
after a constant-zero web shares the zero's register (and drops the xor) only when that register is the first free one over the loop.
A constant-zero web runs to its last use: a final `if (result)` on a spilled result compiles as `cmp eax, zeroreg` when the zero can
reach it. Reading rows: a register difference between builds is always an IL web-range or priority-order difference, never the
register name; list which earlier-coloured web holds each register over the mismatched web's range.

## Large-frame slot order: density, lea counts, IL last reference (Scout1214 labs)
In frames over 128 B the density key is total member references / slot size (lea address references count exactly like loads and
stores; accesses through a copied pointer register do not). Equal-size, equal-reference temporaries keep pass-1 creation order
(earlier IL last reference first; right-to-left argument evaluation, so `two(&A,&B)` and `two(&B,&A)` swap two 48-byte slots with
identical code) and are then scrambled by the K&R qsort (three slots A,B,C -> B,C,A). To fix a tie, reorder the operands or
statements carrying the tied temporaries' last references; never add references.

## Scratch-cursor refinements (Scout1218 round 10 lab; build/class-work/Scout1218/sc, lab_A/B/C, rd.py)
Extends Scout1086's rule (cursor temps advance eax -> ecx -> edx; shared or branch-tested values take first-free and do
not advance). Measured on the `h(GA); <construct>; h(GB);` shape, GB's register as readout (baseline ecx):
- No resets. The cursor runs on through a label with a backward goto, a for/do-while loop body, a switch (every case's
  temporaries count), an if/else (both arms count, in turn), a forward goto over a statement (the skipped statement's
  temporaries still count), a nested if and an early return (lab_A: 18 shapes, all exactly the summed count mod 3).
- Rotation, not last-freed: three single-use loads return the cursor to its start (rr3), a value held across other
  temporaries keeps its register while the cursor skips it (live2/3/4: `t = X` ... later uses) and the next free is
  taken in rotation order after the busy one.
- Allocation order is the IL order after optimisation, not the listing order: a copy `int t = X;` propagated to its
  use is allocated at the use (live3: X's load, first in source, is emitted last and takes the register after Y and Z);
  a value with two IL uses takes first-free even when one use is folded in place (live1/live4: `G = Y; ... Y + 1`
  puts Y in eax and does not advance).
- Steps per construct (lab_C, mod 3): ternary `X ? Y : Z` 2 (test first-free, two loads); `(short)/(char)` load 1;
  `X / Y` 0 (eax/edx precoloured), `X % 3` 1; `X * Y`, `-X`, `~X`, `X & 7`, `X >> 2`, `UX * 3` 1 each; `(X + Y) * Z` 2;
  `PA[X]` 0 (= 3), `*PA` and `PA[2]` 2, `PA + X` 0 (= 3), `&PA[X]` 0 (= 3), `PA[X] + PB[Y]` 0 (= 6); `&G` as an
  argument 0; `(double)X` 0, `(int)GD` 0 (ftol result), `hd(GD)` 2 (the two dword halves), `hd((double)X)` 0;
  `X > Y` 2, `X == 0` 1, `X && Y` 0, `(X > 3) ? 1 : 0` 1; `f(X)` and `h(X)` 1 (the argument load), `GV->vf()` 2
  (object and vtable loads), `GV->vg(X)` 0 (= 3); `GSTR = "lit"` 0; `GS = GS2` (8 bytes) 2; `GS.a = X` 1; `PA++` 0
  (memory RMW); `UX >>= 2` on a global 0 (memory RMW).
- Reading a one-step residue: the two compiles' prefixes are identical code, so the extra or missing step is a
  classification difference (a value single-use in one IL and shared in the other) or an IL-order difference (a
  propagated copy allocated at its use), never a reset. Draw_In_Area 0x41F1C0: the cursor simulated over the prefix
  lands on eax after `point.X`, which gives the original's ecx for r3.Y; ours has one more temporary in the r3 window;
  `Rect r3(point, 60, 30)` (TibSun TRect(TPoint2D const &, T, T); needs RA2_WDT_MAP_LOAD_LAYOUT) is byte-identical,
  named Point2D operands identical, r3 as an unnamed Intersect argument 32.43, r3 built before r1 35.84.

## Switch table kind follows the number of case groups (Scout1217)
VC6 picks a byte-indexed jump table or a direct table from the number of distinct case bodies (groups) in the source: in
DisplayClass Mouse_Left_Up 0x49B0F0, 34 bodies give a byte-indexed table and 40 or more a direct one; ungrouped bodies that are
identical cross-jump back into one block, so instruction counts stay equal. Note: diff_candidate decodes our jump tables as
instructions, so scores on switch-heavy rows are only roughly comparable (count with fa.py, which skips DD/DB).

## By-value struct temporaries in frame layout (Scout1214 labs)
`T __fastcall operator*(T const&, T const&)` returning a non-POD 48-byte T: ecx = hidden return, edx = first operand, a chain's
second operands pre-pushed right-to-left before the first call, the next product takes the result via `mov edx, eax` (a POD T pushes
the hidden pointer and copies every chained result into a second temporary, so POD labs are not faithful to Matrix3D). Layout-time
references are exactly the listing's esp-relative ones (one per lea or direct access; consuming a returned pointer adds nothing;
merged tails still count). Pass-1 order among equal temporaries follows the IL pre-push order: outermost second operand first, the
innermost last, then the hidden-return temporaries in call order.

## Spill-home creation order follows reload position, not colouring priority (Scout1218 round 14 lab; build/class-work/Scout1218/ft, gen2-gen7.py, fsim actual layouts)
Under heavy call-crossing pressure (six to eight long-lived locals), two whole-spilled webs with equal reference
counts take their slots in the order of their reloads in the code: swapping the use order swaps the slots
(dAB_uABBA vs dAB_uBAAB, three webs likewise), while swapping the definition order (the def stores) does not
(ctl_AB = ctl_BA), nor does a rename (A -> Z), nor doubled uses served by one reload (`h2(B, B)` twice), nor
candidates in a loop that only one web is live through (preA/preB c0-c3: both webs keep their order, only the
joinable loop temporaries change). So the frame pass does not see the allocator's priority: it orders by (size
class, references, reload position), consistent with Scout1215's "earlier last reference" (in these labs each web has
one reload, so first and last coincide). A load folded into a compare could not be forced under this pressure (the
compared web keeps a callee-saved register), so whether a folded operand counts as a reference stays untested.
Draw_Sonic 0x7225B0 consequence: the original's 5-reference group right (0x14), zwidth (0x18), surfptr (0x1c),
yoff (0x20) is exactly the last-reference order (0x4b4, 0x537, 0x60f, 0x620) once `zwidth` is one 5-reference symbol,
i.e. `int zwidth;` declared once at the branch scope like y/zval/points (u1zo, score-neutral until the other two
slots move). The two remaining violations (starty before the equal-count forward xstop; the dest/zptr/endy group
before right) are count-level in the original, not tie-level: both resolve at once if folded compare operands
(`cmp edx,[xstop]`, `cmp eax,[right]`) are not counted (xstop_f 6 < starty 7; right 4 < zptr 5), which is the lab
left to build with a spilled compared web.

## ebx is withheld from dword webs when byte webs need it across a call (Scout1217 labs F9/F10)
A dword web live across byte-typed temporaries that must survive a call (`unsigned char lo, hi` used across a call) is coloured into
ebp, not ebx; with int-typed temporaries stored as bytes the usual esi, edi, ebx, ebp order holds. ebx, the only callee-saved register
with byte halves, is reserved for the byte webs; byte temporaries outside the dword web's range do not matter.

## Which invariant global stays hoisted across a loop with calls (Scout1214 lab al1/al2)
With two loop-invariant global pointers and calls (__ftol) in the body, VC6 keeps exactly one hoisted and re-reads the other at each
use: the one whose wrap/step statement comes last in the loop body is kept. Stores of any width, pointers derived from either global
and member stores do not change the choice (not aliasing). Both stay hoisted only when one's pre-loop web reaches the loop without a
call in between.

## Invariant global loads across sibling loops are one function-wide web each (Scout1214 labs al6/al7)
Which loop-invariant global loads stay in registers per loop is decided by register-allocation priority on one function-wide web per
global, not by a hoisting budget; a global that loses is rematerialised from its address at each use (never a stack home). A priority
change anywhere (an extra reference in one loop) re-orders the competition in every loop. A per-use reload pattern in the original
means a competing web or a missing reference somewhere in the function, not in that loop's text.

## Candidate (round 17): store position across a branch is source order; `for` counters are two webs
- A global store that sits in the basic block after a wrap's `jb` (Draw_Tile 0a78 RowAlpha) cannot have been
  scheduled there: VC6 does not sink stores across branches, so the statement follows the wrap in source.
- `for (int n = *p; n > 0; --n)` compiles to an init temp (tested, in eax) plus a copy into the counter's home
  (`mov reg/mem, eax` right after the `jle`); `int n = *p; if (n > 0) do {...; --n;} while (n != 0);` is one web
  with no copy. Use the `for` form when the original shows the copy.
- Dead parameter slots are spill homes (Draw_Tile: image/run/row in cell_variation's 0x60, row in brightness's
  0x58). A reconstruction that names the parameter instead (TibSun isotype.cpp `- (unsigned char *)drawer`) is
  a calibration, not evidence of the source.

## Address webs: scratch if coloured before block temporaries, callee-saved if after (Scout1217 labs G/H)
A multi-block address web with no call in its range (lea of a member, byte reads, a store) gets the first free scratch register when
VC6 colours it before the block's temporaries, and a callee-saved register when it is coloured after them. With bl unavailable,
byte pieces move to other registers via `xor r16,r16; mov r8,r8` zero-extension.

## Candidate (round 17f): dead parameter slots as spill homes
VC6 (/O2 /G5, esp frames) reuses the stack slots of parameters that are already dead as homes for spilled
webs. The slots form a pool ordered by the parameter's death point (its last read in machine order; for
call arguments that is the push order, so the LAST argument of `h6(p0,...,p5)` dies first). Spilled webs,
ordered by earlier last reference (the same key the frame model uses), take the pool in that order, one dword
slot each whatever their size (a char spill occupies a whole parameter slot as BYTE PTR). A slot whose
parameter is still live when the web is created is skipped, and once the pool is exhausted fresh local slots
are allocated. Declaration order, name order and parameter position do not decide. Evidence:
build/class-work/Scout1218/ft/lab/d1.cpp, d2.cpp and their /FAs listings (out/d1.asm, out/d2.asm); Draw_Tile
0x52C230 shows the mechanism (image/run/row in cell_variation's 0x60, row in brightness's 0x58, col in fog's
0x6c, clip_right in height's 0x54, clip_bottom in subtile's 0x34, a product temp in fog's 0x6c) but its first
reuse (0x58 before 0x60) is not yet explained by the pure-spill rule.
Refinement (Scout1218 round 17g): a parameter's slot enters the dead-slot pool at its last slot read, or at the variable's death when
the parameter is assigned anywhere; a parameter rematerialised into a later expression never frees its slot.

## A pointer parameter is promoted whole or re-read per use; split webs come from eviction (Scout1217 lab P)
A pointer parameter used two or more times across calls takes a callee-saved register (one slot load, no home store) when one is free
over its whole range, at any distance. When all four are claimed over its range, even by short loop counters, it is re-read from its
slot into a scratch at every use; VC6 never fits a web into holes between shorter claimants. An original showing a parameter in ebx
with slot reloads at segment starts and holes where temporaries use ebx (Render 0x6A45A0 surface, Mouse_Left_Up 0x49B0F0 cell)
coloured the parameter before those temporaries and was evicted locally; ours colours the temporaries first. The lever is the
parameter's priority against the short claimants, not the spelling of its uses.
Refinement (Scout1217 labs P5/P6): VC6 does not promote a parameter web across a stretch between two consecutive references that
contains two or more loops whose counters live across calls; one such loop, a nested pair, call-free loops or loops outside the web's
range do not count, and any reference inside the stretch resets the count. The web is then re-read per use everywhere.

- **CSE'd member-address webs rank last among callee-saved candidates** (Scout1217 lab U, 2026-11-10; build/class-work/Scout1217/lab/U1.cpp). An address such as `&cell->MapCoords` passed by reference to a call and re-read later takes a callee-saved register only if one is free when it is coloured; otherwise it becomes a scratch with a frame home. If it lands in a callee-saved register in ours, look for which scalar lost instead (Find_Path_Regular 0x427370: ours forwards from_index's def register in ecx to its first use; the original re-reads it).

- **Stored scalars are forwarded unless address-exposed** (Scout1217 lab V, 2026-11-10; build/class-work/Scout1217/lab/genV*.py). A scalar with a frame home has its first use in a call-free stretch taken from the def register, whatever the cursor temporaries, joins, cdq or declaration form (plain, struct field, array element, reference). It is re-read from its home at that first use only when its address is taken somewhere in the function (e.g. `h(&F)`). So an original that re-reads a just-stored local in a call-free stretch has that local address-exposed (passed by pointer/reference, or a member of an address-taken object).
  - Limit (Scout1220 lab W, 2026-11-10; build/class-work/Scout1220/lab/genW*.py): the rule above holds for a first use outside a following loop. When the first use is inside a loop that follows the def, VC6 forwards the def register into the loop and reloads at the latch whether or not the variable is address-exposed; an original that re-reads there means the value did not reach the loop head in a register (in the lab only a call on the path did that).

- **Loop counter vs `this`, and split webs** (Scout1221 labs L1-L4, 2026-11-10; build/class-work/Scout1221/lab). A loop counter outranks `this` until `this` has about 13 references; one in-loop push of the counter is worth 3-4 `this` references; pre-loop conditional candidate blocks count 0.25 each. In-loop candidates never reorder two webs that both span the loop (the live-through penalty cancels); against a pre-loop callee-saved local, two in-loop candidates do lower `this`. A split web's register says nothing about its colouring order. When reading a swap, find the first differing register in the listing (often a short temporary earlier in the function) before tuning the named webs.

- **/Ob2 budget is one running sum per function; arms share it; nested helpers get a divided share** (Scout1219 arm lab, 2026-11-10; build/class-work/Scout1219/arm/). If/else arms are not budgeted separately: sites are charged in source order against one sum and nothing recovers after exhaustion. Root budget is exactly 1000 for a small caller (the sum must stay below it), B = max(1000, 2S) with S the function's own IL anywhere in the body, and the pending-site count does not divide the root budget. Parameterless bodies up to ~36 units are inlined free. Inside an inlined helper the share falls with the caller's pending sites m after the helper's site, about 2B/(m+2) with ~60 units per-site overhead. So "refused in the middle, accepted after" in an original means the refused sites sit inside an inline helper (BulletClass::AI 0x45F710's ballistic step).
  - Forwarding layers (Scout1219 unit 4, 2026-11-10; build/class-work/Scout1219/arm gen5-gen8): declaration style of an inline (in-class, out-of-class, template) is inert. A callee-side forwarding layer (a wrapper member whose body calls an inner inline, e.g. Coord(x,y,z) forwarding to TPoint3D<int>(x,y,z), coord.hpp 270-282) is inlined while its inner body is called out of line once the caller has about 20 or more pending charged sites. So a tiny member with a visible body called out of line at a function's first sites marks a forwarding layer in the callee, not an arm or budget effect in the caller.
  - Qualification (Scout1219 unit 5): the forwarding-layer reading holds only where the caller has many pending charged sites; BounceClass::AI 0x4370E0 calls tiny in-class Vector3 bodies (TibSun vector3.h:79-102, Renegade WWMath vector3.h:98-131; deferred COMDATs 0x437690-0x437710) at depth 1 with few pending sites, and no wrapper/budget/order/TU-count form reproduces it; mechanism unidentified. The 12 + 6a + 4b unit scale is not additive across body sizes (two 600-unit bodies inline, 950 + 50 refuses).

- **Called tiny bodies with a sibling that expands them = per-unit /Ob1** (Scout1219 unit 6, 2026-11-10; build/class-work/Scout1219/bu/x, arm/). Cost scale confirmed: a site of K dword stores costs 12 + 6K units against B in [984, 1000); a refused last site is emitted as a tail `jmp`, not a call (count both when reading refusals). In bounce.obj the accepted BounceClass::Coord 0x436F80 inlines CoordStruct(x,y,z) while BounceClass::AI calls 0x434820 at a fresh-budget site, so budget, arms, nesting, quotas and TU shape are excluded; BulletClass::AI 0x45F710 under /Ob1 has the original's call list exactly. Such units were likely compiled /Ob1 (a recorded option, canonical.RECORDED_OPTIONS), with inline marking in headers deciding expansion.
  - Bullet unit trial (Scout1219 unit 7): population-4423 does not hold under /Ob1. /Ob1 emits Speed/Horizontal_Speed COMDAT bodies the original keeps elsewhere, and an inline-marked function whose in-unit sites all expand gets no body, while the original keeps Create_Bullet 0x463990 and Set_Weapon_Type 0x463BA0 bodies AND expands them (only an unmarked auto-inlined function under /Ob2 does that). The original's facts split across both option sets; the unit stays /Ob2.
  - /Ob1 and header statics (Scout1219 unit 8): /Ob1 emits each header static's `_$E` initializer helper as its own COMDAT, which /Ob2 expands into the HeaderStatics row. An original unit with header statics and no such bodies was compiled /Ob2 (Bounce 4034, Bullet 4423, Particle 4059 all excluded). The recorded /Ob1 precedent (audio events) must be a unit without header statics. The Vector3/Coord/+= calls in those units are /Ob2 refusals whose cause is still unfound.

- **What counts as a pending site after an inlined helper** (Scout1221 budget lab, 2026-11-10; build/class-work/Scout1221/budget, 114 variants; refines the ~2B/(m+2) estimate above). An inlined helper's share is about R/(m+1), m = number of inline call sites after the helper's site in the caller, each counted once whatever its size or charge: charged inlines, tiny parameterless inlines (free but counted), inline accessors, Count(), operator[], operator==, inline parameterised ctors, by-value struct returns, ctor temporaries, the dtor of a temporary whose class has a user-declared dtor (`x = T(a,b)` counts two), `new T[n]` with an inline ctor, `delete[]` with a dtor, forwarding wrappers, smart-pointer operator->, a nested inline helper (one). Each counts once wherever it sits (if-arm, loop; one per arm). Not counted: out-of-line or virtual calls, implicit copy assignment/construction, POD copies, by-value struct arguments to out-of-line calls. So "the original refuses a helper's inner call" means RA2's text has more such sites after it than ours: look for accessors and temporaries where our text reads raw fields.
  - Default arguments (Scout1220 lab Y, 2026-11-10): a struct temporary supplied by a default argument (`P off = P(0, 0)`) counts as a pending site exactly like an explicit `P(0, 0)`; an int default counts nothing.

- **Helper structure decides nested inlining** (Scout1222, 2026-11-10; OwnerDraw 0x5E8720, commit 49d189887). An accessor level inside an inlined helper (e.g. `Get_Record(dialog)` wrapping a dictionary lookup) lowers the nested share at that lookup, so the original's "expand the outer, call Key_Hash/Get_Pointer inside" appears. Splitting a large unmarked helper into tiny real inline pieces lets /Ob2 auto-inline the now-small body (no `inline` keyword needed). New inline helpers or changed signatures add symbols before every later function in the unit, which can flip a declaration-window tie elsewhere (0x5FB270): fix with the real header redeclaration, not filler. Prefer the ra2-decomp twin's helper structure when one exists.

- **Regional callee-saved registers** (Scout1225 labs B-D, 2026-11-10; build/class-work/Scout1225/lab). A web confined to one conditional arm (if/else with a join) whose register is not in the prologue set gets `push r` at the arm's first use and `pop r` before the jump to the join; if a long web owns the register, the arm web evicts it locally (spill at the owner's def, reload at the arm's end). Webs live after the join take prologue registers. A register enters the prologue set with no visible web when a web was coloured in the first pass and later demoted to per-use re-reads (a parameter used in call-crossing loops on both arms). Rare: two verified accepted cases (Send_FrameSync 0x626500, Reset_Radar 0x631D40). UICmnds 0x6F7020/0x6F71E0: the original never gives `name` a first-pass register; ours does.
  - Latch refinement (Scout1226, 2026-11-10; Do_Chrono_Reinforcements 0x63A880): with ONE source latch (which VC6 may duplicate) the loop-entry def register is forwarded into the loop and reloaded at each latch copy; with two source latches the def is stored as an immediate and not forwarded.

- **Return-false exit sharing follows the tail** (Scout1228, 2026-11-10; Is_Clear_To_Build 0x4718B0; toy lab build/class-work/Scout1228/lab/gen3-5.py + rd4.py, 1 s per variant). A trailing `return true;` after the last test (reachable or not) puts VC6 in copy mode: every `return false` gets its own block. An if/else tail with nothing after it gives one shared exit that later sites jump back to; a final non-constant return places the shared exit late. The else-chain order matters (`else if (post || gate) {...} else {...}` keeps that arm's copies), and a joined `||` first arm places the following block after it. A byte flag tested inside a nested `if` moves its base register; written as one `&&` chain it takes the next free byte register.

- **Inlined if-form accessor with a constant argument reorders frame-slot creation at identical code** (Scout1239, 2026-11-11; Explosion_Damage 0x47E2C0). TibSun's `Map[cell].Cell_Occupier(true/false)` member with an `if (bridge) return AltOccupierPtr; return OccupierPtr;` body, at the rocker loop, broke an exact 14/14 frame-slot density tie (same 1,345 instructions): the inlined, constant-folded branch changes pass-1 slot creation order. The twins' ternary body was one instruction longer here. A lever for density ties.

- **Struct homes rank by the whole struct's size** (2026-11-11, Create_Preview 0x61D660, Scout1254). Frame slots are ordered by refs/size, not declaration or first reference. A struct whose other members stay in registers keeps a home sized for the whole struct, so a lone stored dword among 12/16-byte temps marks a promoted Point2D/Rect, and its unreferenced tail explains "extra" frame bytes with no references. A block-scoped address-taken Rect shares its slot with earlier temps; at function scope it is live from the first call. The prologue zero-init order follows the declaration order of register-resident locals (`minx, miny, maxx, maxy` vs TibSun's `minx, maxx, miny, maxy`). Values that look like spilled ints with no raw stores are usually struct members.

- **Declaration count in included headers flips commutative operand order elsewhere** (2026-11-11, Reposition_Sidebar 0x6819A0, Scout1250). Adding one to three member declarations, or merging two distinct names into one overloaded name, in a header the unit includes swaps the load order of `g1 + g2` (two global ints) in an unrelated function of the unit; same-length or distinct renames do not. Spelling, length and hashing are irrelevant: the count of declarations before the unit is what matters. Pure renames that keep names distinct are safe; overload merges and added/removed declarations in widely included headers need the header-users gate (apply_rename catches it). Overloads stay held unless the original evidently declared them as one name. Related: count-calibrated locals.

- **Constant-zero webs are bounded by loop regions** (2026-11-11, IPXManagerClass::Service 0x525F60, Scout1268 lab of 43 variants). Before-guard, preheader+loop+entry test and after-loop each form their own zero web, coloured first-free over its own range. A loop counter's `i = 0` is never a use of the preceding zero web, whatever the loop form or init spelling; placing the counter def before the zero uses ends the web there (compares become `test`, a memory `result` gets promoted). An original whose single `xor` serves both zero compares and a later counter is a colouring coincidence: look for an extra early web holding the zero web's first-free registers, not a respelled loop.

- **`imul reg,[local]` vs `mov r,[local]; imul r,reg`** (2026-11-11, Draw_Pixel_Effects 0x6A7E80, Scout1269 lab of 45 variants). A direct stack scalar is always folded as the memory operand, and the product coalesces with the other factor, which can flip a register tie and lets /G5 hoist the product. A load into a scratch register first is the shape of an indirect operand: a global, a pointer dereference, an inline member accessor read, `volatile`, or a member of a local struct that an inlined callee writes through its address. Frame homes group by size class, so a loaded 4-byte slot among scalars is a scalar. Do not use `volatile` to get the shape (fails the real-codebase test).

- **A loop-invariant scale written on the difference is hoisted late** (2026-11-11, Draw_A_Link_To 0x6D0990, Scout1275). `((i - phase) * 8)` is distributed over the induction variable and `phase*8` hoisted as a late temporary that loses the callee-saved race (frame home, reload at use); the same value as a source variable or `(phase << 3)` is an early web that wins a register. Also: `double arc = -(t*t); ... arc + 1.0` gives `fchs; fadd`, where every one-expression spelling folds to `fsubr`.

- **A block-copied struct parameter joins a loop-head read only with two head uses** (2026-11-11, Draw_A_Link_To 0x6D0990, Scout1275 unit 2). After `last = from` (a by-value struct, copied as an aggregate), VC6 joins the copy's load of a member with the loop-head read of the same member only when the head block uses that member twice. The join shows as an entry `jmp` past the head reload, in-place shifts and the original's store order. With a single use, whatever its IL position, the head read is a fresh load.

- **Conditional blocks before a variable's definition lower its colouring weight** (2026-11-11, Per_Cell_Process 0x500AA0, Scout1280 lab). On the path to a variable's definition, about every two or three conditional IL blocks cost it one reference's worth of priority. Unconditional calls before it, and conditional blocks after it on the other path, are neutral. Copies, casts, inline wrappers, reference aliases and redundant null tests add no references; a CSE-merged second source read counts twice. So a margin outside the block can come from an IL block that folds away in the bytes.

- **A refused return-value ctor is read through its returned pointer; a refused base ctor is not** (2026-11-11, health bar 0x6C3F00, Scout1285 lab). If the refused ctor directly builds an inlined function's return object (depth 1, for example `TPoint3D::operator/` returning `TPoint3D(...)`), every consumer reads the temporary through eax (`mov edx,eax; mov eax,[edx]; ...`). If the refused ctor is a base-subobject ctor inside an inlined derived ctor (depth 2, for example `CoordStruct::operator/` returning `CoordStruct(x,y,z)`), the consumer reads the $T slot. So an original reading a quotient through eax was written on the base type (TibSun `Point3D dim`). The nested return ctor is refused once about 6-7 root-level inline sites follow the site in a budget-1000 body. Empty inline calls and argument temporaries count; an operator+ with two temporaries counts 3; nested sites, sites textually before, and plain IL do not (plain IL raises the budget).

- **Declaration-count ties are inversions of IL creation order, with no symbol-level anchor** (2026-11-11, Scout1287 lab: K = 0..63 probe declarations over Print_CRCs, AI_Build_Defense and Reposition_Sidebar; 17 sweeps). Local names, local declaration order and the probe's kind are inert. The only lever is the IL creation order of the two tied items: swapping an operand pair gives the exact complement table, and moving the definitions shifts the window. No natural form is robust at every K: a header change moves the bad window and never removes it. One-object spellings (`R.X + R.Width`) are hash-consed across sites, so the first spelling decides every site. Template headers act as a pure +7 shift for Reposition_Sidebar, not for Print_CRCs.

- **Inlined helper parameters: by-value ints get their own home; `int &` is a pure alias** (2026-11-11, Tactical::Render 0x6A45A0, Scout1291 lab). A by-value `int` parameter of an inlined helper gets its own frame home and web, so a value threaded through two inlined helpers (`line = A(line); line = B(line);`) shows as two homes with a copy between them, where a single local instead splits at loop boundaries with stores at its definitions. An inlined `int &` parameter adds nothing. A second index read of a vector element inside one iteration is never a spelling under /O2 (fifteen forms all CSE): when the original shows one with base and index in registers, read it as the element web spilled and rematerialised.

- **The count unit for local-count windows is defined locals, not declarations** (2026-11-11, Exit_Object 0x440520, Scout1296 lab). Constructed objects (`Cell qN;`), constant-initialised scalars (`int qN = 0;`) and temporaries count. Uninitialised scalars, inline copy locals, unused labels, typedefs, empty inline calls and TU-level declarations do not. Exit_Object's windows are insensitive to header declaration counts, unlike Reposition_Sidebar's.

- **Under /GR the class hierarchy descriptor's ambiguous bit follows the compile path** (2026-11-13, lane D; docs/ORIGINAL_TARGET_BUILD.md "Fixed compile folder"). VC6 SP3 (C2.DLL 8447) writes bit 4 of a `??_R3` attributes word (1 against 5 for the same class, same source, same arguments) from memory that changes with the length of the compile folder and of the `/I` directory; TMP does not change the bit but changes the order of sections in some objects. Measured on tagtype under `build/laneD/<name>`: path lengths 94, 97-107, 109 give 1 and 95, 96, 108 give 5; terrtype flips at 97-98; campaign (5, as in the original), house and version did not flip over 94-109. Under the fixed layout (folder spelling 34 characters, include 32) every emitted descriptor of tagtype, campaign, terrtype, house and version equals the original's; that layout is not unique (31/33 and 32/33 also match; 33/32, 35/32 and 36/32 do not) and was picked by outcome over these five units, chosen once for every population, so a later /GR unit can still differ (it then keeps its RTTI from original bytes, listed with the field). Without /GR the path changes at most the order of sections in some objects (83 of 1,617), never their bytes. The object cache key names the layout. Widened sample (47 units, 51 multiple-inheritance classes): every candidate layout gets only 76-80% of them right, a different set each, and AbstractClass flips between units under one layout, so the bit follows per-compile memory, not the environment (its handling: DECISIONS "Class hierarchy descriptor ambiguous bit"). TMP length drives the section order of some objects.
- **The four fragile rows hold together at exactly one declaration count, and pure renames never move it** (2026-11-15, lane E1b fragile-row lab: `tools/original_target/fragile_lab.py` renames identifiers in a scratch tree and compiles only the four rows' populations in about 5 s; `build/lab/probe.sh` adds K `struct LabProbeN;` lines at the top of `shared/cd_timer.hpp`, which all four units include). Print_CRCs 0x62A360, WinMain 0x68E280, OwnerDraw 0x5E5150 and Reposition_Sidebar 0x6819A0 are exact together only at K = 0 among K = 0..63. Exact counts per row: OwnerDraw 33 (K = 0 and 31..63, one window), Print_CRCs 23, WinMain 18 and Reposition_Sidebar 16 (scattered, several tie sites each). So every net change in the declaration count before these functions breaks at least one of them. Name length and spelling do nothing: 44 of lane M1's 46 held names, renamed one at a time and then all together, keep all four rows exact. The two that flip rows change the count. Load_Alloc_Data (Unknown_Load_Shape_00495270) becomes a second overload of 0x00495230's name and flips OwnerDraw and Reposition_Sidebar. Technos (unknown_list_a40c20) merges an alias into an existing declaration and flips Reposition_Sidebar. Combined, they also flip Print_CRCs. Consequences:
  - A rename batch is safe for these rows when every new name is distinct and undeclared, or is the same entity's declaration with the same type. Overloads and merges need the lab or the gate.
  - No "natural form" makes these rows count-robust (as Scout1287 found): only K = 0 holds all four. A count-changing name lands only with an evidenced re-roll of every row it flips (DECISIONS row 23).

## Inline constructors and template members the original calls out of line (found in the rebuild, lanes R8-R42)

- Count the image's calls before moving a definition. `rebuild/tools/expansions.py HEADER OLD NEW SYMBOL ADDRESS`
  declares one inline function without a body for one run, compiles every unit and sets each exact row's source sites
  against the image's calls to the copy (lane R42). TPoint3D<int>(x, y, z) 0x41B630: 60 image calls in exact rows
  against 859 source sites, 799 expanded; Cell(int, int) 0x42AD30: 451 against 3,169, 2,718 expanded; TPoint2D
  ::operator== likewise. The in-class definitions are right: the out-of-line sites are per-caller budget outcomes, and
  a header change that stops the expansion at one parked row breaks hundreds of exact ones.
- An out-of-class template member reached through another inline expansion (DynamicVectorClass's constructor inside
  an inlined WaveClass(NoInitClass), Add, the copy constructor, GenericNode's constructor) is the usual parked
  difference: the original calls it, the rebuild expands it (WaveClass::Load 0x7221D0, Search_For_Tiberium_Weighted
  0x4CBB40, TeamTypeClass::Suggested_New_Team 0x6BED50, RulesClass::Initialize 0x6433A0; lanes R10-R26). It is the
  caller's budget, not the header form: Load with only the placement new expands every level, and two or three more
  Swizzle_Pointer calls ahead of the loops turn the constructor into a call as in the original (lane R25, scratch only).
  So the original's caller was wordier before that site; look for its missing statements or calls in the reference
  texts, never for padding.
- Found in the rebuild (lane F21, high): the missing sites of such a row can be a member grouping in the class, not a
  statement of the caller. WaveClass::Load 0x7221D0 (305 bytes off through six lanes) is exact with the twin's
  wave.h: ra2-decomp declares the six active wave points as one nested block (`struct ActiveWaveStruct { Point2D
  StartMiddle; .. } ActiveWave;`) where the archive has six Point2D members. Six empty Point2D constructors are free
  sites; the block's compiler-made default constructor is one site of its own ahead of AffectedCells in the expanded
  WaveClass(NoInitClass), and DynamicVectorClass<CellClass *>'s constructor 0x7246D0 is then called as in the image.
  When comparing a twin's header, compare the member declarations structurally (nesting, grouping), not only for
  added or missing members: lane R42 had recorded this header as "differs only by YR members".
- Found in the rebuild (lane F21, high): a never-referenced empty function in a unit is a lead for its parked rows. RA2
  emptied SuperClass::Deactivate_Firestorm(int, bool) but kept the definition (0x69E980, `ret 8`, at the archive's
  place between Place and Is_Charging) and its two calls in Discharged 0x69D090, which /Ob2 expands to nothing: no
  call in the image, but two sites' worth of root size. A draft that drops such calls "because the image does not make
  them" comes out a few call statements short of the budget and loses a late nested expansion (163 bytes there; exact
  with the archive's calls restored). Check the stack-argument count of an unreferenced `ret N` stub against the
  archive function defined at the same place in the unit before naming it a hook.
- Found in the rebuild (lane F21, high): a bool function returning `a || b` builds the result as 0/1 in eax (`xor eax,
  eax` / `mov eax, 1`), the same body an int function with `return(1)`/`return(0)` gives; callers then test `al`.
  IonStormClass::Is_Ion_Storm_Pending 0x51FC30: the int body with a second bool prototype for callers was never needed.
- Found in the rebuild (lane F21, high): `x == false` costs a root one IL unit more than `!x` with the same code, and
  one unit can decide the last site: TechnoClass(NoInitClass) 0x6C1F10 expands Technos.Add as the image does with
  `if (found == false)` and calls it with the references' `if (!found)` (93 bytes). Such a form is a hand-made
  variation when no reference has it (variation_candidates.csv), but it sizes the deficit: when one out-of-line call
  statement of padding flips a site, look for a one-token difference before a missing statement.
- Found in the rebuild (lane F21, high): an explicit specialization of a template member is an ordinary function for
  the inliner, so it falls under the auto-inline size cap that template members escape. map.cpp's `template<> bool
  VectorClass<PassabilityType>::Resize` (written so 0x56BCD0 has a body while its only emitter, Zone_Reset, is parked)
  makes the instantiated DynamicVectorClass<PassabilityType>::Resize 0x56BE10 a 64-byte call where the image expands
  the base Resize (176 B); without the specialization both come out exact from vector.h once Zone_Reset's guard is
  open. It is the techtype 0x6DF8C0 case in "Later inline sites of a long reader, and specializations left behind": the
  specialization leaves when the emitter opens.
- Tell the budget from depth or helper shape with a pad probe (`rebuild/tools/inline_probe.py --pad`): when a few
  expansions of padding at the top of the caller flip the site (Tactical::Draw_Fence_Placement 0x6A5D70: one
  Adjacent_Cell), it is the budget; when 0..12 never flip it (HoverLocomotionClass::Process 0x4FBFC0, reinf
  Do_Reinforcements 0x639970), the original reaches the callee through a different helper level or form (lanes R15, R17).
- In a chain of `||` tests that each build an offset, the last operand before the Center_Coord call is the one
  expanded: a sixth test in AircraftClass::Fire_At 0x415790 moves the expansion to it (lane R12).
- Found in the rebuild (lane F22, high): two texts with the same final instructions can share frame slots
  differently: a store repeated in both arms of an `if`/`else` is merged into one again, yet the layout changes
  (not isolated in a lab; the likely cause is the variable's reference count at layout time). WOL_Wait_Callback
  0x73E100 was 23 bytes of slot numbers only (601 = 601 instructions, every call agreeing) with its two lookup blocks
  written alike. ra2-decomp's twin writes the second block's link `if (last_user == NULL) { list = new_user; last_user
  = new_user; } else { last_user->next = new_user; last_user = new_user; }` and the first with the archive's single
  trailing assignment; the code is the same 601 instructions either way, and with the twin's form the image's
  sharing follows (both Wstring names in one slot, the ping handle with the first list).
  When a slot-only miss has two sibling blocks, read the twin for a statement repeated in both arms of one of them.
- Found in the rebuild (lane F22, high): which of two `memory + register` sums of a compare is loaded first in an
  expanded helper is a tie the caller's locals decide, not the helper's text. Union's `result.X+result.Width <
  rect2.X+rect2.Width` (trect.h, the same text in TibSun, ra2-decomp, mischa85 and Red Alert) loads rect2's sum first
  out of line (0x45EFE0) and wherever one sum is register plus register; where both are memory plus register the
  order moved with the caller's tail in BuildingTypeClass::Get_Draw_Rect 0x45E290 (ra2-decomp's named `Rect
  drawrect` filled member by member: the image; two int locals passed to a Rect temporary: the other order, 5 bytes;
  the archive's `Rect(x, y, rect.Width, rect.Height)`: 17). File-scope declaration counts (lane F9) and named ints
  added inside one arm (Damage_Low_Bridge_EW 0x55DEF0 probes, still 5 bytes) do not move it. A YR twin that is matched
  with the same text can show the other order at the same site (YR 0x57BCF0), so check the twin's image before
  taking its text as evidence for the order.
- Found in the rebuild (lane F22, high): two expansions of one member in one function can order the same subtraction
  chain differently, and no spelling of the member reaches the odd one. SidebarClass::Activate 0x67E210 expands the
  row count in both arms; the if arm, where a second chain shares Height and StripTop in registers, subtracts
  StripTop before the side's extra as Get_Row_Count 0x6820A0 does out of line; the else arm's lone chain subtracts
  the extra first. Seventeen member and open-coded spellings of the twin's shape and five spellings of the two row
  members leave our else arm in the out-of-line order (58 bytes, three instructions). Find which arm a chain
  difference is in from the calls around it before reading the dossier's hunk as the first site in source order.
- Found in the rebuild (lane F22, high): a helper whose out-of-line body is exact two ways is decided by its callers'
  sites. MapClass::Spring_Low_Bridge2_Destroyed_EW 0x55FB90 is the image with `while (Is_Low_Bridge2(tmp))` and with
  the range test written in place (`overlay = Map[tmp].Overlay; } while (overlay >= 0xCD && overlay <= 0xE8)`,
  ra2-decomp's shape for the first kind): the image expands the predicate inside it either way. But the predicate
  form is small enough to be expanded into Damage_Low_Bridge2_EW 0x55F020 (the predicate then left as a call, 34
  calls for 27, 1,214 bytes off), while the in-place form stays a call there as in the image (5 bytes left). When a
  draft shows a callee's inner calls where the image has one call to the callee, respell the callee's inner helper
  uses in place before spending the caller's budget.

## Literals, function statics and data order (found in the rebuild, lanes R10, R22, R25)

- VC6 folds `1.0 / UINT_MAX` to exactly 2^-32, not to the 1/4294967295 the image pools; write `1.0 / 4294967295.0`
  as main does (mapgen's RMG scale, lane R25; main's literal form for the same constant in Scout863). The row compare
  binds literals by address, so the wrong fold shows only in the data bytes the build compares.
- A unit's initialised constants, file-scope and function-local alike, are emitted in text order, one run per
  declaration group. A gap after a data symbol is first a declaration-order question: mapgen's 4 bytes after Init_Map's
  float `_waterfall_chance` closed when the variable moved to file scope just before Init_Map as ra2-decomp declares it
  (mapgen.cpp:3254), and Get_Angle_Score's weights declared in the image's order (random 2.5, length, angle) laid out as
  the image holds them (lane R25). The order of runs between functions can still differ from the image's (Init_Map's
  run before MapRegionClass's there), which a per-symbol compare does not depend on.
- One object holds one select-any copy per distinct literal. A second or third byte-identical constant inside a unit's
  function-statics block, read by one function and placed in the order of the functions that read the statics, is a
  named `static const` of that function (mapgen 0.7 at 0x7A5CB0 read by Seed_River, 0x7A5D70 read by
  Find_Dirt_Road_Tile; 15.0 at 0x7A5CE8, Create_Tiberium's `_distance_scale`; lane R22; DECISIONS "A byte-identical
  floating constant"). The plain literal binds to the pool copy, which may be one kept from an earlier object (15.0 at
  0x7A5398, also read at 0x530C24): a literal that lands on another unit's pool address is link-order evidence, and one
  that cannot (fly Process_Landing's 0.02 binds to 0x7A7F30, the original reads 0x7A0FF8) stays a named static until
  a binding is evidenced (lane R10).

## Select-any COMDAT copies and header-emitted data (found in the rebuild, lanes R7, R17, R19, R35, R43)

- The linker keeps one copy of each select-any COMDAT image-wide, from the first object in link order that defines it,
  and keeps it even under a link that kept unreferenced code. Where the kept copy sits is link-order evidence: palette's
  VectorClass<HSVClass> constructor 0x605DA0 and DynamicVectorClass<HSVClass> 0x6051F0 are palette's own object tail
  (lane R7); radsite's object, not ramfile's, emits the twelve RadSites vector members 0x637F90-0x638310 right after its
  last function (lane R17). A copy our object emits that the image holds elsewhere is the discarded duplicate: compare
  it with the kept one (DECISIONS, select-any second half).
- Template copies that only a parked caller instantiates disappear with its guard and come back with it: 72 of the
  156 rows exact with the guards open (7.6 KB) are held that way (lane R43, tail_holders_r43.csv); Dropship_Screen's
  effect-vector copies and Combat_Damage's two Smudge copies (lanes R19, R31) are examples.
- `__uuidof(I)` is its own select-any GUID COMDAT, separate from the `IID_I` .rdata copy: building's IPiggyback rows
  refer to 0x7CFC30, while IID_IPiggyback is 0x7A2050 (lane R19).
- System headers can emit zero-initialised select-any .bss objects no code references: wonline's ATL 3.0 headers
  emit CComApartment::ATL_CREATE_OBJECT (4 B) and CComModule::m_libid (16 B), which fill the hole 0xB2ACAC-0xB2ACBF
  exactly. Separate COMDATs are ordered by the linker, so the order inside the hole is our object's, a hypothesis; they
  are bound as a group (lane R35; DECISIONS "Unreferenced zero-initialised select-any COMDAT .bss objects").

## Adopted Tiberian Sun text and routines RA2 lacks (found in the rebuild, lane R45)

- Found in the rebuild (lane R45): routines Tiberian Sun has and RA2 lacks show up as unresolved calls in parked
  rows. Before writing a call against an adopted declaration, check the image's call targets at that site: drive and
  ship Start_Of_Move call RadioClass::HasAnyLink 0x636F10 where TibSun's text calls In_Radio_Contact, and
  VocClass::PlayGlobal 0x713DB0 where it calls Sound_Effect(VocType). `rebuild/tools/declared_never_defined.py`
  lists the declarations the tree carries with no RA2 body (rebuild/manifest/declared_never_defined.csv); a
  declaration leaves its header when its last user calls the image's routine instead (DECISIONS, "Members declared
  in adopted Tiberian Sun headers that RA2 never defines").

## Measuring a nested inline budget in the unit itself (found in the rebuild (Fable trial), lane FT1)

- Found in the rebuild (Fable trial): a callee's IL size can be read inside its own unit, with the unit's headers and
  spellings, by `rebuild/tools/il_lab.py`: a small root `{ Spend(); f; }` has the floor budget 1000, the inline
  `Spend` (constant stores: 12 empty, 6 per array element, 4 per scalar) is charged first, and f expands iff its
  size fits what is left. ownrdraw, 2026-11-20, to 2 units: Dictionary keyHash 48, a node's scalar deleting
  destructor 50, ~WinData 50, ??_GWideWstring 50, getPointer 132, WinData::operator= 132, Set_Wide_Text 116,
  NodeList::Remove_Node 140, shrink 248, remove(key, value) 378, remove(key) 62, Restore_Child 106. Sweeping the
  spend past f's own size lists the thresholds of f's nested sites in order, in f's own budget units.
- A compiler-generated scalar deleting destructor (`delete node` of a class with a non-trivial member) is an
  ordinary charged site (50 here, over the free limit of 40), with the implicit destructor and the member's
  destructor decided inside it: the image's `call ~WinData; push node; call operator delete` at one delete and a
  whole expanded destructor at another are the same source statement under two budgets.
- An accepted nested site charges its parent's remaining budget, so the states of one body are not ordered by "more
  budget, more expansion". Dictionary<K, WinData>::remove(key, value), as its body's budget grows: (A) the second
  delete calls ??_G; (B) from 744 it expands ??_G and calls ~WinData; (C) from 754 the first shrink's keyHash is
  accepted and its 48 units send the second delete back to a ??_G call; (D) from 792 both are expanded. The image's
  OwnerDraw::Combo_Drop_Proc 0x5EAD20 is state B, a 10-unit window; the rebuild's text sat one unit under it.
  The sums of the measured sizes miss these thresholds by 2 to 34 units once nested bodies are accepted: measure the
  thresholds, do not add sizes.
- Padding the top of a long root is not a ruler for a late site. Earlier nested sites of the root flip as its budget
  grows, so the budget reaching a late site is a sawtooth: in Combo_Drop_Proc 24 `GetFocus();` statements left the
  late remove in state A and 25 put it in D, while 16 to 18 global stores put it in C; state B was never reached that
  way. To measure the gap at a late nested site, shrink the nearest enclosing callee in a scratch copy instead
  (delete trailing statements that are not inline sites): only that site's budget moves, by the removed size over the
  product of the enclosing N. Removing Restore_Child's last call statement (6 units) reached state B, and removing
  all four trailing statements (about 44 units) stayed in it: with a divisor of about four between Restore_Child and
  the innermost body (inferred from these two points, not measured), the deficit is one or two units of that body.
- When a late site is within a unit or two of its window, look for spelling differences that cost single units in
  the callees above it before reshaping the root: an explicit cast is one unit, and a reference cast at every call
  site of one table (`table.remove((unsigned int const &)window)`) or inside a template member (`hashFunc((K &)key)`)
  repeats that unit in every caller and callee of the family.
- Found in the rebuild (Fable trial): a constructor with a long initializer list is a root whose member
  constructor sites share one budget of 2*S, each decided with what is left divided by the sites still to come.
  RulesClass::RulesClass 0x640B80 (533 entries, 83 vector members): the image expands TypeList's and
  DynamicVectorClass's constructors at every member, calls VectorClass's at 82 of them and expands it only at the
  last vector member, where few sites remain. The chain here is TypeList<int>() 58, DynamicVectorClass<int> 78,
  VectorClass<int>(int, T const *) 138 units; the rebuild's root is 7 to 12 units short at that last member (two
  probe stores in the body flip it, one does not, sixteen expand the member before it too).
- What does not move such a budget: the spelling of constant initializers. TibSun's and ra2-decomp's forms
  (`1.0/60.0`, `M_PI/2`, enumerators for `(CrateType)2`, `0` for `(char)0`) and integer literals for 66 double
  members (`TunnelSpeed(1)`) left the call list unchanged: constants are folded before the size is taken.
- What does: an implicit integral conversion of a parameter handed on to a base constructor is counted.
  `DynamicVectorClass(unsigned size, ...) : VectorClass<T>(size, array)` over `VectorClass(int size, ...)` is a unit or
  two larger than the same text with an `int` parameter, and over 83 chains that alone closes the RulesClass
  constructor (probe: exact, rules 152/156). It is not the answer: the signed parameter loses the same rows the
  unsigned VectorClass parameter loses (house 2, palette 1, smartdeform Commit_Deform_Grid, vein
  Build_Growth_Queue), and RA95, TibSun, ra2-decomp and mischa85 all declare it unsigned. Those rows fix the
  chain's size as it stands, so the constructor's missing 7 to 12 units are in its own root, not in the chain.
- Found in the rebuild (Fable trial): an inline wrapper spelled out by hand costs its site. The nested budget of a
  site is what is left divided by the inline sites from it to the end of the body, so a free inline call later in
  the body lowers the share of every nested site before it without emitting anything. Westwood's
  `Random_Pick(a, b)` (ccrand.h: `return(T(Scen->RandomNumber((int)a, (int)b)));`) is such a site; a draft that
  calls `Scen->RandomNumber(a, b)` directly compiles the same call and has none. MultiplayerGameMode::
  GenerateStartingUnits 0x5B8060: the image calls the infantry vector's Clear out of line at the early return and
  expands the unit vector's destructor right after it (the later site has fewer sites after it, so a larger share);
  three extra inline sites after the return (probe) reproduce it, and the two picks written through Random_Pick are
  exact. MapClass::Collapse_Cliff 0x562F50, hard on main (Ob2Apply519 reshaped a callee for it): its six draws
  through Random_Pick are exact with nothing else changed. When the image calls a small inline helper early in a
  body that our text expands, count the later statements that Westwood would have written through an inline
  wrapper (ccrand.h's Random_Pick, Sim_Random_Pick, Percent_Chance, Probability_Of) before reshaping anything.
- Found in the rebuild (Fable trial): the same holds for a unit's own out-of-line function whose body a draft
  spells out by hand. RulesClass::Initialize 0x6433A0 read [Maximums] inline with a static of its own while the unit
  defines Heap_Maximums; written as the call (which /Ob2 expands, as ra2-decomp's twin has it) the root is smaller
  and the later CCINIClass constructor calls GenericNode's constructor out of line, as the image does.
- A cheap direction test for a row whose image calls a helper that our text expands: add K empty inline calls
  (`static inline void Site(void) {}`) before the function's last statement in a scratch copy. If the image's call
  list appears at a small K, the original has that many more inline sites after the helper (or as much less budget):
  look for wrappers and for the unit's own functions written out by hand in the rest of the body. If no K helps,
  the cause is not a later site (a deeper wrapper level, the 35000 cap, or the text).

## Explicit zero initializers of class members in a constructor's budget (found in the rebuild (lane F2))

- Found in the rebuild (lane F2): a member whose default constructor zeroes it and the same member written out with
  zero arguments in the initializer list compile to the same stores, but they are different inline sites of the
  root. `RGBClass(void) : Red(0), Green(0), Blue(0) {}` at a member the list omits is an implicit site with no
  arguments; `RadColor(0, 0, 0)` is a call of the three-argument constructor whose three converted arguments are
  counted in the root's size S (budget 2*S). RulesClass::RulesClass 0x640B80 was 7 to 12 units short of expanding
  VectorClass<int>'s constructor at its last vector member (FillEarliestTeamProbability); ra2-decomp's twin lists
  `RadColor(0, 0, 0)`, `LineTrailColorOverride(0, 0, 0)` and `ChronoBeamColor(0, 0, 0)` where main's and mischa85's
  texts leave the three colours to the default constructor. With those three initializers the constructor is exact
  (7,768 B) and the two VectorClass constructor copies behind it (0x654960, 0x6549B0) bind; nothing else changed.
- Reading it from the image: zero stores to a class member in the middle of the list, in member order, where the
  member's type has both a zeroing default constructor and a value constructor, do not say which was written. When
  a long constructor is a few units short at a late site, compare the reference twins' initializer lists for
  members our list omits before measuring anything else; main matched this row only because its vector chain was
  a unit smaller per member (both size parameters unsigned), which hid the three missing initializers.

## Twin statements, inline predicates and charged probes (found in the rebuild (lane F2))

- Found in the rebuild (lane F2): before measuring a row that is a few budget units off, read the matched or
  near twin's text of the same function for calls our draft spells out by hand. Each of these was the whole cause:
  an inline predicate (`Road_Tile_Set(tile)` for `tile != ISOTILE_NONE`, seven sites in
  MapGeneratorClass::Generate_Rural_Roads 0x58A1B0, the K=2 trailing-site lead); inline.h's
  `Distance(coord1, coord2)` for `(a - b).Length()` (Explosion_Damage 0x47E2C0: the image's three calls of
  TPoint3D<int>'s constructor are operator-'s result inside the charged wrapper); `groups.Delete_All()` for
  `groups.Clear()` (the image's virtual Clear followed by Resize(len) is Delete_All's body); and a constructor's
  base-initializer form (`Coord(Point2D const & pt, LEPTON z) : BASECLASS(pt.X, pt.Y, z) {}` as ra2-decomp has it,
  against the TibSun archive's member assignments: the same stores when expanded, a call of TPoint3D<int>'s
  constructor where the budget is short, Tactical::Draw_Shroud 0x6A7820). That header form was rechecked over all 280
  includers of coord.h: no exact row lost, and Tactical::Draw_Tile_Shadows 0x6A8240, whose text already equalled its
  matched twin, became exact with it.
- A charged probe measures a deficit that out-of-line pads cannot. An inline function of constant stores
  (12 + 6 per array store, so 42 at the least: 40 and under is free) called at the top of the root charges that
  many units before every later site, whatever the root's budget; `GetFocus();` pads only raise 2*S, which is
  nothing while the root sits on the 1000 floor. Sweep the spend upward until the image's call list appears, then
  add pads to the smallest working spend: when a pad of 8 budget units takes the list away again the root is above
  the floor, and spend minus pads brackets the deficit (HouseTypeClass::Read_INI 0x4F9550: a spend of 42 gives the
  image's list, two pads lose it again, so the original has 27 to 34 fewer budget units at the second list reader).
  Trailing-site probes (K empty inline calls) must stand after the site in question; sites before it do not count
  in its N.
- il_lab.py read at a finer step lists a reader's states in order. TGet_TypeList<UnitTypeClass> in houstype (size
  216): the list's Add is called and both TypeList copies expanded from 756 to 811, Add expanded and the copies
  called from 812 to 959. The image's second reader is in the first state and ours in the second, one step apart:
  a deficit of a few units at the reader's own level, which is 27 to 34 at the root because the reader's share is
  what is left divided by the ten or so sites after it. TechnoTypeClass::Read_INI 0x6DAF60 shows the same family
  (five of six Get_VocType_List statements call VectorClass<int>::Clear in the image; a top spend of 192 fixes
  the first, 372 three of them).
- A callee of 41 to 46 units is not free. TPoint2D<int>::operator== measures 46 in infantry (il_lab), DirType::
  Direction 98 with the comparison nested at 144, Move_Coord 90, Coord(int, int, int) 42 to 44 and TPoint3D<int>'s
  constructor inside it 46 to 48. DirType::Direction's `if (coord1 == coord2) Facing = 0;` leaves a call whose
  result is dropped when the comparison is refused: the image has it in FlyLocomotionClass::Nearing_Target,
  HoverLocomotionClass::Process and Motion_AI and twice in InfantryClass::Start_Driver. In Start_Driver the image
  refuses the comparison at both statements while expanding everything inside Move_Coord beside it; no budget at
  the root gives that (30 trailing sites refuse the comparison and Coord's constructor together), so the
  original's Direction sits one inline level deeper there, as hover's Motion_AI already has it through a
  unit-local `Facing_To` (ra2-decomp's name). A plain `Facing_To(Center_Coord(), headto)` in infantry overshoots
  (DirType::Direction itself is called), so the wrapper's own shape is still open.
- Found in the rebuild (lane F2): the order in which an expanded TPoint3D<int>::Length converts its three members
  (fild X, Y, Z or Y, Z, X, with the products taken in the reverse order) is not fixed by Length's text. In
  Explosion_Damage three expansions of the same `(a - b).Length()` give Y, Z, X at the two cell sites and X, Y, Z
  at the third; the image has X, Y, Z at all three. Not the wrapper's spelling (Distance or Distance_To at any of
  the three), not the declaration count (12 extra function types), not the root budget (pads). A fourth Distance
  site later in the function (probe) turns the first inline sites to X, Y, Z, and removing the third leaves the
  first two as they were: the order follows the other expansions of Length in the function. Rows that carry a
  second Length with named locals (`Length_YZX`, the rocket's two Ground_Distance twins) are probably this effect.
- An adopted twin can bring a unit-local helper that the structure budget counts. AnimClass::Flaming_Guy_AI
  0x423120 is exact with ra2-decomp's `_Move_Coord` (y before x, a named result) where inline.h's Move_Coord gives a
  constructor temporary and x first; the image has the first shape there and the second in other units, and
  ra2-decomp keeps both bodies too. One name with two bodies is a ruling, not a draft: the row stays parked with
  the exact candidate recorded.
- The trailing-site count names the wrappers. InfantryClass::Assign_Destination 0x501CE0 answered the probe at K=3,
  and ra2-decomp's twin has exactly three inline calls our draft spelled out: `As_Unit(target)` and
  `As_Building(target)` (their cast.h: a null test and an RTTI test around the cast) and
  `Begin_Piggyback_Locomotion(Locomotion, piggy, walk)` (their piggyback.h). With the two headers adopted the row
  is exact. The same checked casts were already in the tree as unit-local helpers (team `_As_Cell`, unit
  `Unit_As_Cell`/`Unit_As_Building`/`Unit_As_Unit`, building `Techno_As_Foot`, written as conditional
  expressions); the shared if/return bodies replace all five with no row lost, so one shared definition serves
  both spellings' rows.
- ra2-decomp's unit sources carry their inline wrappers beside the functions that use them (39 `static inline`
  helpers in their wonline.cpp alone). Three wonline rows fell to them in minutes: Update_Buddy_Profile 0x7562B0
  (seventeen `Set_Text(window, text)` calls for hand-written SendMessage(0x4B2) lines), Poke_The_Host 0x750F60
  (`Current_Channel_Type()`, the guard's "one more inline call site"), and with them the out-of-line
  Dictionary<Wstring, Ladder>::getPointer under its own name. For a parked row with a twin, list the twin unit's
  `static inline` definitions above the function first (Connect_To_Server's twin has six: Strip_Server_Prefix,
  Pick_Locale, Set_Locale_Entry, Apply_Locale, Check_Locale, Wait_For_Event).
- A guard whose difference is only immediates of zero (`push 0` for `push 0x7FE6CC`) is unbound references, not
  text: open it and run `rebuild.py check UNIT --learn` (Pick_Lobby 0x744090, 19 bytes, five references).
- A function-local static of a newly exact row can strand the unit's data section: CellClass::Wall_Update's
  `_offsets` (0x7D2B58) is followed in the image by the statics of Closest_Free_Spot, which is parked, so the
  object lays Clear_Icon's tables 36 bytes early, pads the next one by 4, and the per-symbol data compare refuses
  the section. Such a row lands with the parked neighbour whose statics lie between, not alone.

## Later inline sites of a long reader, and specializations left behind (found in the rebuild (lane FH1))

- Found in the rebuild (lane FH1): in a long root an early nested site sits on a knife edge that every later inline
  site of the root moves. TechnoTypeClass::Read_INI 0x6DAF60 (12,659 B): the image calls VectorClass<int>::Clear
  for the temporaries of five of the six Voice list statements and the DynamicVectorClass<int> copy at +0x1A06,
  where the draft expanded them. The destructor's nested share is what is left divided by every inline site after
  it in the root (hundreds here), against a Clear of about 76 units (il_lab, read in houstype), so one site more
  or less later in the function flips a statement. A charged probe at the top needs 192 units for the first
  statement and 372 for three (lane F2); the same effect is ten inline sites the draft spelled
  by hand, all in ra2-decomp's twin text at the same places: the unit's own `_Scale_To_256` for the Speed= clamp
  (one site: the first Clear and the copy), the eight recoil statements as `setter(ini.Get_Int(..., getter()))`
  through TurretControl's accessors where main's coined Get_Recoil helpers had one site each (eight more sites:
  three Clears), and the unit's own out-of-line `Has_Turret_Weapons()` at the art section's turret test (the last).
  Count sites before measuring: list the twin's callee vocabulary against the draft's
  (`grep -o '[A-Za-z_:]*(' | sort | uniq -c`), and read every callee the twin has and the draft lacks.
- An accessor that Yuri's Revenge keeps out of line at the end of a unit, among the template copies, is the class's
  own inline member in RA2 (TurretControl's eight at 0x717A30-0x717AD0, the VoxelLibrary load test at 0x717AE0):
  the larger YR root ran out of budget and called them, RA2's expands them all and emits none.
- The scheduling of a member store against the next statement's loads says how the value arrived. With ccini.h's
  `Get_VocType(section, entry, (VocType)member)` each sound member was stored before the next default was loaded;
  the image loads the next default first and stores just before the call. ra2-decomp's unit-local
  `Read_Sound(ini, section, key, int fallback)` (int in, int out, no enum conversion at the store) gives the
  image's order at all twenty statements. The opposite case is HouseTypeClass::Read_INI 0x4F9550: the image
  stores Prefix before loading FirepowerBias, and `Prefix = prefix[0];` lets the store slide down; only a store
  through a reference keeps it (ra2-decomp's `char & p = Prefix; p = prefix[0];`; memcpy, a pointer cast and
  `*prefix` do not), which says the original assigned through something that took Prefix by reference.
- An explicit specialization written to emit one out-of-line template row while its only natural emitter was
  parked must leave when the emitter opens. techtype carried `template<> VectorClass<ParticleSystemTypeClass const *>
  ::operator=` so that 0x6DF8C0 had a body; a specialization defined after its first use is always called, so the
  TypeList copy constructor 0x6DF9E0 that Read_INI emits compiled with a call where the image expands the
  assignment (135 of 136 bytes off). Without the specialization the template's own member expands there and
  Read_INI's two out-of-line calls emit 0x6DF8C0. When a newly opened row's template copy differs by an inner call,
  search the unit for `template<>` first.
- Where an inline member's body lives can move a count-sensitive row elsewhere. TurretControl's eight accessors
  defined in the class flipped sidebar SelectClass::Action 0x6809F0 (4 bytes; the known count-sensitive row);
  declared in the class and defined `inline` in techtype.cpp, their only user, as ra2-decomp lays them out, 98
  includers keep every row and planmgr's parked count-sensitive Planning_Update 0x614010 is exact again.
- A coined stand-in class costs what its members cost, not what the original's did. HouseTypeClass::Read_INI
  0x4F9550 sat 35 to 42 budget units over the image at its unit list reader through several lanes (a charged 42 at the top
  was exact but for the probe; or one trailing site with 41 to 160 more root budget). ParentCountry was
  ra2-decomp's CountryName, a struct written to reproduce the stores; the tree's own TStringID<24> (IniName's type:
  same 25 bytes, same constructor code) has an operator= that returns by value, whose copy the compiler drops from
  the code but counts in the size, and with it the call list is the image's and the unit is whole (90 rows).
  When a root is a few tens of units off and holds an assignment or construction of a small helper class, ask
  whether the tree already has the real class for that member before measuring: il_lab there read
  CountryName(char const *) about 72 and its operator= 56, TypeList operator= 54 (DynamicVectorClass's 64,
  VectorClass's 188), copy constructor 62 (DVC copy 88), ~TypeList 50 (Clear 76), Add 142, TypeList() 58,
  Delete_Index 106. Name() is nearer the image than IniName in that root (IniName needs a spend of 150 to 204).
- A count-sensitive row can sit on a single count: with houstype.h one struct lighter, sidebar SelectClass::Action
  is 4 bytes off at +0 and exact at every probe from +1 to +16 declarations, while queue's parked 0x62A360 came
  back at the same change. Probe both directions and run countsens before deciding what a header change costs.

## Hand-written blocks in a reader's root, accessor conditionals and named-local ties (found in the rebuild (lane F2, high))

- Found in the rebuild (lane F2, high): a reader root that is a few units short at a late site can be missing root
  text, not carrying extra sites. RulesClass::Combat_Damage 0x646C60 called TGet_Class for its last particle system
  where the image expands it (9 to 16 budget units short); main had closed the gap with eighteen named int locals
  (`int x = ini.Get_Int(...); Member = x;`), and the rebuild then needed non-const type pointers on top. ra2-decomp's
  twin writes the two elite warheads out by hand (`{ char name[128]; WarheadTypeClass const * fallback = V3Warhead;
  V3EliteWarhead = ini.Get_String(...) ? WarheadTypeClass::Find_Or_Make(name) : fallback; }`): a block is the root's
  own text (it raises S, so 2*S) where a TGet_Class call is a charged site, and the expanded reader and the block
  compile to the same instructions, so the image cannot show which was written. Measured in the unit: direct
  assignments with both readers 549 lines off, one block 240, both blocks exact, both blocks with the named locals
  105 off the other way (an overshoot: the smudge and anim list readers expand too far). Try a twin's hand-written
  block against the clean direct text, not on top of a draft that was already padded. The `fallback` local does
  work: with the member named in the conditional the default is read after the call (10 lines).
- This is the reverse of the wrapper lesson (lane FH1): there the draft spelled out by hand what the original called
  through an inline; here the draft called an inline where the original spelled it out. Both show only in the
  budget. List the twin's blocks and its callee vocabulary before measuring either way.
- A conditional over two parameterless accessors is not the same tree as one over a flagged accessor.
  `x = bridge ? cell.Cell_Bridge_Occupier() : cell.Cell_Occupier();` leaves the value in eax on both arms and copies
  it at the join (`mov esi, eax`); `bridge ? cell.Cell_Occupier(true) : cell.Cell_Occupier(false)` (the inline's own
  conditional folded twice) and the if/else form load the destination register in each arm. The image has the first
  in the train block of both While_Moving copies (0x676F60, 0x4A1000) and in Explosion_Damage's rocker loop
  (0x47E2C0), where main used a reference alias (`ObjectClass *& ref`) or an inline member and an earlier lane an
  occupier local; ra2-decomp's twin of Explosion_Damage has `Cell_Bridge_Occupier() : Cell_Occupier(false)` at that
  place. When a join copies a register that both arms could have loaded directly, look for a second accessor of
  the same field before adding a local.
- `DirType(facing).As_Dir8()` and `Dir_Facing(facing)` differ only in what they read (Raw, the whole word, against
  Facing), and VC6 narrows both to the same dword load; but the order of that load against a neighbouring stack
  load differs. In While_Moving the track jump's `tnum` loads nextface first in the image: no spelling of the sum
  (operand order, `+=`, a named facing, an int nextface), no named-local, data-key or call-pad probe and no header
  declaration count moved it; As_Dir8 at that one statement did, while the turn test a few lines above is right
  through Dir_Facing. A swapped pair of loads next to an inlined DirType conversion is the accessor, not a tie.
- Porting an accepted body with refused forms into clean text: score each of the old forms alone, then all, then
  all but one, then pairs. While_Moving (5,085 bytes off as adopted text) was 26 lines off with all thirteen of
  main's forms and looked as if every one was needed (each removal cost 20 to 450 lines); with three of them
  replaced by clean equivalents (the accessor conditional, the locomotor's own `Incoming(c.As_Cell())` for main's
  `Cell gate`, the member read for main's `ttype`), three more could simply go (`cell` at the tube, the Coord copy
  in the distance, either of them with `target`), but not all three together: the function is exact in a window of
  its named-local count (unused Cell locals: +0 to +3 exact, +4, +5 and +7 off, +6, +8, +9 exact; one fewer off).
  Ship's text has a `target` local where Drive's has TibSun's `maxspeed`, the same count. Two differences that
  always appear together under unrelated single removals (here a push scheduled across the Adjacent_Cell sum, and
  a 16-bit Cell sum at the tube) are count ties of this kind, not properties of the removed form.
- What still holds both While_Moving copies: `UnitClass * unit = (UnitClass *)LinkedTo` in the train block (the
  image keeps LinkedTo in a callee-saved register across the loop's calls, which a member re-read cannot give),
  `Map[Coord(coord)]` (a copy of the chosen coordinate is built for the lookup) and `Cell here` at the arrival test
  (the unit's cell is evaluated first and compared on the left; swapping the test's operands changes the
  evaluation order). No reference has this function matched (ra2-decomp omits it, mischa85's is unmatched), so the
  exact text stays under its guard as a held variation.
- Named-local ties, measured (Explosion_Damage 0x47E2C0, 12 lines from exact): the operand order of a 16-bit Cell sum
  and the order in which two expanded Length sites convert X, Y and Z follow the function's count of named locals.
  The probe that counts is an unused reference (`Coord const & p = coord;`) or an unused class local declared at the
  top: unused ints are dropped and count nothing, a Point2D counts two, header declarations before the function
  (1 to 65) move nothing, and a class local declared in mid-function is an inline site that costs budget instead.
  The sum is right at +1, +9 and +17 (period eight); the conversions have windows without a period (+3..+7 and
  +14..+24; +6, +7 and +17..+24), so the text is exact at +17, or at +6 with the sum written table first. Main's
  accepted body had the count from its coined Length helper (three named doubles at each of three sites). A probe
  result of this kind names a deficit of named locals, not a form: nothing lands from it.
- A constructor's argument scheduling can count the inline member-constructor sites before it. TechnoTypeClass's
  constructor 0x6D9B40 is 15 bytes off: the two pushes and the lea of Prerequisite's VectorClass<int> constructor
  sit one member store early among ten constant stores. Measured with a scratch wrapper class in the header
  (restored): any one scalar member before +0x544 given a class type with an inline one-argument constructor makes
  the row exact, the first member of the list as well as the one next to the vector; a member after that point
  moves other stores, and two or more wrapped members overshoot. An explicit default initializer (`Prerequisite()`,
  as the TibSun archive's constructor of the same signature has it), the order of the initializer list and an
  inline function inside an initializer do nothing. Main matched it by making GuardRange a coined `Leptons` class;
  every member type before Prerequisite equals both reference headers, so which member it is stays open. When a
  long constructor differs only in where a later call's arguments are scheduled, count member-constructor sites
  with arguments before spending time on the stores next to the call.
- Look for the author's idiom in the same unit before calling a local coined. The train block of While_Moving needs
  LinkedTo in a local across the loop's calls; main wrote `FootClass * train = LinkedTo`. The TibSun archive's and
  ra2-decomp's Stop_Moving of the same unit test a train as `if (LinkedTo->TClass->IsTrain) { UnitClass *unit =
  (UnitClass *)LinkedTo; if (!unit->IsFollowing) {`; the same three statements in While_Moving, with the loop's
  Take_Damage through `unit` and everything else as the archive's While_Moving has it, are exact in both copies.
  It is still not reference text at that place (the archive's While_Moving has the combined test), so it is recorded
  as a variation with its support, not landed.

## Empty constructors as inline sites, the reader templates under the cap, index signedness and frame maps (found in the rebuild (lane F3, high))

- Found in the rebuild (lane F3, high): an explicit empty inline constructor is an inline site of every expression
  that builds a temporary of the class (`ModemHost().Dialog()`), free to expand but counted in N for every nested
  site before it; a class with no user-declared constructor has no site there. Select_Serial_Dialog 0x5CDF00
  (2,580 B): the image expands TTimerClass's conversion at the first four waits of the inlined `Test_Null_Modem`
  and calls its out-of-line copy (0x5CFDB0) at the later ones; the draft called it at all of them, and 32
  `GetFocus();` pads changed nothing (the root sits on the 1000 floor, the nested share is what is left over the
  sites still to come). ra2-decomp's headers have no `ModemHost(void){}`, `ModemGuest(void){}` or
  `SerialEdit(void) {}` (the archive's and mischa85's do); without the three the nested share is large enough,
  the identical twin's text is exact and the unit is whole. When a nested site is refused under a floor budget,
  compare the constructors of every temporary built after it against the twin's headers before anything else.
- A function its identical twin defines first in the unit and that the tree's draft has at the end of the file
  with its helper declared `inline` just above is not the same translation: /Ob2 expands a later-defined static
  function at an earlier call site, so the twin's order (the dialog first, the `static` probe forward-declared and
  defined after Modem_Signoff, as the archive has it) costs nothing and keeps the file in address order.
- The reader templates and the two budget regimes. findmake.h's `!= 0` (the archive's and ra2-decomp's form) adds 2
  units to TGet_Class (64 against 62, il_lab in rules) and to each list reader. RulesClass::General 0x647F40 is not
  on its root budget but on the 35000 running-total cap: its last TypeList<int> temporary is destroyed fully
  expanded, and every `GetFocus();` pad past eight (4 units each) makes it call one level more (VectorClass<int>::
  Clear, then ~VectorClass, ~DynamicVectorClass, ~TypeList, 36 units a level). A pad raises S and so the running
  total: under the cap more root text means less expansion at the last sites, the reverse of the budget regime, and
  a charged probe at the top spends from the total too, so only removing text measures the other direction (one
  Get_Int statement fewer restores the image's list with `!= 0`). With `!= 0` General is 32 to 35 units over,
  Combat_Damage (budget regime, window -40 to +16 units without it) 16 to 32 short and Audio_Visual_Rules 9 to 15
  pads short; in TGet_TypeList alone it leaves General and Combat_Damage exact. Nothing landed: no reference has
  text for the three roots that pays for it.
- Reading the cap regime: pads that take expansions away in clean steps, each step one level of the same destructor
  chain, are the cap; a sawtooth or a gain is the budget.
- The signedness of VectorClass<T>::operator[]'s index is a global property of a function's code, not of the indexed
  sites. Dropship_Screen 0x4A6B90 (10,797 B) and WDT_Write_Map_Ini 0x72A880 (1,652 B) are exact but for bindings
  when the operator indexes unsigned (`unsigned` or `unsigned long` parameter, or `Vector[(unsigned)index]` in an
  int-parameter body; `long` changes nothing): five operand-order sites in the first (two `[index*4 + Vector]`
  loads, a reload register, an `add` for a `lea`, `cameo_top + (col + 2*row)`), one lea of the expanded Resize copy
  loop in the second, which no index operator touches. Red Alert 1's VECTOR.H declares `unsigned index` (and
  unsigned sizes); the archive, ra2-decomp, mischa85 and Renegade declare int. Over all 272 includers the unsigned
  parameter loses 24 exact rows in ten units (eleven of them inline-budget flips, a conversion per site) and gains
  these two; the body cast loses twelve in the same units. So the header stays int, and what the two functions
  have instead is open: not converted arguments as such (a scratch `U(unsigned)` accessor at all 63 expansions of
  Dropship_Screen gives a third state, at one to sixteen sites nothing), not dead reference locals (0 to 40), dead
  inline calls or declaration counts.
- A block-local loop index is a frame symbol of its own. Dropship_Screen walked the cross dissolves with the
  function's `i` (the archive's text); ra2-decomp's twin declares `int dissolve_index = 0;` in the block, and with
  it every stack slot of the 1.7 KB frame is the image's (222 differing lines to 34). When a large frame is a
  permutation of the image's and one slot short or long, look for a loop the twin walks with its own index before
  reordering declarations.
- Mapping a frame without a simulator. When the masked instruction sequences are equal (esp offsets replaced by a
  token before diffing), compile the unit with `/FAs /Fa<path>` through rebuild.compile_unit: the listing names every
  frame symbol with its offset and prints each reference as `sym$[esp+N]`, so N minus frame minus saved registers
  is the push depth of that instruction, and the image's slot of the same symbol is its raw offset on the aligned
  line minus that depth. ScoreClass::Presentation 0x663FE0 (7,782 B; equal but for one operand order and a frame of
  0x69C against 0x6A0): the image has two 8-byte Point2D slots where ours has one and five 4-byte slots where ours
  has six; `index` shares with efic01shape and `total` with logo01shape in the image, the other way round in ours,
  and `drawer` sits alone in the top scalar slot. The twin's text gives 0x6A8 for YR under its own headers and
  0x69C under ours, so the missing symbol is in a header inline, not in the function's text.
- Found in the rebuild (lane F3, high): for a near-matched twin, take the twin's whole function and map its names by
  rule before touching the tree's draft. BuildingClass::Do_MISSION_REPAIR 0x447260 (4,503 B) had been edited by
  hand toward the twin and sat 4,259 bytes off (a frame of 0x48 for 0x28 from two unscoped CLSID locals, `Anims[]`
  tests for the inline `Anim_Active`, a flag where the twin's loop uses `continue`); the twin's text with eight
  rule-based renames compiled first time and was one byte off, a call of the const `Radio_Link` (through the
  twin's `Contact_With_Whom()`) where the image calls the non-const one: the residue names the one RA2 difference.
  saveload's Save_Game and nulldlg's Select_Serial_Dialog fell the same way.
- A result held in one function-level local is root text. Put_All 0x6558B0: `res = Save_Vector(stream, X); if
  (FAILED(res))` (ra2-decomp's twin) against `if (FAILED(Save_Vector(stream, X)))` (the archive) is the same code
  and about four units more per statement, three more expanded list saves over 55 statements; the twin's
  Save_Vector body (locals first, early returns, `if (FAILED(result = ...)) return(result);`) is smaller than the
  archive's nested form by two more. The last list save needs eight pads of root, which seven or eight further
  `res` statements give: a count, so the exact text is held as a variation. A larger YR root (three more saves)
  is why the twin's own text has the room there: budget forms do not transfer between the two games' roots.
- The linkage of a small member is read from the whole image, not from one unit: count the direct calls of its
  out-of-line copy in every row. AbstractClass::Is_Techno has one copy (0x6F8A70, in uicmnds) and exactly one call
  in the executable, so it is the class's inline member (as ra2-decomp's abstract.h has it) that one root refused;
  the tree had it out of line with unit-local stand-ins elsewhere. Inline, CellClass::Goodie_Check 0x476CC0
  (6,672 B) has the image's call list at once (the five expansions also move N for Adjacent_Cell and two
  TPoint3D constructors). The body must be the tree's (`bool flag = AbstractFlags & 1; return(flag);`): the twin's
  `unsigned char flag ... return(flag != 0)` is six bytes off in the out-of-line copy. The cost of the correct
  linkage is that the copy has no emitter until its one caller (uicmnds 0x6F6D00) is exact.
- An inline body in a header moves the count that the count-sensitive rows sit on, by its shape and not by its
  presence. With Is_Techno defined in the class as `if (this == NULL) return(false); ...; return(...)` (two
  returns, with or without the `flag` local) queue's Print_CRCs 0x62A360 (4 bytes) and mapgen's Create_Urban_Area
  flip across 220 includers and nothing else does; as the single expression `return(this != NULL &&
  (AbstractFlags & 1) != 0);` neither flips, but Goodie_Check's five expansions are then not the image's. The
  two-return shape is the evidenced one, so the flips are count flips by evidenced content (the review's rule),
  not something to steer with the body.
- A masked diff that shows only a table offset is hiding a jump. Labels print as `L`, so a conditional jump to a
  different target is invisible until its encoding changes length: Goodie_Check was four bytes short with every
  line equal, the switch tables four bytes early. Decode both byte streams and compare instruction sizes: the first
  difference was a near `je` to the end of the switch where ours had a short one over the next statement (the
  reveal crate plays its sound inside the player test in RA2).

## Uncalled function-pointer helpers are inline sites; a constant test expands through them (found in the rebuild (lane F4, high))

- Found in the rebuild (lane F4, high): a unit's out-of-line helper that takes a function pointer and that the image
  neither calls nor takes the address of is used only through its expansions. uicmnds has four of them in a row
  (For_Each_Techno 0x6F6B90, For_Each_Techno_If 0x6F6BC0, All_Technos_Pass 0x6F6C10, Any_Techno_Passes 0x6F6C50): a
  scan of every `E8`/`E9` rel32 and every imm32 of .text finds no reference to any of them (the link kept
  unreferenced code). Every "count; for; element; test; act" loop of the unit is then a candidate site of one of
  them, and writing the loop open-coded gives the same instructions with a different inline budget.
- VC6 expands a call through a function pointer when the pointer is a constant at the site: after the helper is
  expanded with `(TechnoTest)Is_Unselected_Combatant` as its argument the inner `test(techno, argument)` is itself an
  inline site (il_lab in uicmnds: Is_Owned_Active, 44 units, expands inside Collect_Technos when its address is
  written at the call). Through a local (`TechnoTest test = (TechnoTest)Is_Owned_Active; Collect_Technos(test, 0)`)
  it is not a site: the call stays, and constant propagation later makes it direct (`call 0x6F6FE0`). So one function
  can hold both pictures: a direct call of a test whose pointer went through a local, and a loop with a test's body
  and no call, where the function was named at the site.
- The signature is in the budget, not in the loop. Select_All_Combatants 0x6F6D00 (725 B) was 98 bytes off at one
  site with both loops open-coded: the image expands Get_Selection_Scope_Text (116 units) and then calls
  Show_Player_Message (84 units) out of line, ours expanded both. The loops written as the unit's own helpers
  (`Any_Techno_Passes(list, (TechnoTest)Is_Unselected_Combatant, 0)` and `For_Each_Techno_If(list,
  (TechnoTest)Is_Selectable_Combatant, Select_Techno, 0, 0)`) charge the helpers and their tests and leave less than
  84 at the last site: exact, with the same loop instructions. Either helper alone does not do it (the final loop
  alone: 613 bytes off; the test loop alone: the same 98). Sizes read with il_lab in uicmnds: Show_Player_Message 84,
  Get_Selection_Scope_Text 116, Collect_Technos 128, Collect_Visible_Technos 148, DynamicVectorClass's (unsigned,
  T const *) constructor 80, AbstractClass::Is_Techno with its statement body 48, a ra2-decomp-style
  Has_Unselected_Combatants 112.
- The Yuri's Revenge twin shows the other side of it: there the final loop calls a real function of the helper's
  pointer shape directly (0x7325C0, `int __fastcall (TechnoClass *, int unused)`; ra2-decomp wrote the loop out and
  named the function Is_Selectable_Combatant). That is the same source with the test refused (YR's test is larger
  by CanBeSelectedNow), left as a direct call by constant propagation and so emitted. A twin's "real function with an
  unused parameter called from a hand-written loop" points at a pointer-taking helper in our unit.
- Such a test or action has no copy in the image when every site expands it: it is declared `inline` (the rebuild
  ruling "a function our object emits that the image lacks takes the linkage that does not emit it"); VC6 emits no
  body for an inline function whose address was only ever an argument that the expansion consumed.

## Image order tells in-class virtuals from out-of-line ones; fitting a budget from sizes (found in the rebuild (lane F5, high))

- A unit's select-any functions (virtuals defined in the class, `??_G`) lie after its ordinary functions in the
  image, in object order, although the object holds them right after the first constructor. So the tail of a
  unit's range reads off which virtuals the header defines: overtype, smudtype, airctype and terrtype end with
  Fetch_RTTI, Fetch_Object_Size, Fetch_Heap_ID, `??_G` (all three in the class, declaration order), while unittype
  ends with Find_Or_Make, Fetch_Object_Size 0x70B5D0, Fetch_RTTI 0x70B5E0, Fetch_Heap_ID 0x70B5F0, `??_G`. That
  order allows two forms only: all three out of line in that order (the TibSun archive's unittype.cpp ends with
  exactly these definitions) or Fetch_Object_Size out of line and the other two in the class (ra2-decomp). One of
  the two in the class alone (Fetch_RTTI) would put it after Fetch_Heap_ID. A virtual has no direct call, so
  nothing else in the image separates the two forms; an inventory difference of this kind moves no parked row.
- Defining two declared virtuals of a class in the class can flip a row that no unrelated probe moves: with
  UnitTypeClass::Fetch_RTTI and Fetch_Heap_ID both in the class, UnitClass::Draw_It 0x700E70 is 387 bytes off
  (either one alone: exact), while on the unchanged header 0..16 plain declarations and up to six unrelated
  in-class virtual bodies, inline functions or inline members leave it exact. Such a row does not meet the
  count-sensitive rule; it is the row that refuses the header form (it also refused lane F4's inline Is_Techno).
- Fitting a budget instead of searching forms: read the sizes of every callee of the row with il_lab (rocket:
  Pitch_To_Target 126, TPoint3D operator- 72, the 3-argument constructor 48 decided with half the rest, Length
  64, ObjectClass::Distance 46), write each disputed nest's states as intervals of the budget it receives (the
  cruise test: 182 and more expands constructor and Length, 166..181 calls Length, 134..165 calls the constructor
  instead; the dive's Pitch_To_Target: 168 and more expands the constructor), then place three probes: K empty
  inline sites before the last statement, one charged spend at the top, one charged spend just before the later
  nest. Their flip points give the remaining budget and the site count of each nest, and so what the original
  must differ by: here "about 170..213 units less before the cruise test, or one more site after the dive and
  1..47 units less". The non-monotone K response (K=1 fixes one nest, K=2 fixes the other and breaks the first)
  is the signature of two nests wanting different divisors: it rules out trailing sites alone.
- Pass-through named locals are budget: each costs 6 units of the root's size and so 12 of its budget once the
  root is past 500. In RocketLocomotionClass::Process three of them (`int distance`, `float rate`, the tail's
  `Coord coord`) are byte-neutral, and only without them does one more trailing site give the exact function.
  Remove byte-neutral aliases before measuring a budget.
- A coined wrapper that takes the object and calls Center_Coord() inside may be a real member: the cruise test's
  `Distance_To(LinkedTo, dest)` is ObjectClass::Distance(Coord const &) (TibSun's object.h), byte for byte. Each
  such temporary lies in an inlined body in the original: written at the site, the same call costs 8 bytes of
  frame per temporary (the slots are no longer shared).
- A probe helper that replaces statements also shrinks the root: an inline absolute value of the dive's pitch
  difference (one site in the right place) removes three statements from Process and overshoots to the K=2 state.
  Judge a candidate site by the exact function, not by the site count it adds.
- The same trailing-site reading holds in a second unit: BuildingClass::Captured 0x444660 (3,359 B) is the
  original's instruction for instruction with two or three empty inline sites before its last return (nine bytes
  left: three unbound literals), and one is not enough. Two shared-header explanations were tested and fail on
  building's own exact rows: a larger Length (through a named double result) and three other bodies for
  ObjectClass::Distance(Coord const &) each flip exact rows there and do not give Captured's calls. The missing
  sites are in each function's own text.
- A lead, not a finding: the trailing-site count equals the `new` plus `delete` expressions after the nest in
  rocket Process (1) and Captured (2), and those of the whole function in mapgen Generate_Rural_Roads (2; their
  place against its nest not checked); it fails in infantry Assign_Destination (0 against 3). Routing `new` through an inline pass-through operator new (scratch only) makes
  rocket Process exact; nothing shows what a `delete` would carry. Test it on a row with several of each before
  believing it.

## A missing trailing inline site can be a real accessor of the reference headers (found in the rebuild (lane F6, high))

- BuildingClass::Captured 0x444660 (3,359 B) lacked two inline sites before its last return (lane F5's probe).
  They are `oldowner->Production_Status_Changed(); newowner->Production_Status_Changed();`:
  `HouseClass::Production_Status_Changed(void) {IsRecalcNeeded = true;}` is a member of the TibSun archive's
  house.h (after Update_Production_Mode) and of ra2-decomp's house.h, which the rebuild's header did not carry.
  The archive's own Captured stores the flag directly at that place, and ra2-decomp calls the member once
  (temporal.cpp) beside three direct stores, so the member's use is read off the caller's budget, not off a
  reference text: a free (40 units or less) accessor expands to the very store, the standalone bytes are the
  same either way, and only the count of sites after the disputed nest differs.
- Recipe once a trailing-site probe gives K: list the statements after the nest that write or read one member
  through a pointer, and search the reference headers for an inline member whose whole body is that statement
  (`grep -n '{.*IsRecalcNeeded = true' include/*.h`). K real accessors used K times is the candidate; judge it
  by the exact function.
- Sites before the nest do not count: two or four empty inline sites at the top of Captured change nothing, two
  before the last return give the exact function. One charged spend at the top flips the same nest between 252
  and 312 units, so "two trailing sites" and "about 250..310 units spent earlier" are the same reading here.
- The natural spellings are byte-neutral in Captured: the greet loop through `reestablish[i]->` three times,
  `reestablish.Add(new Reestablish(...))`, the archive's `::Distance(contact->Center_Coord(), ...)`.
  `!contact->Is_Foot()` in place of the flag test is 16 bytes longer (the null test stays).
- One inline member added to a widely included class moves the declaration count like about two plain
  declarations: with Production_Status_Changed in house.h, OwnerDraw::Trackbar_Proc 0x5FB270's exact windows
  move from +0 +5 +6 +16 to +3 +4, wonline Draw_Player_List 0x73FEE0's from +0 +1 +3 +16 to +1 +16, and queue
  Print_CRCs 0x62A360 (parked count-sensitive by the inline Is_Techno) comes back exact. A function parked
  under its guard also leaves the count: wonline Pick_Lobby 0x744090 flips with the member in and is exact again
  once Draw_Player_List, earlier in the unit, is guarded. Run countsens.py after the guards are in, not before.
- A cast that names the member's own type is no code: ra2-decomp's `((unsigned char)AbstractFlags >> 2) & 1` in
  ObjectClass::Is_Foot leaves all 174 units that include object.h unchanged (AbstractFlags is an unsigned char).
- A draft that is "one site off" may rest on coined helpers: TechnoClass::Draw_Post_Render 0x6C2C40 is 16
  instructions off (the talk bubble timer's Value expanded, the original calls it) only with the unit-local
  Mouse_Hover_Flag / Techno_Is_Selected readers of main's text; with ra2-decomp's plain
  `IsMouseHovering && !IsSelected` the register allocation differs through the whole function (ebp for `this`).
  Check the helpers a draft uses before reading its bucket as an inline-budget question.
## A dispatcher whose budget runs out, handler sizes at the free limit, and budget windows read with pads (found in the rebuild (lane F7, high))

- TActionClass::operator() 0x6ADAE0 (7,752 B) is not a 35000-cap cut-over (lane R42's reading above). After
  TAction_STOP_AI_TRIGGERS the image still expands PLAY_INGAME_MOVIE, ACTIVATE_FIRESTORM, DEACTIVATE_FIRESTORM,
  PAUSE_SCENARIO and PLAY_INGAME_MOVIE_PAUSE and calls every other handler: the free handlers (40 units or less)
  go on expanding and the charged ones are refused, which is the root's budget running out. The whole instruction
  diff of the rebuild's text is the four handlers it expands and the image calls (STOP_AI_TRIGGERS 58,
  SET_AI_TRIGGER_TEAM_RATIO 50, SET_TEAM_AIRCRAFT_RATIO 50, SET_TEAM_INFANTRY_RATIO 50 units); nothing else differs.
- Handler sizes in the unit (il_lab.py, `lab_a->TAction_X(lab_h, lab_o, lab_t, *lab_c);` with
  `#define private public`, step 2; 85 handlers in one five-second run). Free: TOGGLE_TRAIN_CARGO, VEIN/TIB/ICE_GROWTH,
  ANNOUNCE_WIN/LOSE, FORCE_END, CREEP_SHADOW, PLAY_SPEECH, CHANGE_ZOOM, LOCK_INPUT, UNLOCK_INPUT, RESHROUD,
  SET_AMBIENT_STEP/RATE, PLAY_INGAME_MOVIE, ACTIVATE_FIRESTORM, PAUSE_SCENARIO. A handler of one member call with two
  arguments and `return(true)` is 42, just over the limit (SET_GLOBAL, CLEAR_GLOBAL, SET_LOCAL, CLEAR_LOCAL,
  PLAY_SOUND, PLAY_MUSIC, ION_STORM_STOP; PLAY_MOVIE and ALL_HUNT 44, ION_LIGHTNING_STRIKE 46, PREFERRED_TARGET 48).
  Others: DESTROY_TEAM 50, REINFORCEMENTS 52, RADAR_EVENT 54, BEGIN_PRODUCTION/FIRE_SALE/AUTOCREATE/
  BEGIN_AI_TRIGGERS 58, CREATE_TEAM/SET_AMBIENT_LIGHT 60, REDUCE_TIBERIUM/START_TIMER/STOP_TIMER/ION_STORM_START 62,
  REINFORCEMENTS_SPECIAL 64, LIGHT_SMALL/MEDIUM/LARGE 66, ZOOM_OUT 74, MAKE_ALLY/MAKE_ENEMY 82, ADD_TIMER 86,
  ZOOM_IN 92, ION_CANNON 104, PLAY_SOUND_AT 106, 1_SPECIAL/DISABLE_TRIGGER 120, REVEAL_ALL 122, FORCE_TRIGGER 124,
  TEXT_TRIGGER/SET_TIMER 126, ALL_CHANGE_HOUSE 130, GO_BERZERK 140, SELL/TURN_OFF/TURN_ON_ATTACHED 142,
  WAKEUP_ALL_SLEEP/HARMLESS 144, FULL_SPECIAL 146, CENTER_VIEWPOINT/DESTROY_TRIGGER/DESTROY_TAG 148,
  CHANGE_HOUSE/SUB_TIMER 152, PLAY_SOUND_RANDOM 158, SET_TIMER_TEXT 160, WAKEUP_GROUP 164, LIGHTNING_STORM 166,
  BASE_BUILDING and CHANGE_SPOTLIGHT_BEHAVIOR 172. With so many bodies within a few units of 40, one extra node in
  a free handler charges its whole size.
- The dispatcher's deficit, read with pads. `GetFocus();` statements (4 units each) spread over six small handlers
  after BASE_BUILDING (SET_GLOBAL, CLEAR_GLOBAL, SET_LOCAL, CLEAR_LOCAL, WIN, LOSE): 44 to 52 of them (176 to 208
  units) give the image's call list with no other site moved; 40 leave SET_AI_TRIGGER_TEAM_RATIO expanded and 56
  refuse BEGIN_AI_TRIGGERS. So the budget left at the cut is 208 to 221 units here and under 46 in the image
  (ION_LIGHTNING_STRIKE, 46, is refused there too). The same pads in the first handler are not equivalent: 40 units
  are tolerated, 80 refuse the nested Coord::As_Cell in BASE_BUILDING (the image expands it and calls
  Cell(int, int) 0x42AD30), so at most about 40 to 79 of the missing units lie before BASE_BUILDING. Put pads where
  the hypothesis puts the wordiness; a pad host must stay under the size cap (a padded SUB_TIMER goes out of line).
- BASE_BUILDING with the archive's and ra2-decomp's `BuildingClass *building = house->ConYards[0];` local is called
  out of line even with 60 extra call statements in the root (480 units of budget): the non-inline size cap (about
  175), not the budget. The tree's one-statement form (172 units) stands.
- A real member spelled out by hand is not always the answer. LIGHT_SMALL/MEDIUM/LARGE call
  `Waypoint_As_Coord()` in the archive and in ra2-decomp's twins (their YR dispatcher 0x6DD8B0 is matched); the tree
  writes `Scen->Get_Waypoint_Coord(Data.Value)`. Both are exact standalone. Waypoint_As_Coord is 48 units and the
  handler through it 56 (66 by hand), so each expansion charges 104 against 66: three of them move the cut two
  handlers toward the image's but refuse BASE_BUILDING's As_Cell. Sixteen units more in the root (four call
  statements) bring As_Cell back with the cut still two handlers late. Read together: if the original has the
  member there, its root is some 16 units larger and its handlers after BASE_BUILDING 62 to 158 units wordier
  still. No reference text supplies either; TActionClass::Get_Text (0x6B2F20, free) in SET_TIMER_TEXT in place of
  ra2-decomp's `Text[0] ? Text : NULL` loses the handler's own row (127 bytes) and changes nothing in the
  dispatcher; the root without the archive's unused `Cell waypoint; Coord coord;` (ra2-decomp's matched root has
  neither) moves the cut one handler.
- Init_Game 0x5116A0 (4,420 B): the budget window at the SOUND.INI load-failure return. `GetFocus();` at the top of
  the root (8 budget units each): 0 to 3 nothing; 4 expands eva_ini's CCINIClass constructor instead (the
  constructor is smaller than ~CCFileClass); 5 to 11 the image's call list; 12 the constructor again; 13 and more
  expand the EVA.INI failure path's destructors too. With four pads, removing one `(void *)` cast of Bootstrap's
  palette loads is enough: the image has 33 or 34 to about 95 budget units more than the rebuild at that site. All
  sixteen memmove casts of the archive's text weigh three pads (24 units): an explicit pointer cast in an expanded
  callee is about 1.5 units.
- What does not supply them: the archive's own calls that the draft spells out or drops (Init_Heaps(),
  Init_Threads() as empty statics, Anim_Init() for its two statements, Init_Color_Remaps() for the colour scheme
  store) are byte-neutral and two or three units worse (with four pads three casts must go, not one); main's
  hand-written `CD().Force_Available(RequiredCD)` for the archive's inline CD::Force_Available changes nothing
  measurable (one pad is the resolution). main's exact text reaches the window by hand-spelling (no casts, fields
  for the RGB accessors, no CD wrappers).
- The nearest evidenced form: ra2-decomp's twin (their YR Init_Game 0x52BA60 is in their manifest of matched
  functions) writes Bootstrap's palette loads without the archive's casts, `memmove(&pal[0], <load>, sizeof(pal))`,
  and stores `VoxelDrawSystem::EnableLighting`/`EnableZBuffer` directly. In the RA2 draft the cast-free loads are
  those 24 units (the call list then needs two pads instead of five) and the direct stores add nothing; 8 to 10
  budget units are still missing after them, and no reference text supplies those. Not landed: the row stays
  parked, the archive's casts stay in the draft.
- A reference header form can be refuted by exact rows. ra2-decomp's `WOLOptionsClass(void) : Options(0),
  IsValid(false) { Load(); }` (all sixteen users here construct and then call Load) loses wonline Login_Wonline
  0x742FD0 (1,782 bytes differ) and Host_Game 0x7459A0 (947), and gains nothing in init, startup, wolstart or
  wolpersonainformation. The explicit `options.Load();` after an empty-bodied constructor is RA2's form as far as
  those two rows show.
- A row "exact with every guard open" may need one body before it, any body. SidebarClass::Reposition_Sidebar
  0x6819A0 (1,314 B): 2 bytes off with its own guard open; exact with its guard and Activate's (0x67E210) or its
  guard and the unplaced TibSun Abandon_Production draft; 4 bytes with SidebarClass::AI's guard, 6 with all but
  that one. It is a declaration-count row that returns when Activate lands, and Activate has no bound on main.

## Count-sensitive rows flip one change at a time and return under sets of changes (found in the rebuild (lane F8, high))
Found in the rebuild (lane F8, high): queue Print_CRCs 0x62A360 (11,223 B) and wonline Encode_Game_Options 0x73CCB0
(797 B) lose 4 to 12 and 4 to 6 bytes with almost any single evidenced header change and are exact again under the
right set of changes. Windows are read with `struct P;` lines put on one existing line (no line moves), at two
places: the first line of the unit (before every header) and the function's own line (after every header).
- Encode_Game_Options: the only difference at every count is the frame order of three equal-weight locals
  (`int address = 0; int port = 0; int ping = 0;`, zeroed before the slot loop, reloaded after it). The image has
  address at [esp+2Ch], port at +28h, ping at +24h; the off form rotates them (address +24h, port +2Ch, ping +28h;
  a 4-byte form at window edges) and the three reloads after the loop follow the slots. First line of the unit:
  exact at +0, +22..+38, +41..+62 (40 of 64; period 64 confirmed at +64..+66). Own line: exact only at -1, +0,
  +38, +40 (4 of 64). Declarations between the headers and the function move it far more than declarations before
  both (Scout1114's two edges); a late declaration of weight 1 always flips it.
- Print_CRCs: three independent sites, each the order of two spill reloads after the long fprintf at the foot of a
  per-house object loop (`mov edi,[esp+74h]` / `mov eax,[esp+44h]` swapped, 4 bytes a site). First line of the
  unit: exact at +0 +3 +4 +7 +8 +9 +16 +42 +56 +57 +60 +63 (12 of 64). Own line: exact at +0 +3 +4 +5 +7 +8 +9
  +16..+21 +23 +56 +57 +60 +63 (18 of 64).
- Probe weights on these rows: `struct P;` 1; a plain prototype `void f(void);` 2 a line (Print_CRCs on its own
  line: structs +1 4 B, +2 8 B, +3 exact, +4 exact; prototypes +1 8 B, +2 exact, +3 8 B); a new member declaration
  2; an in-class virtual body turned into a declaration moves Encode_Game_Options' own-line window by 4 the other
  way (ObjectClass::Docking_Coord: exact at +3 +4 afterwards) and leaves Print_CRCs exact.
- A prototype left above a definition bears count. `void Encode_Game_Options(char * out);` stood directly above
  the definition in wonline.cpp since the row's guard came off (wonline.h already declares the function; its
  comment said the definition was not exact). It weighs 2, not the 0 Scout1114 gives a redeclaration: with it the
  row is exact at -1/+0 on its own line, without it at +1/+2. Remove such a line in the landing that measures the
  row, never by itself.
- Single changes flip, sets restore. Six held changes, each evidenced, each costing at least one of the two rows
  alone: D ObjectClass::Docking_Coord out of line; S the SelectClass member declaration after Set_Owner (ra2-decomp's
  place); H ScoutStruct's copy constructor (ra2-decomp's _house.h); C OwnerDraw's ColumnData copy constructor
  declared in the class; P the five never-defined CCINIClass Put_ declarations removed; R the stale prototype
  removed. Of the 63 non-empty subsets both rows are exact under exactly seven: S+C, H+C, D+S+H, C+P+R, D+S+P+R,
  D+H+P+R and all six; no subset of five. On the full set the windows are again narrow (own line:
  Encode_Game_Options exact at +0 only of +0..+6, Print_CRCs at +0 +5 +6).
- A set that suits two rows can cost a third: check every count-sensitive row of the tree on each candidate set.
  sidebar SelectClass::Action 0x6809F0 (3,083 B, the first DoType row) loses 4 bytes with P alone and under every
  set that holds P (C+P+R, D+S+P+R, D+H+P+R, all six), and stays exact under S+C, H+C and D+S+H. The sets that
  keep all three rows are therefore S+C, H+C and D+S+H, and they exclude one another (D+S+H+C costs both rows of
  the pair): C and D meet only with P and R, and P costs Action.
- So held header changes are measured as a set and landed as a set: apply each subset of the delivered texts to
  the headers, check the fragile rows, land the largest subset that keeps them (Scout1114 r1's rule for held
  header edits, applied to evidenced content only; nothing is added, removed or reordered for the count, and a
  set that cannot be found parks the rows under the DoType precedent). The weights depend on the delivered text
  and its place: two new free-function prototypes appended to txtlabel2.h and ownrdraw.h moved neither row here,
  while the worker's placement of the same two flipped both.
- Reference forms do not harden Encode_Game_Options. ra2-decomp's matched YR twin (0x77E430) has the same named
  local for the maximum players (`int value = Session.ScenarioMaxPlayers;`), evidence for the tree's flagged local
  (505 bytes off without it). Its `description` local leaves the same 6 bytes at +0..+5; its
  `memcpy(&address, node, sizeof(address))` compiles to the tree's bytes with the same window (-1, +0); its loop
  text (slot_name, player_name, stricmp written out) is 143 bytes off at every count.
- Landed as a set (lane O10, owner ruling): with the workers' delivered texts the set's fragile rows changed again. All six with r2459's Blend_Rect line after Resize_Dialog_To_Screen cost Encode_Game_Options; the six alone cost SelectClass::Action and loaddlg LoadOptionsClass::Dialog 0x53B770 (9 B, off only when D, H, C and P are all in); the six with codex1 r2486's form (Inflate_Rect in rect.h, Blend_Rect in ownrdraw.h, four unit-local copies removed) keep the pair's Encode_Game_Options, Action and Dialog and cost Print_CRCs and Pick_Lobby 0x744090, both with DoType windows on both header states (probes at the end of rect.h), so those two park. A fourth row's measurement on old texts says little about the final set: measure the final texts together.

## A name local in place of an accessor removes the pending sites that keep a nested template a call (found in the rebuild (lane F9, high))
Found in the rebuild (lane F9, high): AnimTypeClass::Read_INI 0x425690 and the out-of-line TFind_Or_Make<AnimTypeClass>
0x426890 (128 B), and what holds the 92 rows that are exact only with their guards open.
- The image's Read_INI expands TGet_Class and AnimTypeClass::Find_Or_Make at "Next" and "Spawns" and calls
  TFind_Or_Make<AnimTypeClass> out of line at both. The tree read the section name once
  (`char const * section = Name();`) and passed the local to its 63 INI calls; with that text both TGet_Class and a
  direct TFind_Or_Make expand the template at both sites (2,060 bytes off), which is why the unit carried a coined
  static inline lookup and an external stand-in for the instance. With the archive's and ra2-decomp's text,
  `Name()` at every call, the 63 pending accessor sites keep the depth-3 TFind_Or_Make a call, the instance is
  emitted and both rows are exact from findmake.h (the UICmnds206 rule: the sites still pending later in the caller
  decide a nested expansion, not definition order; Find_Or_Make itself is defined after Read_INI and still
  expands there).
- Recipe: when a root expands a helper the image calls only through a coined stand-in, list the inline accessors
  the reference text calls per statement that the draft has folded into one local (`Name()`, `Count()`,
  `Length()`); restore them before trying budget pads. A free accessor emits the same bytes as the local (the
  compiler keeps `this + 0x24` in a register either way) and only its pending sites differ.
- A guard labelled "no independent bound yet" can hide an exact function. Main records its never-matched functions
  with their extent in manifests/original_target/non_exact.json and no catalog row; of the 67 such guards (31 units)
  opened alone and compared with the image over that extent, one was exact as it stood: MapGeneratorClass's
  constructor 0x577010 (404 B, main's best 86.79). Its bound is the row every frozen pass holds plus the 12-byte
  NOP gap row of seeded-pass5-aligned, between two exact rows of the unit (`frozen_bound` in units.json, the
  session 0x673090 precedent). Re-run the comparison after header landings; the nearest now are
  MapClass::Damage_Low_Bridge_EW/_NS (5 bytes each of 1,302) and radar Update_Diplomacy_Row 0x634670 (6 bytes).
- What holds an "exact with the guards open" row is almost never the row. Of 92 rows in 20 units, 2 are variation
  candidates whose guard could come off as it stands (drive While_Moving, saveload Put_All), 1 is a
  declaration-count row (sidebar Reposition_Sidebar), and 89 are template or inline copies that only a parent
  which is not exact emits; no unit showed a COMDAT-order or instance-move cause. The bytes at stake are the
  parent's: read the bucket by parent (`rebuild/tools/guardprobe.py UNIT`), not by row.
- One Union site, three functions. The whole difference of builtype Get_Draw_Rect 0x45E290 and of
  MapClass::Damage_Low_Bridge_EW 0x55DEF0 and _NS 0x55E410 is the same five bytes: which right edge of the
  expanded Union's `result.X+result.Width < rect2.X+rect2.Width` is loaded first (rect2's in the image).
  Union's text is the archive's and ra2-decomp's and its out-of-line copy 0x45EFE0 is exact; a header form that
  turned the compare (lane R52) was worse.
- Dropship_Screen 0x4A6B90's five operand-order sites do not move with file-scope declarations: 0 to 66 probe
  structs on the function's own line or on the first line of the unit leave all 34 differing lines as they are.
  A row with operand-order sites is not thereby a declaration-count row; sweep one full period before parking it
  as one.
- WDT_Write_Map_Ini 0x72A880 sits on an inline-budget edge: two dead locals at its top, or the uncalled
  Territory_Of_Color 0x72A870 used for its two colour comparisons, expand the VectorCursor constructor that the
  image calls. A dead-local survey of its one lea tie reads the budget, not the tie.

## The global tie counts signedness conversions, not index operators (found in the rebuild (lane F10, high))
Found in the rebuild (lane F10, high): Dropship_Screen 0x4A6B90 (10,797 B) and WDT_Write_Map_Ini 0x72A880 (1,652 B),
the two rows that are exact but for bindings when VectorClass<T>::operator[] indexes unsigned (lane F3; codex1
r2491 to r2495). Nothing landed: the form is a perturbation, not the text.
- What the unsigned index does is add one same-size signed/unsigned conversion to the function's IL per expansion,
  and the five sites answer to how many such conversions the whole function holds, wherever they are. Measured on
  Dropship_Screen with a scratch accessor `UX(int index) {return(Vector[(unsigned)index]);}` (never landed) put at
  chosen sites: no single site matters (each of the 33 direct sites can be left out of the full conversion with no
  change; converting only the two scroll-loop `candidates[]` sites and the hover site, the sites that differ,
  changes nothing). The states come in a fixed order as conversions are added: the Get_Data `add` for `lea` first
  (14 direct sites, or the nested ones in Add/Delete_Index/ID and Get_Allowable_Index), then
  `cameo_top + (col + 2*row)` (nested plus 14 direct), then the two `[index*4 + Vector]` loads and the reload
  register together (nested plus 25 direct), and past that window the function leaves again (all 63 expansions plus
  21 raw sites: 64 bytes off; 33 direct plus 18 raw: frame change).
- The unit is not the operator. `buttons[(unsigned)(i)]` on the raw pointer arrays moves the same counter (12 raw
  sites give the first state, all 33 the second, 33 direct plus 12 raw the exact one), and so does one cast on a
  constant in ordinary arithmetic (`(unsigned)_cameo_count + 2 + ...` or `(unsigned long)`, one step short of the
  window, completes it). What does not count: `(long)`, an enum cast (the archive's `KeyNumType input`), pointer
  casts, a comma expression, a dead local, ten dead locals, `(int)(unsigned)index` (folded), an unsigned parameter
  with `Vector[(int)index]`, `*(Vector + index)`, `((void)0);` or Renegade's compiled-out assert before the return.
  `(__int64)index` reaches the second state only. Return types count too: `unsigned` on ShapeSet::Get_Width and
  Get_Height (scratch; 46 uses in the function, no other byte moves) gives the first state. Weights are not uniform
  across sites (raw sites move it further than operator sites, return conversions less), so read thresholds on one
  kind of site at a time.
- WDT_Write_Map_Ini is the same counter at small scale: its one lea (the expanded Resize copy loop) turns when the
  VectorCursor dereference and the two `[index]` sites whose index is already an `unsigned` variable index
  unsigned together (four expansions; the dereference alone, the three direct sites alone, or the dereference
  with `centroids[i]` do nothing).
- Evidence against the header form. Yuri's Revenge 0x4B6C30 (ra2-decomp: exact with `operator[](int)`) has the same
  three statements in the order the int header gives (`[eax + ebx]`, `[edi + ebx]`, `lea eax, [edx + ecx]`; read
  from the user's installed gamemd.exe). The archive, ra2-decomp, mischa85 and Renegade declare int; only Red Alert
  1 declares unsigned. Every twin and archive statement that differs from the tree's inside the function
  (`AlphaBuffer->Bounds`, `(unsigned short)falpha`, the two spelled-out MINs, `techtype->Level` without the cast,
  `delete []`, the typed shape buffer, `KeyNumType input`) leaves all 34 lines as they are; the archive's
  `!Count() ? -1 :` guard and `if (a || b) a = true;` change bytes. So Red Alert 2's own text holds some 45 or more
  signedness conversions that the tree's does not (types of values the function mixes, not one statement), and no
  reference shows where. Not its own locals: each of the function's 81 `int` and `static const int` declarations
  made unsigned alone either changes bytes beyond the ties (38, the image fixes them signed) or changes nothing (43). Before spending on a row with operand-order ties, count how the candidate fix changes
  unsigned arithmetic: a fix that works only by adding conversions everywhere is this counter.
- Reading it: `rebuild/tools/tailmap.compile_text` on a scratch copy with the guard open, one edit list per variant,
  about one second a compile; sweep the number of converted sites in source order from both ends before reading any
  single site as the cause.

## A mixed-order member sum comes from a table-first helper called through a reference local, and equal locals tie by object, not by count (found in the rebuild (lane F12, high))
Found in the rebuild (lane F12, high): the register_order bucket of `rebuild/manifest/tail_buckets.csv`, one lane-hour.
- A two-member sum whose members take opposite operand orders is not an operand spelling. MapClass::Destroy_Bridge2_Near
  0x556520 and Destroy_Low_Bridge_Near 0x557090 (4 bytes each) add the deck walk's X as table + cell and its Y as
  cell + table. `Adjacent_Cell(from, step)` (inline.h: cell + table) gives cell-first for both; the direct sum
  `AdjacentCell[step & 7] + walk` gives table-first for both and also turns the later `(table + walk) + table`
  statement (one-object spellings are shared across sites). Only the twin's statement gives the mix: a file-local
  `static inline Cell Adjacent_Cell_L(Cell const &cell, FacingType facing) {return (AdjacentCell[(int)facing & 7] + cell);}`
  called as `Cell const & from = walk; walk = Adjacent_Cell_L(from, step);` (ra2-decomp src/map.cpp,
  DestroyConcreteBridgeAt and DestroyWoodBridgeAt). Without the reference local (`walk = Adjacent_Cell_L(walk, step)`)
  the frame changes (0x30 for 0x34) and 1,250 bytes differ. Read a mixed sum as "a helper with the other operand order
  at this one site", and look for it in the twin unit before trying spellings.
- Two locals with equal uses, each loaded from a global, tie by the objects they are loaded from. netshare
  Set_Slot_Names 0x5C8DD0 (4 bytes): `open` and `closed` are read from the fixed lobby entries. With the entries as
  one array (`LobbyEntries[0]`, `LobbyEntries[1]`, mischa85's form) the declaration order sets the load order and the
  later-declared local takes ebx, so the image's pair (open loaded first, into ebx) cannot be written: either the
  loads or the registers are exchanged. With the entries as separate objects (main's lobby.hpp and ra2-decomp's
  DAT_00AC119C.. both declare seven pointers) the twin's order (open, then closed) is exact, in either declaration
  order of the two globals. The tie does not move with file-scope declarations: 0 to 63 probe structs before the
  function leave the 4 bytes as they are. A register exchange between two locals loaded from neighbouring elements of
  one array is a question about the array, not about the function.
  Not landed: with the seven entries declared separately tree-wide, netshare keeps every row and gains this one, but
  wonline's CChatEventSink::OnPrivateGameOptions 0x761C50 (2,360 B), which reads two of the entries, loses one
  `lea ebx, [eax + edi]` operand order in its user-list walk at every count tried, and Draw_Player_List 0x73FEE0
  flips by count (the patch is kept in private/dossiers/f12_lobby_entries_separate.patch). One function's tie under
  the array form and another's under the separate form: settle the reader of two entries first.
- A unit-local explicit specialisation of a template member reaches every later site of that type in the unit.
  wonline's Add_Test_Player_Ol_Cruddy 0x7513E0, Add_Test_Player_Potato 0x7514D0 and Add_Test_Player_Potato_Too
  0x7515B0 (2 bytes each: the image's growth sum is `add ecx, eax`, in the GrowthStep register) have main's and the
  twin's text word for word, do not move with 0 to 63 probe structs, and do not move with a standalone vector object
  in place of `Session.Players`. The cause is 3,500 lines above them: `template<> inline bool
  DynamicVectorClass<NodeNameType *>::Add` (the named `new_length` form, lane R21, written for Host_Game 0x7459A0's
  one growth sum, which the image has the other way round). Without it the three are exact and Host_Game is 8 bytes
  off (`add ecx, eax` for the image's `add eax, ecx`); main matched all four with one Add, so the image's two
  orientations are the whole-function count of the Scout1065 note, not two bodies. When a small function's inlined
  template member differs and its text is the reference's, grep the unit for `template<>` before sweeping counts.
  Not changed here: parking Host_Game also unemits three rows only it references (Close_Wait_Window 0x74D780, the
  WonlineStringDialogControl constructor 0x765AA0, CreateGameDialogControl's deleting destructor 0x765AC0), 2,361 B
  for 719 B; link2.cpp and objtype.cpp carry the same kind of specialisation. Apply_Endpoint_Map 0x75C570 (2 bytes,
  the reverse orientation on a `DynamicVectorClass<MultiMission *>` with no specialisation) keeps its bytes at every
  one of 0 to 63 probe structs.
- A flat floating-point sum handed to a double parameter is sorted before the argument slot is reserved, so the
  place of `sub esp, 8` does not answer to the sum's text. TechnoClass::Railgun_Beam_Damage 0x6D6ED0 (19 bytes): the
  image reserves the slot after the third product, ours after the second; `x*x + z*z + y*y`, `x*x + y*y + z*z`,
  `y*y + z*z + x*x`, the twin's `y*y + (x*x + z*z)`, a named `double sum` and a float-returning root all give the
  same bytes (reading the members without the three double locals changes the loads instead), and so do the
  helper declared `__cdecl`, the helper placed as main has it, and 0 to 63 probe structs before the function.
  Main's accepted text is the same helper; what differs is outside the helper.
- Twelve commutative sums over one table do not map one to one onto their spellings. LaserDrawClass::Draw_It
  0x5334F0: with the function statics masked the tree's text is one load pair from the image, in the second
  antialiased glow line. Arguments are evaluated right to left, so the end sum is the first in the code; read the
  frame offsets of the two points before naming a site (the first reading here had them reversed, and the sums
  looked cross-coupled). Four sums are inert (both of the second multiplying line and of the first shaded line; the
  last shaded line's pair moves together); all 256 orders of the other eight were compiled and none is exact, ten
  tying at one exchanged load pair. For the differing line, `start + g, end + g` has the start sum right and the
  end sum's loads exchanged; `start + g, g + end` (the twin's order for the line) has the end sum right and the
  start sum's loads exchanged; `g + start, g + end` is another body, 16 bytes shorter. Named points for the line change the frame, so the image passes temporaries. What is left under
  the twin's order is one commutation of a sum whose operands are both loads: lane F10's global tie, not a
  spelling. A masked diff (statics normalised) is the first step for a row whose first difference is an unbound
  static, and a full search of the live sums costs about a second a pattern.

## A bool function that returns an `||` chain sets eax, and its callers test al; inline shares measured by padding the callee (found in the rebuild (lane F14, high))
Found in the rebuild (lane F14, high): two inline_call rows worked from prepared dossiers, one lane-hour.
- **`return a || b || ...;` in a `bool` function ends `xor eax, eax` / `mov eax, 1`; `if (...) return true; return false;` ends `xor al, al` / `mov al, 1`.** ownrdraw's Is_Listed_Kind 0x5E0DA0 (and Is_Listed_Dialog_Kind 0x5E8590) return through eax while every caller in the image tests al (0x5E08ED, 0x5E491B, 0x5E9614; 0x5E834B, 0x5E8424, 0x5E84FF); Kind_Test 0x5DF660, the if/return form, returns through al. One `bool` prototype with the chain as the return expression gives both the eax body and the al tests: no int body behind a char prototype, no `(char)` cast at the caller. `(chain) ? TRUE : FALSE` gives the same bytes; `(chain) != 0`, a BOOL local, a bool local set in an if, and nested `?:` do not.
- **Enable_Animated_Control 0x5E4780 is ra2-decomp's text with RA2's id lists, apart from one call.** With the twin's Get_Dialog_Type -> Get_Data -> getPointer levels the first lookup expands getPointer and calls keyHash 0x602020, and the two Is_Plain_Control sites and Set_Control_Disabled expand both, as the image has it (il_lab in the unit: Get_Dialog_Type about 42, Get_Data 48, getPointer 132, keyHash 48, Is_Plain_Control 88, Is_Listed_Kind 95, Is_Flag_Control_A 185, Is_Quick_Control_B 88, Is_Quick_Control_D 216, Is_Listed_Dialog_Kind 165, Kind_Test over the cap). What is left is Is_Listed_Kind: the image calls it out of line at all three of its call sites and ours expands it. No budget explains that: at the root it would need less than 95 units left where the later sites still get 180 each, and inside Is_Flag_Control_A the first lookup's share (at least 180 a site) and the helper's (under 95 after its own 185) cannot both hold for any site count. With the predicate kept from expansion (a declared-only name as the twin has it, or `#pragma auto_inline(off)`, both measured as probes only) the row is exact. The four places where the image shows the list expanded (Control_Height, Control_Kind, Control_Flags, Is_Owner_Tested_Control) are one explicit list in the twin too, so nothing in the image need be an expansion of the predicate. Placement: each of the three kind predicates lies directly after its lowest-address caller (Kind_Test 0x5DF660 after Control_Height, Is_Listed_Kind after Is_Tested_Control, Is_Listed_Dialog_Kind 0x5E8590 after Init_Control_Animation 0x5E8130), which is where VC6 puts an on-demand copy of an inline function; but Is_Listed_Kind declared `inline` and defined at the end of the file is still expanded here (probe).
- **Measuring a callee body's share in place.** Pad the expanded helper with k distinct array-element stores (6 units each; repeated stores to one scalar do not count) and watch its nested sites flip: the k of each flip, set against il_lab's thresholds for the helper alone, gives the share y = (budget left - s) / N at k = 0 and N from the spacing of the flips (6/N per store). strtable LoadFile 0x6F8E30: ours gives the header helper about 385 units (N = 3: the helper, Strip_Line, GetLanguageName; about 1,290 left at its site); the image's pattern (the failing exit calls ~CCFileClass 0x51AD20, the other exit expands it down to ~BufferIOFileClass) needs 155 to 185, which is N = 7. ra2-decomp's `static inline _Read_Header` form (header declared first, early return) changes nothing here: both forms sit in the same state. Main reached N = 7 with four coined wrapper sites (Open_File once, Close_File three times). Declaring Read_Text_Entry and Read_Text_File file-static raised N by one only.

## A tiny comparison kept out of line at the top of a function is a missing accessor level (found in the rebuild (lane F11, high))

- The image keeps five calls to `TPoint2D<int>::operator==` (0x4BFB60, 46 units) in four functions: infantry
  Start_Driver 0x504BC0 (twice), fly Nearing_Target 0x4BE720, hover Process 0x4FBFC0 and hover Motion_AI 0x4FDAF0.
  Each discards the result (the `Facing = 0` store of `DirType::Direction(Coord, Coord)` is dead) and each follows a
  virtual `Center_Coord()` of the object asked. At a function's first statement the root budget is whole, so a
  46-unit callee cannot be refused one level down: `(1000 - 98) / N` stays above 46 until N reaches 20.
- The missing level is Red Alert's inline member, `DirType Direction(COORDINATE coord) const {return
  ::Direction(Center_Coord(), coord);}` (ABSTRACT.H:115; INFANTRY.CPP:2089 calls it as `Direction(headto)+DIR_S`).
  As `ObjectClass::Direction(Coord const & coord) const {return(DirType().Direction(Center_Coord(), coord));}` it
  measures 58 units (il_lab, infantry), `DirType::Direction` 98 inside it and `operator==` 46 inside that: alone the
  comparison is a call for budgets of 156..201, with `+ DirType` after it 254..345 (the wrapper's body is divided
  by the sites that follow it in the caller).
- With the member hover Motion_AI is exact without ra2-decomp's unit-local `Facing_To` wrapper, anim stays whole
  without its `_Direction(object, to)` wrapper (the member with the object as a parameter), and the comparison
  sites of hover Process, fly Nearing_Target and both statements of Start_Driver are the image's. Start_Driver's
  first `DirType::Direction` was then 4 units short (`(1000 - 58) / 10 = 94` against 98): one inline site too many
  after it. The archive's `Clear_Occupy_Bit(PositionCoord)` reads a property (`Get_Coord()`, an inline site);
  ra2-decomp's twin has `Clear_Occupy_Bit(Coord(Position))`, a plain copy and no site, and the row is exact
  (817 B, infantry whole). Three spellings of the member's body (temporary, named local returned, the named local's
  call returned) give the same lists.
- A property read is an inline site: when a budget is one site out, look for `PositionCoord`-style property reads
  after the disputed call and at the twin's spelling of the same statement.
- hover Process 0x4FBFC0 after the member: the expanded `Start()` still expands `Coord::As_Cell` (50 units) and
  `TPoint2D<short>::operator==` where the image calls both; charged 48-unit pads at the top of the root give
  As_Cell a call at 3 and the image's whole call list at 6, so the image has 240..288 units less there.
- ra2-decomp's reading (the template's `operator==` declared only, defined at the end of six units, `Point2D` and
  `Cell` with their own) is not RA2's: the image holds ordinary out-of-line copies of
  `TPoint2D<short>::operator==` (0x4FEF20), `operator!=` (0x58DB50) and `TPoint3D<int>::operator==` (0x61A8B0), and
  with the declaration alone Start_Driver still calls `TPoint3D<int>(int, int, int)` where the image expands it.
- The second tiny callee of Nearing_Target, 0x4BFB30 (`abs(Facing) >= abs(rvalue.Facing)`), takes `this` in ecx and
  one stack argument: it is a member, as ra2-decomp's face.h has it (`bool operator >= (DirType const & rvalue)
  const`), not the archive's free inline (which /Gr would pass in ecx and edx). The form shows only where the
  image keeps the call.
- Recipe: when a callee of 40..60 units is a call at a function's first statement, list every image site of that
  callee (`rebuild/tools/disasm.py` of each caller) and read what the sites share before the call; a shared
  argument expression is the body of an accessor. Look for it in Red Alert's headers as well as the archive's: the
  archive's callers can be spelled one level flatter than the source was.
- Coord_Scatter 0x491750: the lock branch is ra2-decomp's spelled-out expression in the image (`X - (X & 255) +
  128`), not `Coord_Snap`; eight natural spellings of it leave `TPoint3D<int>(int, int, int)` expanded inside
  `Move_Coord`, so the level ra2-decomp supplies with its pass-through `_Move_Coord` is still unexplained (Red
  Alert's COORD.CPP has an out-of-line `Coord_Move` at that place; the image has none in coord's range).

## Counting sites with empty probes, and a callee too small to refuse (found in the rebuild (lane F13, high))

- Count sites before measuring charge. An empty `static inline void Probe_Site(void) {}` called k times late in
  the root adds k sites and no charge (measurement only, never landed). hover Process 0x4FBFC0: k = 0 expands
  `Coord::As_Cell` inside the expanded `Start()` and calls `Cell(int, int)`; k = 1 calls `As_Cell` and expands the
  cell comparison; k = 2 calls both, the image's list. Lane F11's charged pads (240..288 units at the top) and
  two sites after `Start()` are the same shortfall; the site count is the smaller statement of it.
- One of the two sites was a conversion the siblings spell out: `Point2D(a).Distance_To(Point2D(b))` (jumpjet,
  aircraft, object, techno, missile) against the archive's `Distance_To(HeadToCoord)` in hover. An explicit
  temporary of the argument's own class is an inline site; an implicit base-class reference is none.
- A wrong virtual hides in a draft that is far off for other reasons: hover Process called `Docking_Coord`
  (slot 0xA4) where the image calls slot 0x4C, `AbstractClass::Destination_Coord(TechnoClass *)`. Compare the
  slot offsets of every virtual call in the diff before reading register differences.
- A two-coordinate level changes operand order where no flat spelling does. hover Process reads `HeadToCoord.Y`
  into ebx before the position's temporary and `HeadToCoord.X` after it; twelve flat spellings of the 2D
  distance do not, and a probe `(Coord const & from, Coord const & to) {return(Point2D(from).Distance_To(
  Point2D(to)));}` gives the site exactly. No reference has such a function (main coined one per unit, in hover
  and in fly); the row stays parked.
- An X-and-Y-only copy of a coordinate before `Facing.Current()`, with only X and Y stored back, is a 2D twin of
  `Move_Coord` over `Point2D` (hover Process; frame 0x4C and the block order come right with a probe twin). Not
  in the archive, ra2-decomp or mischa85.
- A callee of 40 units or less is never refused, so an out-of-line call to one is a statement about its body.
  0x4BFB30 (`abs(Facing) >= abs(rvalue.Facing)`, 36 B) has one caller in the image, fly Nearing_Target, and sits
  among the refused inline copies at the end of fly's object. il_lab (fly): `DirType::operator>=` with the
  references' one-line body is free (expanded at every budget, also inside `Is_Complete_Turn`, 68 units, beside
  `operator-`, about 52), so neither pads nor sites can make it a call. Bodies with the same meaning and more
  nodes (`if (...) return(true); return(false);`, two named ints) are charged, and then three more sites after
  the call give the image's call. The original's body was therefore wordier than both references'; which
  wording is not evidenced, so nothing landed.
- To tell a free callee from a charged one with `il_lab.py`: put the callee's caller in the spec (here
  `Lab_B = Lab_D1.Is_Complete_Turn(Lab_D2, Lab_D3);`) and read the range just above the caller's own size; a
  callee that never appears as a call there is free.
- Pads that flip nothing mean the root is not the level that refuses. particle Gas_Behavior_AI 0x608BB0: the
  image calls `Coord(int, int, int)` twice, `Vector3::operator+=`, `Vector3(float, float, float)` and
  `Vector3::operator*=`. Charged pads at the top of the root: up to 1092 units flip nothing, 1812 gives the
  image's calls inside `Slope_Vector` with the three root sites still expanded, 2292 refuses `Slope_Vector`
  itself. No pad refuses three small root sites while a large callee decided after them still expands.
- The same statements in two functions with the same refused callees are one inline function. Spark_Behavior_AI
  0x609540 holds Gas_Behavior_AI's RA2 block word for word (`old_coord`, `position += velocity`, `coord2`, the
  bridge and blocked tests) and the image makes the same out-of-line calls in both; Railgun_Behavior_AI, which
  has `Coord pos(...)` and `PrecisePosition += velocity` at its root, expands both. A probe level around the block (results by reference) makes
  `TPoint3D<int>(int, int, int)` a call inside both `Coord` constructors, and with 8 to 16 empty sites after it
  `operator+=`, `operator*=` and the second `Coord` constructor are calls: the image's family, not yet its list.
  The archive's text is flat in both functions, so the level is RA2's own and has no reference name. When a
  parked function's budget cannot be explained at the root, search the unit for a second function with the same
  statements before measuring further.
- Scratch compiles through `tailmap.compile_text` share one source path per unit; run variants of one unit one
  after another, never in parallel (parallel runs silently score each other's text).
- Probe sites must stand after the disputed call to count (N runs from the call to the end); before it only a
  charged pad moves anything. mapgen Create_Region_From_Cell 0x56E100: empty sites at the top change nothing,
  a pad of 48 units makes `TPoint2D<short>::operator!=` a call and one of 144 gives the image's whole call list
  (`VectorClass<Cell>::Clear` from the destructor at both returns), 300 overshoots: the image has about
  100..190 units more charged before the returns. A pad sweep is not monotonic past its window, so step it
  finely (48 units) before reading a bracket.
- Fewer free sites late can mean less budget later: the expansions between them and the end divide by a
  smaller N, take more, and leave less for the last sites. Create_Region_From_Cell's pop with the count read
  as a member (`cells[cells.ActiveCount - 1]`, probe only: the member is protected) instead of through
  `Count()` gives the image's loop head and makes `operator!=` near the end a call (1024 -> 555 bytes off).
  A shared index where the image computes `count - 1` twice (`[ecx+edx*4-4]`, then `lea eax, [edx-1]`) is the
  sign that the image did not go through the accessor.

## A family of small members is one coupled budget system: adopt the twin's forms for all of it, and read free limits before reshaping (found in the rebuild (lane F15, high))

- Found in the rebuild (lane F15, high): a row that is only expansions of small members (planmgr
  Planning_Draw_Remembered 0x618090: a colour, `Frame_Lead_Box`, `Frame_Lead_Box_Outer`) is decided by the IL
  sizes of the whole chain under it, and every member of that chain is also a root or a site of other exact rows.
  `rebuild/tools/il_lab.py` over the chain gives the sizes in one compile (Planning_Pixel 56, both frames 96,
  Lead_Box_Rect 62, Lead_Box_Rect2 54, Lead_Rect 72, Lead_Pixel 60, Lead_Coord 58, the centered rectangle 82,
  Planning_Inflate 112, Planning_Coord_Pixel 68); with them the rule of the "Nested inline sites" section predicts
  every threshold il_lab prints: the first frame expands both inflates iff its body gets
  Lead_Box_Rect + 2 * (Lead_Rect + Planning_Inflate) = 430, and it got (1000 - 56 - 96) / 2 = 424.
- The standalone rows hold each size to a unit or two, so no single form can be moved: Frame_Lead_Box as a root
  refuses the centered rectangle with 80 left against 82, Draw_Lead_Box refuses Planning_Coord_Pixel with 66 left
  against 68. A lighter Lead_Rect or Lead_Box_Rect alone fixes the first frame and breaks two standalone rows.
- ra2-decomp's texts of the same family (YR, all matched there) differ from the tree's in six places, and only
  the six together satisfy every row here: Lead_Coord through `Get_Packet()` (an out-of-line accessor of the unit
  is a site: 58 -> 62), the centered rectangle's `Point2D corner; corner = center;` (82 -> 92), Lead_Rect
  `return Planning_Centered_Rect(pixel, 8);` (72 -> 64), Lead_Box_Rect `Rect rect = Lead_Rect();` (62 -> 54), the
  pixel packer with three `unsigned char` locals for the shift counts (56 -> 76), and a file-local `Shrink_Rect`
  in place of `Planning_Inflate(rect, -1)` in the three lead box members (the same instructions, a site of 96
  against 112). Any five
  leave a row off. When a twin family is matched as a whole, adopt its forms as a whole before measuring a single
  one: the twin's sizes are a consistent solution of the same system.
- A draft that calls a sibling the image expands may be a mapping error, not a budget one: the twin's
  FUN_0063D480 is the filled dot (Planning_Fill_Dot 0x61A210), and the draft of Planning_Draw_Filled_Techno
  0x618C00 called the outline dot at eight sites. With the right callee, the twin's `RGB_Pixel` wrapper (one more
  level over the three-int Build_Hicolor_Pixel keeps 0x432D90 a call) and the twin's Fill_Dot text (68 units;
  main's alias locals made it 98) 51 of 53 direct calls agree.
- Measuring the rest with a charged spend at the top of the root (an inline of 12 + 6k units of global array
  stores; `rebuild/tools/inline_probe.py --source` aligns the calls): spends of 40 or less are free and only raise
  the root by the call statement, so the first usable point is 42. Here 42 reproduces every call and 48 loses the
  late `Reached(0)` (44 units): the text is 16 to 34 units richer than the image before the fifth dot. Sizes just
  over the free limit (Has_Planned_Nodes 44, Owner_Is_Mission 42, Should_Draw_Active_Action 46, Reached 44) are
  where a one-unit difference in a header (a member's type, a cast) changes a whole charge; list them first.
- A dword zeroed at entry and never read again is a temporary-construction flag whose condition folded
  (wdtsel Selection::Select_Territory_At 0x72E650): `c ? f() : T()` builds f's result in a temporary,
  copy-constructs the destination and destroys the temporary, and keeps the flag's entry store when c is
  constant. No spelling of a plain initialisation gives the copy (direct, functional cast, reference then copy,
  declare then assign: 174 to 180 bytes). Here only main's `true ?` reaches it and no independent reference has the
  condition, so the row and its dependent Handle_Click 0x72E430 are on the variation list; look for an inline
  predicate or a parameter with a constant argument before calling such a flag unreachable.
- A draft that spells out a test the unit has a member for loses the member's locals: map
  Pick_Random_Tile_Variant 0x55D640 was one register swap from the image with the diamond test written as four
  comparisons, and exact with the matched twin's `Map.In_Radar(cell)` (expanded; the member reads the cell into
  x and y first). The twin's other forms with the test spelled out stayed at 694 bytes.

## A budget a few units long can sit in how a small struct is copied; depth 9 and the wlib lists (found in the rebuild (lane F16, high))

- Found in the rebuild (lane F16, high): planmgr Planning_Draw_Filled_Techno 0x618C00 was two call decisions from
  the image with the matched twin's text (lane F15). Before changing a callee, test whether the body is already
  right: make the disputed callee free with a probe form (here `Reached` as one `&&` expression; its own row then
  differs, so the form is not its text) and give the other the size the window asks for. Every instruction then
  agreed except the expanded test itself, so only the budget was open and no statement had to move.
- Map the window with probe stores inside a callee that is expanded once before the disputed sites (scalar
  global stores, 4 units each, in `Has_Planned_Nodes`): 24 units and up give the image's calls, 16 to 20 flip a
  third site (`Lead_Pixel`) first. A top-of-root spend cannot reach under 42 (40 or less is free), a callee's
  body can.
- The root's own size counts twice when 2 * S is over 1000: a root 12 units smaller is 24 units of budget. The
  twin copied the path start field by field (`Point2D source; source.X = center.X; source.Y = center.Y;`);
  declared and assigned whole (`Point2D source; source = center;`) is the same instructions, a smaller root and
  the image's call list: exact (2,076 B). Other spellings of the same copy are each a different result:
  `Point2D source = center;` leaves `Reached` a call and `Point2D source(center.X, center.Y);` expands
  `Lead_Pixel`. When a budget is a few units long and the callees are the twin's, list the root's struct copies
  and coordinate locals before the callees.
- Declared-then-assigned rectangles cost 8 to 10 units each over initialised ones (Planning_Fill_Dot 68, 76,
  86), with the same bytes for the function's own row; a sibling's form (Planning_Draw_Dot is declared then
  assigned, 78) is not evidence for the other (Fill_Dot at 76 or 86 breaks the filled renderer).
- wlib's `ArrayList` in this tree is the archive's text unchanged (mischa85's is the same file, ra2-decomp uses
  the archive's), and both references' `Dictionary` takes keys as `K &`; the tree's `K const &` exists for
  ownrdraw's `unsigned int` keys, where ra2-decomp keys all three tables by `HWND` with one hash function (the
  image has one, 0x5DE970, bound here under three names). With `K &` wonline's lookups compile and decide the
  same, so the const is not what expands `keyHash` in CChatEventSink::OnFind 0x762F70.
- `growVector` is 170 units and `shrinkVector` 174 (il_lab, wonline, `#define private public` in the spec's
  `pre`): both just under the auto-inline limit, so they expand wherever the budget allows and a root a few call
  statements larger flips them (OnFind expands `shrinkVector` with three more call statements).
  `#pragma auto_inline(off)` around a template member's definition in a header does nothing (the members are
  instantiated where the pragma no longer holds); to probe "never expanded", change the member's size instead.
- Tell a frame miss from an inline miss before working a "calls agree" row: disassemble both, replace every
  `[esp + n]` and the frame size by one token and compare. planmgr Planning_Draw_Techno 0x6182F0 (1,665 bytes
  counted) is then the image instruction for instruction; all of the difference is displacement sizes from a
  frame of 0x178 against 0x174. Its three flags show the shape: the image keeps has_nodes and the attack-move
  flag in one dword (0x12, 0x13), ours gives each its own. Where a declaration stands (function top, block, or
  apart from its assignment) does not move them, and every statement form that changes the frame here does it by
  changing which members expand.
- Wonline_Main_Dialog_Proc 0x7469C0: the image expands the placement new of `ArrayList<int>::add` and calls
  `growVector` twice beside it at four sites. Under main's helper chain the placement new is at depth 9 (a call,
  as "Inline depth limit" says); one helper level less, in eight combinations, expands the placement new and
  `growVector` with it, the budget there being ample. So the image has the two `growVector` calls one level below
  the placement new of the same `add`, which the archive's `add` cannot give and no reference has (main's
  `Make_Room`): the row is on the variation list.

## Look inside the expanded callee before the root; a doubled property read; a second Length site sized by root pads (found in the rebuild (lane F17, high))

- A call difference reported at an offset of the root can lie inside a callee the root expands. BuildingLightClass::AI
  0x433970 showed `TPoint3D<int>(int, int, int)` 0x41B630 called and Length expanded at +0x503; that offset is not the
  follow test but `Detection_Radius` -> `Sweep_Stage`, both expanded there. Sweep_Stage read the distance as
  `Center_Coord().Distance_To(Owner->Center_Coord())`; ra2-decomp's twin and the archive's object.h have
  `Distance_To(Owner)` (`ObjectClass::Distance_To` -> `Distance(Coord const &)` -> `TPoint3D::Distance_To`). The two
  levels leave Sweep_Stage 0x434610 and Detection_Radius 0x434530 the same bytes on their own rows and leave the
  constructor a call three levels down in AI: exact (1,818 B) with AI's text untouched. When a parked root expands
  small functions of its own unit that are exact rows, compare their texts with the twin's first: a form that is
  neutral for the callee's own row is not neutral for its expansion.
- A register that holds 0 through a function (`xor ebp, ebp` early, `cmp eax, ebp` for `test eax, eax`) is what is left
  when another value has lost that register. In FootClass::AI 0x4C8FF0 the image keeps `&Locomotion` in ebx and has
  no zero register; the draft had no spare register because `TClass->MoveSound[random % (unsigned)TClass->
  MoveSound.Count()]` reads the `TClass` property twice (two virtual `Techno_Type_Class` calls, the image has one).
  The archive's `TypeList<T>::Pick(int index)` (typelist.h) takes the list once: `TClass->MoveSound.Pick(
  NonCriticalRandomNumber())` is exact (2,184 B). Count indirect calls too: a "calls identical" verdict made from
  direct calls alone missed the extra `call [eax + 0x80]`. A property written twice in one expression is two calls;
  look for the member that takes the object once (`Pick`, `Random_Pick`) before a helper.
- BuildingClass::Take_Damage 0x43EE70: the frame (0x98 for 0x8C) was two spellings. The archive sums the occupy
  offset first, `Cell(*offset++) + Get_Cell()` (the image copies `*offset` before the virtual call), and both
  distances go through `Distance_To(contact)`: the image's two sites share their temporaries, which only the same
  member chain at both gives (16 combinations of `Distance_To`, `Distance(Coord)`, `::Distance(a, b)` and
  `Coord::Distance_To` compiled; the others add one or two Coord temporaries to the frame). One site is left: the
  image expands Length at the second site and calls it at the first. K out-of-line call statements before the
  final return flip the second site alone between K=32 and K=36, and the function is then the image's, the
  expanded Length converting Y, Z, X as the image does (lane F2's note: the order follows the function's other
  expansions, here it follows the right call list). A flip that needs more than thirty call statements reads either
  as 264 to 288 units of root budget or as the root crossing the 1000 floor only there (2 * S passes 1000 near
  K=33). Three more probes tell them apart: the site does not answer to what the root spent before it (it stays
  a call without the first distance, without `contacts.Add` and without `Delete_All`), and with one inline site
  less after it (`Coord(Position)` for the `Get_Coord()` property at the sound, the same bytes) the flip moves to
  K=17..24. So the root is above the floor, a site after the disputed one is worth 12 to 16 call statements, and
  the image is about three sites lighter after the second distance or 132 to 144 units larger at the root. Pads
  at the end of the root and a site count after the disputed call, taken together, give both numbers in six
  compiles; `Scen->RandomNumber` in place of an expanded `Random_Pick` is told from it by the argument order
  (the expanded helper's call comes before the outer call's pushes).
- `if (x < 0 || x > 3) x = 0;` on an int and the archive's `switch` over the four values with a default compile to
  the same object here (the signed pair `jl` / `jle`), and the same inline decisions: reinf's `_Create_Paradrop` has
  the archive's Create_Air_Reinforcement as its ancestor (reinf.cpp:841), whose switch is the form main's text has,
  and it does not move `Coord(Cell const &, int)` 0x61EA80 in Do_Reinforcements 0x639970. Out-of-line call
  statements inside the paradrop (4 units each) leave the constructor a call from ten on and not at nine: the
  original's paradrop body is 37 to 40 units larger than ours, one size class, not a cast or two.

## A block two functions share may be another unit's inline; a spelled-out one-liner against a nested one; a named count against two Count() sites (found in the rebuild (lane F18, high))

- Pull the references before fitting a level by measurement. The level lane F13 measured in particle
  Gas_Behavior_AI 0x608BB0 is `Ballistic_Move(Vector3 & position, Vector3 & velocity, double gravity, double
  elasticity, double max_velocity)`, ra2-decomp's `include/ballistic.h` (their commit f5e9025, 2026-11-21): the
  move of BounceClass::AI, shared by bounce and particle. With it Gas_Behavior_AI is exact at the first compile
  (`Ballistic_Move(position, velocity, Rule->Gravity, 1.0, 0.0)`), the image's five calls included, and the
  archive's `Slope_Vector` has no user left in RA2.
- The out-of-line copies after a unit's last function name the inlines it was first to refuse. After
  BounceClass::AI 0x4370E0 the image has `Vector3(float, float, float)` 0x437690, `operator*=` 0x4376B0,
  `operator+=` 0x4376E0 and `Length` 0x437710: bounce's object emits all four, and they are the calls particle
  makes. A parked function that calls such copies shares an inline with the unit that owns them.
- A nested one-liner and its spelled-out twin differ at a refused site. `Vector3::Length` as the archive has it
  (`sqrt(Length2())`) is expanded at the clamp in BounceClass::AI with `Length2` refused inside it (a call the
  image does not have); as ra2-decomp's vector3.h has it (`sqrt(X*X + Y*Y + Z*Z)`) the site is refused whole
  and calls the 45-byte copy, the image's call. An outer level expanded with its inner level called, where the
  image calls the outer, means the outer has no inner level. All 140 includers of vector3.h keep their rows.
- An unnamed temporary takes a slot an expanded inline left free; a named local never does. Spark_Behavior_AI
  0x609540 with the archive's `Point3D new_position(...)` has a frame of 0x130; with `Set_Coord(Coord(position.X,
  position.Y, position.Z))` the Coord sits in the slot of the helper's `previous_coord` (frame 0x124, the
  image's) and its base constructor is the image's call to `TPoint3D<int>(int, int, int)` 0x41B630 (the Coord
  constructor expanded, the base refused). What is left there is slot order and registers only (694 bytes; the
  image has `ground_height` above `velocity` and `bridge_height` in ebx), and no natural spelling of the root's
  five statements moved it; the row is not sensitive to declaration counts either.
- A named count is not two `Count()` sites. mapgen Create_Region_From_Cell 0x56E100: `int count = cells.Count();
  Cell cell = cells[count - 1]; cells.Delete_Index(count - 1);` gives what lane F13's probe with the protected
  member gave (`[ecx+edx*4-4]`, then `count - 1` computed again; `operator!=` a call; 1024 -> 555 bytes), so no
  accessor or friend is behind that sign. Create_Zone_Region 0x575D20 in the same file, exact with `Count()`
  written twice, has the shared index in the image: a shared index means two accessor sites, an index folded
  into the address and computed again means one named value.
- A lighter twin form can move a draft away from the image's call list while it lowers the byte count.
  ra2-decomp's Recount_Cells (`Cell empty_cell; empty_cell.X = 0; empty_cell.Y = 0;`) with the named count
  reads 538 against 555, but expands `operator!=` where the image calls it; the for-statement form of the count
  does the same. Read the call list before the count.
- A sweep of every draft parked only for lack of a bound is cheap (64 guards, one compile each, under three
  minutes): open the guard alone, compare over the frozen pass's row. None was exact on 2026-11-22; the two
  closest are map 0x55DEF0 and 0x55E410 (5 bytes each at the pass's size). Eight pass rows do not hold the
  whole function (a 61-byte row before a 3,955-byte gap at mapgen 0x56EF20): those need another bound, the
  frozen-bound precedent does not reach them.
- `pgrep -f NAME` in a wait loop matches the loop's own shell (its command line holds NAME); write the pattern
  as `[N]AME`.

## A frame miss with every call agreeing is a callee's block scope; a by-value helper parameter is a second copy; site counts from empty probes (found in the rebuild (lane F20, high))

Found in the rebuild (lane F20, high):

- Map a "calls agree, frame differs" row slot by slot before changing text. Compile the scratch unit with
  `/FAs /Fa<path>`: every frame reference in the listing reads `_name$[esp+K]`, K being the frame size plus the
  push depth, so the listing gives each object's name and the depth at every instruction. Pair the listing with
  the image instruction for instruction (the mnemonics are equal when the calls agree) and subtract the depth
  from the image's `[esp + n]`: the result is a table of our objects with our slot and the image's slot, the
  reference count and the source lines of each (lane tool: build/r/f20/fm.py, 100 lines).
- planmgr Planning_Draw_Techno 0x6182F0 (frame 0x178 against 0x174): the table showed has_nodes and the
  attack-move flag at 0x12 and 0x13 in the image because the 16-byte slot above them holds 47 references
  (2.94 a byte, under the flag's 3) where ours held 49 (3.06, so the flag sorted above the slot and took a
  dword). Frames over 128 bytes sort slots by references per byte, and two byte objects share a dword only when
  they are neighbours in that order: a one-dword frame difference can be two references in a 16-byte slot.
- Which objects share a slot is liveness, and for the locals of an expanded callee the scope they had in the
  callee decides it. A callee written `if (c) { T a; ... }` gives its locals the block's life; written
  `if (!c) return; T a; ...` they are locals of the whole callee and, expanded, live across the caller's
  enclosing block: they then conflict with the caller's long-lived values and take slots of their own, while a
  return-slot temporary of the same expansion (statement life) still shares. Both forms are the same bytes for
  the callee's own row, so the callee's row cannot choose between them; only a function that expands it can.
  Planning_Draw_Midpoint 0x61A2F0 with the early return gives Planning_Draw_Techno the image's slot for every
  object below its tail. (Scout739 noted the same move in the main tree; the slot table is what finds the
  callee.) Owner ruling, 2026-11-22: ra2-decomp's twin of the helper writes the block, so the early return is a
  form against the twin and the row is held on variation_candidates.csv, whatever the caller's frame says.
- The early return is 2 units smaller than the block (118 against 120, il_lab), and two expansions of it freed
  enough for PlanningNodeClass::Get_Event_For to expand at the tail (frame 0x104). The answer was not a wordier
  helper but the tail's own form: the image has a second 0x70-byte EventClass copy there, which main's text
  (`EventClass event = node->Get_Event_For(techno); if (event.Get_Event_Frame() != -1)`) only reproduces while
  Get_Event_For is refused. The sibling renderer's line from ra2-decomp's twin,
  `int frame = Planned_Waypoint_Frame(node->Get_Event_For(techno));` with the helper taking the order by value,
  makes the copy the helper's parameter and is exact over the early return (the tail lines themselves would
  land flagged; the early return under them is what holds the row). An object the image keeps that the text
  gets only through a refused call is evidence for a by-value parameter at that place; look at what the sibling
  function's twin writes there before sizing anything. A split statement in the helper (`Rect view; view =
  ...;`, 8 to 10 units) also gave the image's bytes and was refused first: against the twin's text of the
  helper and chosen for the budget (the Reposition_Sidebar precedent); a sibling's split form in our own tree
  is not evidence. Three exact routes are on the variation row; none is the twin's helper text.
- A constructor's member initialisers are inline sites decided before the body, and a nested site in one of
  them gets the budget divided by every candidate site from there to the end of the body. wdtsel
  Selection::Selection 0x72D560 keeps `VectorClass<MSSfxEntry *>(int, T const *)` 0x7304C0 out of line inside
  the expanded DynamicVectorClass constructor of its last member: empty inline probe calls before the last
  statement flip it at three or four (one, two and six or more do not), so the image's body has three or four
  more inline candidate sites than the adopted text. ra2-decomp's file-static
  `Load_Selection_Text(label, line)` (its wdtsel.cpp:232, used by its matched Select_Territory) at the two
  string sites supplies them: with it, and Map::Load's third parameter as `bool`, the constructor is the image
  but for the binding of 0x7304C0. Select_Territory 0x72ED80 stays exact with the helper at its four tooltip
  sites, as the twin has it. Landed flagged (owner ruling, 2026-11-22): the helper is a twin unit-local helper
  at Select_Territory (DECISIONS row 85, twin_helpers.csv); its two uses in the constructor have no twin text
  and carry the judgment flag. When a count of missing sites comes out of empty probes, look for a file-static
  helper in the twin's unit before any accessor: main reached this row through two coined accessors and its
  own vector type.
- An unmasked `push eax` of a `bool` result into a parameter is a `bool` parameter; `and eax, 0xff` before the
  push means ours declares it `int`. Where the callee never reads the parameter its own row cannot tell (Map::Load
  0x729510): the caller's push is the only evidence.
- wonline Buddy_Dialog_Proc 0x758750 (1,728 bytes, two sites: `remove(Wstring &, int)` called where the image
  expands it into `get` and `remove(int)`, four levels down through Refresh_Buddy_Status,
  Service_Buddy_Find_Queue and removeHead): out-of-line probe calls at the top of the root (8 units of root
  budget each) do not find a window. One, two: no change; four: seven other sites move; eight: one of the two
  sites expands and nothing else moves; sixteen and more: the ladder block and four more sites move. The two
  sites sit at different shares of one budget, so a single root spend cannot answer both; the next thing to
  measure is each expanded Refresh_Buddy_Status copy on its own (N_i at the timer case and at the refresh
  button).

## A twin text newer than the dossier is the first thing to try; missing nested calls are the root's other inline sites (found in the rebuild (lane F24, high))

Found in the rebuild (lane F24, high):

- Before working a parked row from its dossier, look at the reference checkouts' history for the function
  (`git log -L<start>,<end>:src/<unit>.cpp` in private/reference/ra2-decomp, or its "Record the Nth set" commits):
  ra2-decomp lands matched Yuri's Revenge twins daily, and a dossier or twin table written before such a commit
  still ranks hand-made leads. map MapClass::Reset_Subzone 0x563D80 (1,287 bytes) and techno
  TechnoClass::Draw_Link_Line 0x6D0990 (1,059 bytes) were exact on the first compile of twin texts two days old.
- Reset_Subzone shows what "the image calls a nested constructor, an operator= and a Clear that ours expands"
  means when the statement itself is right. `track->Add(SubzoneTrackingStruct())` is the same in the archive's
  text and in the twin's; under the archive's text VC6 expands the struct's constructor down to
  VectorClass's, the struct's operator= and the temporary's Clear, and under the twin's it keeps
  DynamicVectorClass<SubzoneConnectionStruct>(unsigned, T const *), SubzoneTrackingStruct::operator= and
  VectorClass::Clear as calls, as the image does. The twin differs only elsewhere in the root: `set->Clear()` for
  the open-coded bucket loop, `Rect bounds(0, 0, w, w)`, `Cell(X, Y)` at two uses, `Cell_Region(Cell(X, Y))`, a
  bucket reference, `SubzoneConnectionStruct conn(id)`. A lead that says "write the assignment through the outer
  type" is then the wrong edit: count the root's accessor and constructor sites against the twin first.
- A row on the variation list can still have an ordinary route once its twin is matched: map MapClass::Zone_Span
  0x54F250 (1,386 bytes; main reached it only through a threaded Add specialisation with a dummy flag) is exact with
  the twin's text, which fills one `ObjectType connection` local by hand and calls the two-argument
  `Add_Object(bucket_index, object)`. Check the twin's history before treating a variation row as closed.
- Vector3::Cross_Product's two forms differ in budget, not only in code: in techno Railgun_Beam_Damage 0x6D6ED0 the
  three-argument form (`Vector3 cross; Vector3::Cross_Product(off, delta, &cross);`) gives the image's
  floating-point order where the by-value form leaves 19 bytes, and it also frees enough of the root's budget that
  the local vector's destructor at the return is expanded where the image calls it (0x40CCB0). Two things were
  being traded against each other in one statement; the row needs the three-argument form plus the charged sites
  the original has elsewhere.
- Sizing a missing-site count with discarded accessor statements: in Railgun_Beam_Damage, with the twin's whole text,
  one or two extra `coord.As_Cell();` statements ahead of the loop (scratch probes, never a landing form) make the
  function exact, and three or more break it again: the window is two sites wide, so the original has one or two
  more charged sites than the twin's Yuri's Revenge text. A member-returning accessor does not count (an if/else
  over Cell_Bridge_Occupier() and Cell_Occupier() in place of Cell_Occupier(bool) changes nothing), and an extra
  level inside an already expanded helper did not count here either (Percent_Chance written through Random_Pick,
  at either site or both). Probe with a callee that computes something, and expect the window to be narrow.
## Two sites that answer a root spend in the wrong order; a spent root that still expands a distance; bind a parked draft's template copies first (found in the rebuild (lane F23, high))

- When two sites of the same nested callee differ from the image, probe the root before choosing forms, and read
  the order in which they flip. wdtsel Do_Target_Anim 0x72E780: the image expands `~CDFileClass` inside the first
  `CCFileClass file` destructor (+0x285) and calls it (0x51AD10) at the second (+0x38F); ours calls it at both.
  Out-of-line call statements at the top (8 units of root budget each): one, two: no change; four: the second
  site expands and the first stays a call; eight: both expand. The later site has fewer candidate sites after
  it, so it gets the larger share and flips first: no root spend gives "first expanded, second called". That
  pattern needs more charge between the two sites or more candidate sites after the second, so look at the
  callees expanded between them and at the statements after the second, not at the function's total. Opening
  the first statement's inline (`Remove_Target_Anims()` written out as the archive has it) overshoots at once:
  the teardown's cursor constructor and `operator->` expand where the image calls them, so that level is right.
  Measured afterwards: the pattern is two fewer candidate sites between the destructors and a slightly wordier
  root. With the second file's name read without its inline accessor at both places (main's direct member read;
  the member is private here, probed with access opened) one to six pad statements give the image's pair and
  none does not; the archive's `if (anim != NULL) { delete anim; }` in place of the pads leaves 2 bytes, the X
  operands of the target sum. One accessor site less (a named reference) is not enough, and passing `target.X`
  directly together with the member `Target` makes the root less wordy and loses the pair again. A redundant
  test the archive writes before a `delete` changes no code and still counts in the root's size.
- A root that refuses small charged members can still show a fully expanded distance later. BulletClass::AI
  0x45F710: from the ballistic branch on the image expands Coord's constructor but calls TPoint3D's inside it
  (+0xCE2), calls `TVelocity3D::operator+=` (0x4642A0), the next `Coord(int, int, int)` whole (0x434820) and
  Vector3's constructor and `operator*=`; the two distances after that (+0x1212, +0x163A) are expanded
  completely, differences stored member by member with no `operator-` or constructor call. By the decision rule
  a spent root refuses `operator-` inside `Distance_To`, so those two are not the archive's `Distance_To`
  chain: they are written out in the body or go through a helper whose pieces are all free (HouseClass::
  Where_To_Place_Building's cloak-generator distance has the same shape). Size such a site by what the root
  refused just before it before restoring the archive's accessor there.
- The archive's accessor level at an early site can be right and still score worse until the spend before it
  is right. The same function's rate-of-turn test with `Center_Coord().Distance_To(target_coord)` (archive
  bullet.cpp:457) turns the site from all-expanded into Length called and the constructor expanded; the image
  has the constructor called and Length expanded, which the same text gives once nine `TPoint3D<int>(0, 0, 0);`
  pads stand at the top (one, two, four and six: no change). So the text before the test is seven to nine
  constructor expansions cheaper than the image's; the accessor goes back in together with whatever supplies
  that, not alone.
- Before reading a parked draft's byte count, bind the template copies only it calls. With its guard open the
  unit's object emits them; where a copy is byte-identical to the bound row at the address the image calls
  (wdtsel: `VectorClass<MSAnim *>(int, T const *)` 0x730470 and `VectorCursor<MSSfxEntry *>(V &, int)` 0x730340,
  both rows on main, the first under a seed name), the name goes to symbols.csv with that evidence and the
  draft's remaining difference is code alone (six hunks became three).
- HouseClass::Where_To_Place_Building 0x4F03C0: with main's body in the tree's names the frame size and every
  call agree and the miss is one place in a tie: the sixteen Cell temporaries of the two static tables and the
  `base_cell + offset + scan_offsets[facing]` temporary take the same slots in another order, most of them one
  place off (image 0x80, 0x5C, 0xB4, 0xB0, 0x7C ..; ours 0x80, 0x58, 0xB4, 0xB0, 0x5C ..). Copy-initialised
  Cells and Coords change the frame size and score worse. A shifted tie order with the same slot set points at
  one temporary's reference count or creation place (the Scout680 rule), which a /FAs variable map shows
  directly; spellings of the statements do not reach it.

## A 16-bit global is loaded as a dword only where the compiler knows its place: extern scalars stay 16-bit, extern array elements widen (found in the rebuild (lane F25, high))

Found in the rebuild (lane F25, high):

- Under /G5 VC6 reads an `unsigned short` global with a 32-bit load (`mov eax, dword ptr [g]`, then
  `and r, 0xffff` or a 32-bit `and`) when it may read four bytes there, and with a 16-bit load (`mov ax, word
  ptr [g]`, zero-extended as `xor r, r` / `mov r16, ax`) when it may not. What decides is the declaration the
  unit sees, not the use: (a) an `extern unsigned short g;` scalar is never widened; (b) element 0 of an
  `extern unsigned short g[];` array is widened (element 1, two bytes in, is not); (c) a scalar the unit itself
  defines with an initialiser is widened when it lies at a multiple of four in the unit's data and not when it
  lies two bytes in; (d) defined without an initialiser the first two masks lost seven ownrdraw rows (measured as rows, not
  load by load).
- So the load width of one global across the image tells how it is declared. Survey every reference to the
  address (raw search for the four address bytes, the 0x66 prefix before the opcode): OwnerDraw's three colour
  masks at 0xA763DC / DE / E0 are read as dwords at DC and E0 only inside ownrdraw's own functions (20 sites),
  never at DE, and never in egos (Show_Credits) or srfcache, which only expand the inline Blend_Color. That is
  three scalars defined together with initialisers in ownrdraw.cpp and declared `extern` in the header; the
  tree's two-entry array for the first two (main's form, mischa85's copy of it) reproduced ownrdraw's rows but
  widened the DC load in every other unit that expands Blend_Color.
- egos Show_Credits 0x4B37C0 (2,924 B; main's best 99.54 in ten tries, "frame, register, order"): the 22
  differing instructions were all this one load in the two expanded Blend_Color copies (and the scheduling that
  follows from it). With the three scalars the function is exact as it stood; ownrdraw keeps 229 rows, srfcache
  16, and the other 39 includers of ownrdraw.h do not move. The `(unsigned int)` cast main carried on the red
  mask in Shade_Edges' two halving expressions does nothing and is gone.
- When a parked row's residue is `mov r, dword ptr [g]` + `and r, 0xffff` against a 16-bit load of the same
  address (or the reverse), look at the declaration of g before the expression: array or scalar, defined here or
  extern, initialised or not.
## A product of two calls follows the callees' declaration order; an inline's return form reschedules the caller's other blocks; test a header form on every exact includer before choosing it (found in the rebuild (lane F26, high))

Found in the rebuild (lane F26, high):

- When `f(a) * g(b)` has two calls as operands, VC6 SP3 does not follow the written order: it evaluates the
  callee that was declared later first, stores it, and multiplies the other into it. building
  BuildingClass::Do_MISSION_MISSILE 0x448400: the take-off velocity `TVelocity3D<double>(DirType(DIR_N),
  DirType(DIR_N), 10)` expands `fastmath::sin(yaw) * fastmath::cos(pitch) * magnitude`; with `sin` declared before
  `cos` (the archive's fastmath.h) the object calls cos first, and the Dir256 constructor, which writes the same
  product as `cos(..) * sin(..)`, compiles to the same bytes. With `cos` declared before `sin` (ra2-decomp's
  fastmath.h) both call sin first, as the image does. So a diff that is only "two calls of a commutative
  expression swapped" is settled by the order of the two declarations in their header, not by the expression;
  compare the declaration order with the twin's header before rewriting any statement. All 286 includers of
  fastmath.h were unchanged by the swap, so it costs nothing elsewhere.
- The same class of diff inside an expanded inline (a commuted `fld st(0)` / `fmul [mem]` pair on the first of
  three `X *= ratio` statements) followed the inline's own named values: `T current = Speed(); T scale = speed /
  current;` (ra2-decomp's Set_Speed) against the archive's one `T speed_ratio = speed / Speed();`. Two named
  doubles where the archive has one is a different operand order for the first use only.
- An inline's return form can reschedule a block of the caller that does not contain it. In the same function one
  `push` of the second Create_Bullet's arguments sat on the wrong side of a load (10 bytes); neither argument
  spelling nor the callee's kind (member against the references' free function) moved it. The block also holds
  the expanded `::Direction(Coord, Coord)` a few statements earlier, and that inline's last statement decided it:

  | Direction(Coord, Coord) returns | Do_MISSION_MISSILE | HouseClass::Which_Zone 0x4EAD40 |
  | --- | --- | --- |
  | `return(fastmath::atan2(..));` (archive) | 10 bytes | exact |
  | `double angle = ..; return(DirType(angle));` (ra2-decomp inline.h) | exact | 16 bytes |
  | `double angle = ..; return(angle);` | 6 bytes | 16 bytes |
  | `return(DirType(fastmath::atan2(..)));` (ra2-decomp disklaser.cpp's copy of the body) | exact | exact |

  The conversion written out is what the missile function needs and the named double is what Which_Zone refuses
  (an `fild` of its expanded Distance moves, again in a block before the Direction call). Two lessons: a
  scheduling tie next to an expanded inline is a question about that inline's text, and a header form that fixes
  one function is not known until every exact includer has been checked with it: the twin's own header form
  would have traded a 362-byte exact row for the new one. Probing with one-instruction stores at the head of the
  block did not show a clean count here (each added store moved several instructions), so the table above, not a
  store count, is the measurement.
- Seen while probing, cause not looked into: a scratch copy of the inline placed late in building.cpp refused
  `return(DirType(x));` ("cast to function type is illegal") and took `return DirType(x);`; the parenthesised
  form compiles at the header's own place.

## A destructor called at an early return and expanded at the last one is the site count, not the spend; the missing site can be a cast helper (found in the rebuild (lane F27, high))

Found in the rebuild (lane F27, high):

- TechnoClass::Railgun_Beam_Damage 0x6D6ED0 (1,521 B) holds a DynamicVectorClass local. The image calls
  VectorClass<ObjectClass *>::Clear 0x40CCB0 at the early return inside the loop and expands the same Clear
  at the last return. Both destructors are free and identical, so the spend up to each cannot explain it
  alone: a nested body is decided with (root budget left) / N, N the inline sites from that one to the end
  of the root, itself included. At the last return N is 1; at the early return N counts every site of the
  function's tail. "Called early, expanded late" therefore reads as a budget that is just under
  N x size(Clear) at the early return.
- Two probes tell the two readings apart in one compile each (scratch only, never landing forms): an empty
  inline function called once after the loop (one more site, no spend) and a few constant stores added
  inside a charged helper ahead of the return (spend, no site). Here both flipped the call: one site after
  the early return, or 1 to 4 IL units before it (stores of 4 and 6 units inside the length helper). Lane
  F24's reading "one or two charged As_Cell sites short" was the same window from its far end; the near
  end is four units, so a row like this is close to any small header difference.
- The missing site was the fallback target's cast. The archive writes `dynamic_cast<ObjectClass *>(abstract)`
  there; RA2 has the object flag test, which ra2-decomp's twin text writes out
  (`abstract != NULL && (abstract->AbstractFlags & 2) ? static_cast<ObjectClass *>(abstract) : NULL`) and
  which is, word for word, the body ra2-decomp's object.h gives the archive's As_Object(AbstractClass *).
  `ObjectClass *obj = As_Object(abstract);` is one inline site, expands to the same bytes, and makes the
  function exact. Recipe (lane F6's, for casts): when a trailing-site probe gives one site, look for a
  spelled-out null-and-flag test after the disputed nest and for the reference header's inline whose whole
  body is that expression (cast.h As_Techno / As_Foot, object.h As_Object).
- Before reading a spend off a helper's spelling, check that the helper is charged at all: a callee of 40
  units or less is free and its size never reaches the root (the twin's Is_Techno spelling changes nothing
  here, lane F24's probe); only charged callees and the site count move this kind of row.
- A charged spend that leaves no code: `inline void Pad(int x) {if (x) {a[0]=0; a[1]=0; a[2]=0; a[3]=0; a[4]=0;}}`
  called as `Pad(0);` is charged its whole IL size (it is over 40 units) and folds to nothing, so a probed
  function can come out exact and the rest of its diff can be read. MapRegionClass::Create_Region_From_Cell
  0x56E100: two or three such spends leave the last return's Clear expanded, four bring a Cell constructor
  out of line; the image's spend lies in a window about 40 units wide between them. At a last return the
  divisor is 1: a destructor called there is always spend, never sites.
- "The first of eleven like statements calls, the rest expand" (MapGeneratorClass::Read_RMG_INI 0x579960,
  `list = ini->Get_IntList(section, name, list);`) is the same division read from the other end: each
  statement's nested operator= gets root / (sites left), which grows as the sites run out. Four to seven
  more call statements in the root (8 budget units each, the root being over the 1000 floor) reproduce every
  decision of the image; three or eight do not. A row like that is a root-length row.
- The floating-point order of the same function (the square root's argument reserved after the third
  product) needs the three-argument Vector3::Cross_Product into declared vectors and the twin's sum order
  y * y + (x * x + z * z); the by-value cross products give the other order whatever the helper says, and
  the tree's x, z, y sum leaves two bytes (two double slots exchanged).

## An argument held across a later argument's call was computed in an earlier statement; of two member stores before a call the first is the one deferred (found in the rebuild (lane F28, high))

- Arguments are evaluated last first and each result is pushed at once: `f(fmt, g(a), g(a))` compiles to call,
  push, call, push. Where the image has call, `mov ebp, eax`, call, `push eax`, `push ebp`, the value pushed
  second was computed before the argument list began: a named value in an earlier statement. Wait_For_Players_To_Load
  0x65C520 (676 B): the first name's conversion named (`char const * narrow = Wide_To_Narrow(name);`) takes the
  parked draft from 201 to 77 bytes, and the drop loop's entry test turns from `cmp eax, 1` into the image's
  `cmp eax, ebx` (the slot's register) with it. Its comma step is in the image's order too: `inc ebx`, `inc esi`
  is `slot++, i++`.
- Two member assignments to a local whose address the next call takes (`probe.X = a; probe.Y = b; f(probe, true)`):
  when both values are loads, VC6 stores the second assignment's member before the argument pushes and defers the
  first one's store until after them. So the member stored after the pushes was assigned first in the source.
  MapClass::Subzone_Span 0x564290: the right-hand probes store X early and Y late, which is `probe.Y = y;
  probe.X = end_x;`; the archive's `probe = Cell(x, y)` is a temporary plus a dword copy the image does not have.
- A register variable that has a home slot is reloaded from it after each block that borrows its register
  (Subzone_Span: seed in ebp, the scan position in edi; the reload sits at the join, or at a loop's latch when
  the loop body borrows the register and the loop top reads the variable). One store after the loop that changes
  the variable means one variable: a second store of the same register there is a second variable holding a copy
  (the archive's `begin_x = x`).
- A relocation-masked instruction diff (unbound fields given a marker base, absolute addresses folded, jumps as
  labels) reads the register and layout residue of an unbound parked draft before any binding work; byte counts
  of such drafts mostly count relocation fields.

## Diagnostic count sweeps (flipsweep), a plain function the caller will not take whatever its pool, and a twin's bool return that moves the frame (found in the rebuild (lane O47, high))

- `rebuild/tools/flipsweep.py UNIT ENTRY --func TEXT --kind local|store|call|expr|stmt --at start|end|before:RE|after:RE
  --max K` (idea from ra2-decomp's tools/flipsweep.py, commit 3f4505e, GPL; rewritten for rebuild.py) adds 0..K copies
  of one diagnostic statement to a scratch copy (guards around the function opened) and prints the k at which the set
  of differing lines changes. A flip is a target for natural source, never a fix; the probes never land.
- ra2-decomp's note (1e9ffea) that a scheduling tie inside one block can follow the block's instruction count before
  scheduling was confirmed here on Draw_Health_Bar 0x6C3F00: the twin's YR text carries `offset.Y +=
  TClass->PixelSelectionBracketDelta;`, which RA2 lacks; without it the last pip loop's Y sum loads its operands in the
  other order (4 bytes), and a folding `+= 0` there (diagnostic only) gives the image. No natural RA2 statement found.
- Damage_Low_Bridge_EW/NS, Damage_Low_Bridge2_EW/NS (5 B each): the tie is a register choice between the two right-edge
  sums of the first expanded Union. Measured with the probes: deleting any one Damage_Low_Bridge_Piece call statement
  gives the image; moving that statement above the Union (same pool, same site total, fewer sites after the Union)
  does not; deleting only the call node and keeping its argument temporaries does not; deleting only the argument
  temporaries (or writing `Cell(cell.X - 1, cell.Y)`) tips the second Union into expansion (1302 -> 1424..1440 B); one
  dead inline probe anywhere is neutral and two tip it; duplicating call statements keeps ours. So the function sits
  one notch from the second Union's expansion in both directions, and the tie needs the pool and the site total to
  fall together, which no evidenced text does (TibSun, ra2-decomp's matched YR twin 0x57BCF0 and mischa85 all have the
  tree's statements; YR's differs only in `Kill_Illegal_Occupiers(kill)`). It is not the "nested budget / sites after
  the call" split: moving the statement keeps the miss.
- Default_Dialog_Proc 0x5FFB00: the image expands the plain function Show_Dialog at both WM_INITDIALOG sites; ours
  never does, even with 12 extra dead locals in the caller (pool not the limit), while cutting any three statements
  from Show_Dialog lets it in. So Show_Dialog's own size is over the plain-function cap by about three call statements.
  The twin's forms (the EnumChildWindows one-line wrappers Assign_All_Control_Sounds / Assign_Button_Kinds /
  Init_Control_Animations, no `using` line, no cast at Set_Control_Art, Get_Data at WM_PAINT, a constructed size
  point) keep Show_Dialog exact but do not lower it enough. WinData is already flat in this tree, so ra2-decomp's
  PrepareDialogChildControls lever (a nested struct member costs one node more) has nothing to remove here.
- A twin's bool declaration of a predicate whose body returns `cond && cond` still compiles to `mov eax, 1` in the
  callee but makes callers test `al`; in Draw_Health_Bar it also took 4 bytes off the frame. Is_Red_Health /
  Is_Yellow_Health declared bool with the twin's one-line bodies keep object (111/111) and building (288/290)
  unchanged and drop building's two `(char)` casts; patch kept in lane scratch, not landed (object.h needs the full
  includer gates).
## A coined unit-local specialisation costs every later site; the whole twin text before any part of it; scratch registers step with each named local and wrapper; an empty inline call is a site probe (found in the rebuild (lane F29, high))

Found in the rebuild (lane F29, high):

- wonline carried `template<> inline bool DynamicVectorClass<NodeNameType *>::Add` (a named new_length form no
  reference has, written for Host_Game 0x7459A0's one growth sum). It turned the sum at every later
  Session.Players.Add of the unit: OnUserList 0x760C00 (30 bytes), the three test players (2 bytes each) and the
  three sites of OnChannelJoin 0x75F530. Removed, those are exact with vector.h's Add and unchanged text, and
  Host_Game is exact again with the host's address built in place, the statements main's exact text has there,
  where the tree had `User_To_IPX_Address(user)` expanded: the same bytes, another count. When a small
  count-sensitive row is fixed by a unit-local form, check what main's accepted text spells out in that function
  before coining anything; a written-out block and an expanded helper are not the same count.
- Take the twin's text whole before judging it. RadarDiplomacy::Update_Diplomacy_Row 0x634670 was 6 bytes off
  with a hand-tuned draft; each single statement of the twin tried alone looked far worse (202 bytes by
  position, the callee-saved registers exchanged), the whole twin text left 26 bytes of scratch registers, and
  one more named local in the twin's own form made it exact. A low twin score is not a text problem either:
  TechnoClass::Rock 0x6D5F40 (0.59: a Yuri's Revenge parameter and float constants) and RadBeam's two step
  routines (0.72: a degree factor that is a variable of the file, not a literal) were exact on the first or
  second compile of the twin's statements.
- Scratch registers: a table value read inside a call's argument is a temporary that takes the next register
  of the eax, ecx, edx rotation; the same value in a named local takes eax over its index. Every inline
  wrapper call or named local ahead of a site moves the rotation of the temporaries after it by one step. A
  draft whose temporaries are one register off from some point on wants one more (or one fewer) named value or
  wrapper before that point; look at how the twin names the neighbouring values first.
- A do-while search helper (`i = 0; if (count > 0) do {...} while (++i < count)`) peels its first pass when it
  is expanded after a path on which the result is already known null; the plain for loop keeps one loop
  (Planning_Left_Press 0x617340, 847 to 17 bytes). Held as a variation: the twin has the do-while and every
  credited row is exact with either.
- Probing inline budget splits in scratch (never landing forms): `inline void NopSite(void) {}` called k times is
  k more inline sites with no spend; F27's `Pad(0)` is spend with no code. The two move opposite ways and tell
  which the image has: netshare Scenario_DlgProc 0x5C69E0 needs five or six more sites between its second and
  third list (the second then calls the vector constructor and expands Clear, the third expands
  Select_List_Item_By_Data, as the image); the ScenarioClass NoInit constructor 0x65B780 needs one site or one
  spend in its body; planmgr Planning_Execute 0x614BA0 needs fewer sites near the end of the root (the selected
  node stored directly in place of its setter lets Planning_New_Token expand). Compare the direct-call lists of
  the two listings, not the byte count: a budget row's count by position is meaningless.
- An image block order that differs from the draft's case order is the source order: rewriting
  Scenario_DlgProc and OwnerDraw::Default_Dialog_Proc in the twin's case order made every call up to the first
  budget decision the image's. A big ordinary function the image expands twice and still emits (Show_Dialog
  0x5FF7E0 in Default_Dialog_Proc) is not `inline`: the keyword expands both sites but drops the body.
- OnChannelJoin's last 17 bytes are a commutative operand order inside the expanded ArrayList<User>::add
  (`lea eax, [edx + ecx]` against `add ecx, edx`); the same header text gives the other order in OnUserFlags.
  It moves with the number of memory references in the function, not with locals, types or position in the
  file: 29 to 33 more load-and-store statements after the site give every instruction of the image, 16 before
  it flip the growth sums of the three Add sites the wrong way. No reference form found; a row to revisit when
  one of its inlined callees changes text.
- A parameter type change in a class header (MultiplayerGameMode slot 0x0C to `WideWstring *`) renames a
  vtable slot's symbol: graft every includer of the header, not only the units whose sources changed, or the
  whole-file build refuses the vtable's data section.

## An operand-order tie that counts the function's distinct static addresses, dead ones included; read a three-site budget with every call in the filter (found in the rebuild (lane F32, high))

Found in the rebuild (lane F32, high); nothing landed, the probes are diagnostic only:

- CChatEventSink::OnChannelJoin 0x75F530 (17 bytes: `add ecx, edx` against `lea eax, [edx + ecx]` in the expanded
  ArrayList<User>::add). F29's "memory references" are distinct static addresses named in the function's own text,
  and they need no code: k dead reads `ProbeM[k];` of an extern array give every instruction of the image at
  k = 45..47, 61..67, 93..95 and 125..127 and leave 2 to 14 lines elsewhere above 44. One unit per distinct address
  (also under `if (0)`; a block-local initialised from one about two; a string literal about a third); the same
  address again, reads through a pointer parameter, locals, empty blocks and constant casts count nothing. The
  counter is the function's own: the same reads in the next member function, every other guarded body of the unit
  compiled, and 1 to 64 `struct P;` lines at the unit's first line or just above the class do not move it. So
  before reading such a tie as a declaration window, put code-free reads of distinct globals in the function and
  in its neighbour: only the first moves this kind.
- A code-free probe is the cleaner ruler for it: F29's load-and-store statements gave 29..33 and added bytes each
  (they seem to weigh about a unit and a half); dead reads give the thresholds with the listing otherwise equal, so "exact" can be
  read off the diff.
- netshare Scenario_DlgProc 0x5C69E0: when a budget row has several sites of one helper, put every call the
  helper can make in the probe's filter (constructor of each level, Clear, the plain callee). With the vector
  constructors in it, no site count at one place gives the image: sites after the mode list turn the random map
  site with or before it, sites at the top only expand the last select, spends take the last site first. The image
  has the middle site poorest (constructor called, Clear expanded) and the draft has it richest, which a root-wide
  count cannot do; the difference is in that case's own text.
- An accepted text on main is a reference for a helper's form: Planning_Pick_Node 0x616070 on main is the plain
  for loop the rebuild held as coined for Planning_Left_Press 0x617340. Look at main's text of the function a
  twin's file-local helper stands for before listing the plain form as a variation.
- Scheduling inside an expanded copy that differs from the same body standalone (Planning_Refuse's `push 0`
  against `mov edx, 0x2000`) was not moved by counts (locals, stores), by the callee's text, by nesting or by
  cutting the root down to one copy: every copy expanded in that root has the other order.

## A matched twin of the same size is taken whole before any operand search; an operand-order tie can follow the function's expression count, dead expressions included (found in the rebuild (lane F31, high))

- LaserDrawClass::Draw_It 0x5334F0 (1,906 B) stood at 12 bytes through four lanes and a 256-order operand search of
  the tree's draft. ra2-decomp's matched Yuri's Revenge twin has the same 1,906 bytes; its text taken whole was exact on
  the first compile. It differs in three places at once (no named direction before `As_Facing()`, the outer colour
  tested member by member instead of through `operator==` on a temporary, and its own operand order at each glow sum),
  and no single one of them reads as the cause from the diff. When a twin is matched and has the image's size, compile
  its whole text under the tree's names before reading the residue. A relocation-masked diff of zero hunks with
  unbound function statics is an exact row waiting for bindings: name the atexit thunk rows as the object names them
  (the `_$E` counter moves when a guarded function is opened), then `check --learn` binds the statics.
- Damage_Low_Bridge_EW 0x55DEF0 (5 bytes, one load order in the expanded Union): the order follows how many expression
  nodes the function holds after inlining, counting ones the optimiser later deletes. In place of one deleted
  Damage_Low_Bridge_Piece statement, a dead inline that only copies two members keeps the image's order; the same
  inline with one subtraction gives ours; `Cell(cell.X - 1, 0)` (one load, one subtraction) keeps the image. Dead
  scalar assignments (`kill = true`) do not count. The text is three to four simple call statements over the
  threshold. The inline decision for the later Unions is a second, separate measure that moves the other way (calls
  and no-op statements add room, expanded sites spend it), so a row can sit in a narrow window of both. Probe with dead
  inline helpers of graded size (never landing forms): the smallest helper that flips the order back sizes the gap.
- `&Map[Cell(cell.X, cell.Y - 1)]` and `&Map[cell - Cell(0, 1)]` compile to the same lookup instructions; they differ
  only in inline sites and nodes. Passing `cell - Cell(1, 0)` to a `Cell const &` parameter is two temporaries (the
  operator's TPoint2D<short> and the converted Cell, a dword copy); `Cell(cell.X - 1, cell.Y)` is one.
- A variable that is a copy of another (`begin_x = x`) can take the register with a home slot while the source
  variable's first web is coalesced into it; the image then reloads that register from the copy's home after each block
  that borrows it and the source needs no home (MapClass::Subzone_Span 0x564290). The top-of-function stores come in
  declaration order, which tells whether such a copy is declared at all.

## An out-of-line constructor the image calls is the source form; site probes placed between two decisions; callee-saved registers follow use counts (found in the rebuild (lane F34, high))

Found in the rebuild (lane F34, high); nothing landed as bytes, the probes are diagnostic only:

- UnitClass::Tunnel_AI 0x6FAA30 and InfantryClass::Tunnel_AI 0x5025C0: the "DirType::Direction calls out of line" were
  never Direction: the callee 0x423EF0 is RA2's own `DirType(Coord const & from, Coord const & to)` constructor
  (anim.cpp). `DirType direction = DirType(Center_Coord(), LastTubeCoord);` gives the call and the image's copy of
  the temporary. When a draft expands a helper where the image calls something, look up what the callee is before
  reading it as a budget miss.
- A value the image holds in a scratch-saved register across exactly one call and then drops was not a named local:
  `(Map.Get_Height_GL(exit) - Map.Get_Height_GL(enter)) / height_step` evaluates the right operand first and keeps it
  in ebx; the named `enter_height` took the frame slot and pushed `distance` into the register.
- A self-copy of a member the statement does not change (`mov eax, [edi+8]` ... `mov [ebp+8], eax`) is an
  assignment from a sum (`a = a + Coord(dx, dy, 0)`), not `+=`.
- Where a probe's empty inline sites go matters as much as how many: in Tunnel_AI sites at the end of the root starve
  the later operator+ before they starve the first distance's Length (both have them after), while sites between the
  two decisions lower only the first one's share. Put the probe between the decision that must fall and the one that
  must stand. Five or more there give every instruction of the image; the frame then tells whether the real sites own
  locals (eight bytes short here, so they do).
- BuildingClass::Do_MISSION_GUARD 0x445620: one to five empty sites after Distance_To, or about 100 units of charged
  inline before it, are exact byte for byte. Checks made on the way: a non-inline function of the unit is a site only
  under the auto-inline cap (Clear_Weapons_Factory_Bib is not until cut to six statements; GetOccupantCount is);
  `DebugString` is only an empty inline where dbgprint.h's stub wins, in building.cpp it is the real 0x4068F0;
  Red Alert's `::Distance(Center_Coord(), coord)` member form is cheaper than TibSun's Distance_To level, so it expands
  more, not less.
- Callee-saved registers go by use count: Net2SetHouseAndColor 0x5BCCF0 keeps the search key in ebp through its loop
  and loads `house` at first use only when `house` has one use fewer than the twin's three (diagnostic); in
  Wait_For_Players_To_Load 0x65C520 the image's esi, edi, ebp are i, name, held value in falling use count. When two
  register parameters swap homes, count the uses of each in the draft against what the image needs before trying
  shapes; a use the image does not show (a debug stub's argument, an assert) is the usual missing one.

## A callee the image calls from among a unit's inline copies is a refused header inline, reached through an inline wrapper; no debug stub stands behind the empty-site rows (found in the rebuild (lane F35, high))

Found in the rebuild (lane F35, high). The lane tested one question across the rows that are exact once code-free inline
sites are added (Do_MISSION_GUARD 0x445620, both Tunnel_AI, the ScenarioClass NoInit constructor 0x65B780, netshare
Scenario_DlgProc, Damage_Low_Bridge, OnChannelJoin): did Westwood's text hold inline calls that compile to nothing and
that the references dropped?

- No debug or validation construct was found. Searched in the TibSun archive: `assert` is `((void)0)` (assert.h:28) and
  `BStart`/`BEnd` are empty macros (_bench.h:24), so neither is a site; `Mono_Printf` is `Mono.Printf`; the empty inlines
  are `DebugString`/`DebugStringNoPrefix` (dbgprint.h:22, variadic, so never expanded: in RA2 every call pushes its
  arguments and calls 0x4068F0), `Last_Error_Text`, `CargoClass::AI`, `StageClass::AI`, `BuildingClass::Rotation_AI`,
  the type classes' `Init(TheaterType) {}` and `TerrainTypeClass::One_Time`; none is called in the counterpart of a
  listed row. The archive marks discarded results where its image showed a call (unit.cpp:346 `Get_Coord()`, which the
  Tunnel_AI draft already has and which is code-free in RA2 because Get_Coord is no longer virtual; building.cpp:3786
  and 5929, techno.cpp:2110, infantry.cpp:4245 `height = height`), all in other functions. ra2-decomp's and mischa85's
  headers hold no further stub; mischa85's Tunnel_AI is the archive's text unmatched and ra2-decomp has none. Do not
  repeat this search.
- What was found is a wrapper level. 0x423EF0, which the tree carries as a constructor `DirType(Coord, Coord)` defined in
  anim.cpp, is the out-of-line copy of face.h's inline `DirType::Direction(Coord const &, Coord const &)`: it lies among
  anim's inline copies (after `??_GAnimClass`, before a CDTimerClass template constructor), anim's object emits that
  member byte for byte without the constructor (Flaming_Guy_AI's refused site), and the image calls it seven times, never
  at root level. A root-level `temp.Direction(a, b)` always expands (one to eight empty sites after it do not refuse it);
  through Red Alert's inline `ObjectClass::Direction(Coord const &)` (object.h, ABSTRACT.H:115) it is two levels down and
  is refused as the image has it. So where the image calls a function that sits among a unit's inline copies, look for
  the inline wrapper that puts the site one level deeper before writing an out-of-line form: `Direction(LastTubeCoord)`
  in both Tunnel_AI and `LinkedTo->Direction(coord)` in fly Nearing_Target give the image's calls of 0x423EF0. In
  UnitClass::Tunnel_AI the wrapper accounts for three of lane F34's five empty sites: two are left, anywhere between the
  first direction and Adjacent_Cell.
- The constructor is not removed here: without its declaration face.h is ra2-decomp's face.h line for line, and of the
  212 units that include it only queue changes, where Print_CRCs 0x62A360 (11,223 B, declaration-count sensitive) flips.
  Recorded for the owner: the row can be bound to `?Direction@DirType@@QAEAAV1@ABVCoord@@0@Z` (`check anim --learn` does
  it) and the constructor dropped from face.h and anim.cpp whenever Print_CRCs' window allows.
- A frame map from the compiler's own listing: compile the scratch unit with `/FAs` and an absolute `/Fa` path
  (build/r/f35/m.py `--fa`); the listing names every frame reference (`_distance$[esp+120]`), and when a probe makes the
  instructions equal one for one, pairing listing, object and image line by line gives the image's slot for each of our
  named locals and temporaries (build/r/f35/frame.py). For UnitClass::Tunnel_AI it shows the 8 missing bytes are not a
  missing local: the image keeps the two `Cell_Coord()` return temporaries in slots of their own (ours shares them with
  the other temporaries and with the tube's exit), puts `coord` in the exit's slot and the vector of occupiers above it.
  Empty sites that own a temporary (a discarded `Get_Coord()`, a by-value or const-reference parameter, a local) do not
  add frame; a file-local inline around each `Map[x].Cell_Coord()` gives 0x70 with another layout and too little
  budget. The frame is a packing order, not a count.
- Checked and ruled out for Do_MISSION_GUARD: ra2-decomp's spelling of Is_Techno (`unsigned char flag`, `flag != 0`)
  changes nothing; an inline `Assign_Mission(mission)` over `QueueMission(mission, false)` (199 of 212 sites pass false)
  has no out-of-line copy anywhere in the image and is more likely a default argument, which is no site; radio.h's
  Transmit_Message forms are three virtuals in RA2, no inline wrapper. For the ScenarioClass NoInit constructor the image
  default-constructs RandomNumber, PauseTimer and the three type lists, so the missing site is not one of their `(x)`
  initialisers, and SpecialClass has no NoInit constructor in any reference. For Nearing_Target the refused
  `operator>=` (0x4BFB30, its only call in the image) does not answer to empty sites at three places (1 to 8).

## A twin matched since the last map is the first compile; a helper's nested call is told from a root call by spend probes (found in the rebuild (lane F36, high))

Found in the rebuild (lane F36, high):

- CellClass::Reduce_Tiberium 0x475DB0 (556 B) stood at 397 bytes with a draft that reused the parameter as the result.
  ra2-decomp matched its identical Yuri's Revenge twin a few hours after the queue's twin map was made; the twin's whole
  text (a named `reducer` set on both arms, one return) was exact on the first compile. Before working a queue, diff
  ra2-decomp's data/manifest.csv between the map's commit and its head (`git diff MAPREV HEAD -- data/manifest.csv`):
  every added line is a row to compile first.
- ParticleSystemClass::Smoke_AI 0x60BB70: the image calls DynamicVectorClass<ParticleClass *>::Add at two sites and
  expands it at the third. Spend probes tell where such a call lives: with `new` and Add written in the root, no number
  of charged pads makes Add a call (a depth-1 site is expanded whatever is left); through the unit's plain member
  Spawn_Particle, which the compiler expands on its own, the nested Add becomes a call with 20 to 28 pads ahead or 12 or
  more empty sites after, exactly the image's split. A result the image keeps in a memory local, passes by address and
  then copies into a second variable is that helper's local and its return value. Look for the unit's own small
  members (here Spawn_Particle and Spawn_Held_Particle, which the exact Spark_AI and Railgun_AI already use) before
  reading "called early, expanded late" as a budget of the root's own text.
- A `shr reg, n; and reg, 1` flag read stored to a byte temporary before its test is the body of an Is_Techno-style
  accessor (`unsigned char flag = (AbstractFlags >> n) & 1; return(flag != 0);`); `test byte ptr [..], mask` after a null
  test is cast.h's As_Foot form. The two are different helpers in the same function.
- OwnerDraw::Owner_Button_Proc 0x5F0320 (same size, 87 masked hunks) has one cause at its first instruction: which of
  ebx, edi, esi take the previous procedure, the origin's width and its height. The zero register of WM_PAINT, the
  slot shared by colour and shape and the frame number held in eax all follow from ebx being free there. The origin
  constructor, declaration orders and extra uses did not move the three.
- order_search.py needs a units.json row: for a no-row function add an image-derived row in the working copy, run it,
  and restore units.json.

## A record fetched into its own pointer against a second pointer; a new twin text is pulled before anything else; one reference more or less decides who gets the callee-saved register (found in the rebuild (lane F33, high))

Found in the rebuild (lane F33, high):

- Check the reference pull first. Of the lane's exact rows, three were on the first compile of a twin text
  ra2-decomp had matched the same night: map Repair_Bridge 0x555A60 (2,743 B, a group-A row that was exact in main
  only with coined helpers), cell Reduce_Tiberium 0x475DB0 (556 B) and, with RA2's own statements kept,
  netdlg2 Net2SetHouseAndColor 0x5BCCF0 (403 B). The twin list a pull prints covers only rows that have a
  tail_buckets entry: read the twin project's log since the last map as well (Reduce_Tiberium was not on the list).
  A twin's commit can also change a helper's form: the one that matched Planning_Draw_Techno's twin gave the
  midpoint helper the early return that three held routes here had needed.
- `WinData * record = NULL; getPointer(window, &record); EditRecord * data = (EditRecord *)record;` is not the
  same code as the twin's `WinData * data = NULL; getPointer(window, &data);`. With the pointer's own address
  taken, VC6 copies a member through a scratch register before pushing it (`mov ecx, eax; push ecx`), keeps a
  decremented member in a callee-saved register beside the pushed copy, and steps the scratch rotation of the
  pushes after it. OwnerDraw::New_Edit_Proc 0x5F22A0 (2,215 B) was three such sites from the image, nine forms
  of the argument expressions changed nothing, and the twin's declaration alone made it exact. A view struct
  cast from a fetched record is a second pointer: name the record's fields in its own struct instead.
- A header change that only names members (three members where a reserved array stood) still moves the
  declaration count: wonline Encode_Game_Options turned, and ownrdraw Trackbar_Proc came back. Probe the turned
  row on both header states with forward declarations at the end of the changed header (lane tool
  build/r/f33/cs.py) before parking it; run countsens after, not before, the guard changes of the same tip.
- Which of two values takes the one callee-saved register left is a matter of single references. In
  Net2SetHouseAndColor the image keeps `who` in ebp through the search loop and loads `house` into ebp after it;
  ours gave ebp to `house` for the whole function and read `who` from its home slot inside the loop. Replacing
  any one of house's three references (probe) gave the image's choice, so the two weights were one reference
  apart; the twin's `node` local naming the slot inside the loop as well (a looked-up value, flagged) made the
  function exact. Read the first instructions after the prologue: `mov [home], edx; mov ebp, ecx` against
  `mov ebp, edx; mov [home], ecx` says which parameter lost.
- The same question is open on three rows where nothing but the callee-saved registers differ, and none of them
  is a count (dead locals and expressions leave them): netdlg2 MPlayer_Host_Dialog_Proc 0x5BEFE0 (61 bytes: message and
  lparam exchange ebx and edi; the pair turns when lparam is not passed in the set-up case's call, and with the
  order of the two point assignments, but not with one to four more reads of either), scenario
  Wait_For_Players_To_Load 0x65C520 (77 bytes: i, name and the held conversion one step round esi, edi, ebp) and
  ownrdraw Owner_Button_Proc 0x5F0320 (the previous procedure and the origin's width and height one step round).
  Adding uses at the top of a function does not move such a pair; removing the one use that keeps a value alive
  across a long block does.
- A pip loop's sum whose two operands are loads commutes with the references to the local's member, not with the
  spelling of the sum: TechnoClass::Draw_Health_Bar 0x6C3F00 loads `xpoint.Y` before `offset.Y` only when
  `offset.Y` is referred to by member somewhere ahead of the single Point2D sum (a folding `offset.Y += 0`
  anywhere before the loop, or Yuri's Revenge's `offset.Y += delta`). The archive's two member statements for the
  point are such references and are its text for this loop.
- An operand of a row sum that comes out of an inline of its own with control flow is evaluated first and
  subtracted first; the same value as an if/else local of the function is a leaf and is ordered after the globals;
  as a conditional expression it is moved below a later test. SidebarClass::AI 0x67DC90 has all three signs
  (the side's extra subtracted before StripTop, the flag worked out before Scroll's TopIndex test) and is exact
  only with such a helper, which no reference has (held). The term order written in the source sum moves nothing.
- A `default: return(0);` inside an inner switch keeps that switch's own epilogue; `break` shares the outer one
  (eight instructions in MPlayer_Host_Dialog_Proc). A value pushed from a global where a draft passes a constant, or a
  flag passed in cl to a function a draft calls through its no-argument wrapper, are read off the call sites
  before any register work.

## A twin's helper forms come with its function text; every text of a unit carrying one source line is one function body; a count window can come back with evidenced forms (found in the rebuild (lane F37, high))

Found in the rebuild (lane F37, high), in planmgr:

- ra2-decomp's new planning matches name the helper forms they rest on ("real forms"). The node search takes the
  coordinate before the id (`Planning_Find_Node(int house, Coord coord, int id)`, by-value `Coord`, `Lead_At(coord)`,
  `Get_Id()`): the same register convention, another argument evaluation order at every caller, and small enough to
  be expanded where the image expands it. The tree's `CoordStruct` form with its `Coord(coord)` copy was too large for
  that, which is why main needed an inline copy of the search. When a twin text lands in a later commit, read the
  commit's other hunks first: the helper changes are the content.
- With the twin's search, `Lead_At` (`Coord c; c = Lead_Coord(); return c == coord;`) and `Planning_Remove_Node`
  (`next->Rebuild()`, `Member_Owner`), Planning_Update 0x614010, parked as "exact form, count-sensitive" since lane
  F27, is exact again (countsens.py took the guard off). The window moved with the search or Remove_Node form, not with
  `Lead_At` alone and not with the prototype that moved. Evidenced forms are not picked for a window, but each one that
  lands is a reason to run countsens.py on the unit.
- Planning_Execute 0x614BA0 went from 516 to 272 bytes in the twin's whole text and is exact in two diagnostic states:
  (a) the selected node stored directly plus one to six empty inline sites anywhere between `Commit_Plans` and the
  delete arm's search (after the search or in the last arm they do not help); (b) the text as it stands with
  ra2-decomp's `Member_Owner` (`return member->Get_Owner();`). Form (b) costs Planning_Add_Order and
  Planning_Connect_Selection (their last decided site expands where the image calls it), so the family's budget is
  still one or two pending sites short somewhere the three functions share; `Member_Owner` with a named local is the
  heavier form the other rows need.
- Every `StringTable::LoadString` in the unit's code (15 functions, 20 sites) pushes the same file and line
  (PlanMgr.cpp, 3231). `__LINE__` is the line of one function body, so all of them are expansions of one function,
  Planning_Message 0x616FB0, and ra2-decomp's `LoadString` written in place inside its refusal helper cannot be the
  author's text even though it compiles to the same out-of-line bytes. As a budget form it differs: in place the
  message body is charged to the root (Planning_Add_Order's twin text is then exact with the tree's `Member_Owner`,
  and Planning_Update loses its third refused site), nested it is charged to the helper's share. A line number shared
  by several call sites is direct evidence of the nesting; check it before adopting an in-place form from a reference.
- Tool notes: build/r/f37/tryall.py compares every row of a unit for a set of substituted bodies and reports the rows
  that change; pair2.py pairs the unit's functions with the twin's by size sequence and lists the pairs whose
  statement skeletons differ (75 of 214 in planmgr; most are names and literals, a dozen are real form differences:
  Member_Owner, Order_Kind, Event_Result, Refuse_Order by reference, Selection_Node_State, the draw helpers).
## A function the image expands and still emits is an ordinary one under the size limit, and the limit counts its own text: scalars against array elements, wrappers against written-out calls (found in the rebuild (lane F38, high))

Found in the rebuild (lane F38, high). The lane asked when VC6 SP3 both expands a function at a site and emits its
body, for the rows where ours either calls it or expands it and loses the row (lab units under the project flags,
build/r/f38/emit.py, emit2.py, cap.py, cap2.py, cap3.py).

- Expanded and emitted: (a) an ordinary external function, member or free, under the size limit of a function not
  declared inline; (b) an `inline` function any declaration of which carries `extern` (`extern void f(int);` then
  `inline void f(int) {...}`, or `extern inline`): no size limit, body emitted at its place; (c) an inline whose address
  is taken; (d) `__declspec(dllexport)`; (e) an inline with a refused site. Expanded and dropped: a prototype without
  `extern` followed by an inline definition, `inline` in the class with a plain definition, a call ahead of the inline
  definition, a static member, a friend, `extern "C"`, a namespace. A `static` function with one call site is expanded
  whatever its size and dropped; with two sites it is held to the limit. Nothing else moves the limit: /G5 or /G6, /GX,
  /GR, /Zi, /Oa, /Ow, /Op, /Oy-, /Gy, `#pragma auto_inline(on)`, `#pragma optimize`.
- So (b) is the only form that lifts the limit and keeps the body, and no reference has it for any row here: it stays
  a variation. The rows are (a): the function's text was heavier than the original's.
- The limit is measured on the function's own text before anything in it is expanded: four calls of an inline of eight
  stores cost what four calls cost. With a constant store to a global array element as 6 units (26 fit, 27 do not,
  about 170 units): a call statement with no argument 4, one argument 7, two 9.5, three 12.5; `if (f(x)) { f(x); }`
  23; `D[i] = S;` 7 for a scalar global S, 8 for a const scalar, 10 for an array element with a constant index, a
  dereferenced array or a struct member. Casts cost nothing. So the levers are, in this order: a twin's one-call wrapper where
  the text has the three-argument call written out; a scalar where the text reads `Table[0]`; const.
- Default_Dialog_Proc 0x5FFB00 (1,482 B, exact): Show_Dialog 0x5FF7E0 was over the limit by the three
  `EnumChildWindows(dialog, proc, 0)` calls and the two reads `ScreenWidths[0]`, `ScreenHeights[0]`. ra2-decomp's
  UI::RegisterWindow has `FUN_0060AF40(window)` style wrappers (in this tree Assign_All_Control_Sounds,
  Assign_Button_Kinds, Init_Control_Animations, each with its own row) and two scalars; with exactly those it expands
  at both sites and keeps its row. One unit decides: const scalars leave it a call. With the function in, the twin's
  case order and the twin's lookup wrappers gave every decision: the tested `Get_Data` at WM_PAINT is a charged site,
  which leaves the pending slide's lookup a call; the twin's `Find_Data` (this tree's Get_Record) is under the free
  limit of 40 where Control_Record is 42, so it expands in the second copy's Set_Dialog_Kind. When a twin uses two
  lookup wrappers, which one stands at which site is part of its text.
- A value fetched by an inline wrapper is a plain copy and may stay in a callee-saved register across calls; the same
  record fetched through `getPointer(key, &record)` in the function itself is an escaped local and is reloaded after
  every call. The image's expanded Slide_Pending_Dialog keeps the record in edi: the wrapper form, although both give
  the same bytes in its own row.
- StripClass::Recalc 0x6802D0 stays parked. Update_Column_Availability 0x67CA50 measures 196 to 198 units against
  about 170. Ruled out with its own row kept: First_Used_Column() in it (72 units, charged, and no loop is under the
  free limit), a one-line Get_Doubled_Row_Count (free: the member's own row expands two calls more), early returns,
  no braces, one loop variable, the shutter shape as a scalar with or without ra2-decomp's `((short *)shape)[3]`
  (6 units of the 25 or so; TibSun has four separate shape statics where this tree has one SidebarShapes array).
  Forced in (inline, probe only) Recalc is 22 instruction lines off, so the member's missing form is still unknown.


## A twin draft is measured with every statement of the twin back in; a statement form can cross the free inline size; functions the image never calls must each have a use (found in the rebuild (lane F39, high))

Found in the rebuild (lane F39, high), in planmgr:

- Planning_Draw_Techno 0x6182F0 (2,230 B) had been parked for three lanes as "the twin's text less its separate
  source point". With ra2-decomp's Planning_Draw_Dot (both Rects initialised: 604 to 440 bytes) and the dropped
  statements back (`Point2D source; source.X = center.X; source.Y = center.Y;`, `source = action;`, the last block
  drawing from `source`) it is exact on the first compile. The two decisions that were left (a conversion nested in
  Lead_Pixel refused, Get_Event_For expanded) were the root's budget: a root this large has B = 2S, so every
  statement of the root's own text is two units of budget, and a named `EventClass` copy in the last block (probe)
  moved the same two decisions. When a draft is "the twin's text less X", put X back before reading its budget, and
  read a nested refusal in a large root as root text missing, not as a site count.
- The held variation for the same row (the guard frame test written in place) would have left Planning_Guard_Frame
  0x61A290 without a single use. A function of the unit that the image never calls (lane tool build/r/f39/uncalled.py:
  no rel32 call or jump and no data pointer to it) exists only as expansions, so each one needs a use in the source,
  and a form that removes the last use is ruled out by the image. The same list names real helpers a draft may be
  missing: Planning_Add_To_Nodes 0x615B60 has no call in our source or in the twin's.
- A statement form that compiles to the same bytes can cross the 40-unit free size. Planning_Recount 0x616D00 with
  `PlanningUnitCounts[house]++;` is free; with `PlanningUnitCounts[house] = PlanningUnitCounts[house] + 1;` (also
  with a named value, or under `bool valid = ...; if (valid)`) it measures 48 and is charged. That one charge is
  what ra2-decomp's whole Planning_Add_Order text needs here (Last_Node is then called, as in the image), with the
  twin's by-reference Planning_Order_Kind, Planning_Event_Result and Planning_Refuse_Order: every row of the unit
  exact, Planning_Update included. Held on variation_candidates.csv (no reference has the form for this function; its
  only effect is the budget), with a ready patch; it would replace main's three coined helpers in that function.
  Found by adding two scalar stores to each helper the root expands (build/r/f39/heavy.py) and reading the root's
  call list against the image's (cs.sh): the one helper whose extra weight gives the image's list is the one sitting
  just under the free size.
- Sizes measured in the unit itself (build/r/f39/size.py: k charged code-free pads, then the call; pad
  `inline void Pad(int x) {if (x) {n array stores, m scalar stores}}` measures 6n + 4m + 23, free up to 40; root
  budget 1000): Member_Owner 48 with its named owner local, 44 in ra2-decomp's `return member->Get_Owner();`,
  Last_Node 61, Node_At 141. Calibrate the pads first by counting how many of each size a root accepts; assumed
  sizes were off by one unit per pad and hid a 22-unit error.
- Planning_Execute 0x614BA0 (272 B) read against the image call by call: the first search copy expands Lead_At and
  calls Member_Owner, the second calls Lead_At and expands Member_Owner, the root expands its own Member_Owner and
  calls Node_At. Ours differs only inside the second copy: its nested Member_Owner (48) is refused, and the 48 units
  left over let Node_At in. The nested share is (R - s)//N, N the sites from the search to the end of the root, and
  it is exact with one site fewer after the search and the sites before it unchanged (probe: the selected node stored
  directly plus one empty site ahead of the delete arm). Lighter text ahead of the search (6 to 12 units) does not
  move it. With the 44-unit Member_Owner the share fits here, but the same form expands the search's Member_Owner in
  Planning_Add_Order, where the image calls it, in main's text and in the twin's alike.
- A twin text that is exact for its own row can still cost a caller: Planning_Close_Loop in ra2-decomp's text
  (Set_Loop, the unselect loop written out) is exact and small enough to be expanded in Planning_Path_Add, where the
  image calls it (353 bytes). Test a helper's twin text against every row that reaches it, not its own row.


## A written-out flag block in a twin is a plain function of the unit expanded; two missing sites can be a reference's accessors; read "N empty sites" rows as sizes first (found in the rebuild (lane F41, high))

Found in the rebuild (lane F41, high). The lane re-read the "N more empty inline sites" rows with the calibrated size model
(lane tools in build/r/f41: v.py applies named edit sets to any unit, header edits included and restored, and prints the
call list against the image's with a frame-insensitive diff; callers.py lists the image's call sites of an address by row;
fmap.py lists a listing's frame objects with reference counts).

- BuildingClass::Do_MISSION_GUARD 0x445620 (788 B, exact). The root is over the 1000 floor, so its own text sets the budget
  (B = 2S): cutting about 28 units of root text, before or after the decision, refused TPoint3D<int>::Length as the image
  does, where earlier lanes had read "one to five empty sites after Distance_To". The twin's block
  `bool idle = false; if (A && B) idle = true; else if (C) idle = true; if (idle)` is the expansion of
  BuildingClass::Fetch_Super_Weapon 0x452800, a plain function of the unit under the auto-inline size, and the TibSun
  archive has the call at that point (`Fetch_Super_Weapon() == SUPER_NONE`): the root's text is lighter and the helper is a
  charged site ahead of the decision. A flag set in two arms and tested once is how a decompiled twin shows an expanded
  bool or enum function; find the function by listing the small image functions that call the same callee with the same
  test (callers.py), then look for the archive's call. A plain function defined later in the file is expanded like one
  defined before.
- Two coined forms were exact for the same row before the evidenced one was found (an inline one-argument wrapper over
  `QueueMission(mission, false)`, an inline helper holding the test). Exact under a probe is not evidence of the form: at
  every false site of building.cpp the wrapper flips three exact rows.
- UnitClass::Tunnel_AI 0x6FAA30 and InfantryClass::Tunnel_AI 0x5025C0: the two sites lane F35 counted are ra2-decomp's tube
  accessors (`Cell Get_Exit() const`, `int Get_Count() const`, declared in its tube.h, out of line in Yuri's Revenge, no
  copy in RA2's image, so inline here). ra2-decomp's hover statement
  `(Map.Get_Height_GL(tube->Get_Exit()) - ...) / tube->Get_Count()` gives the image's copied cells, the refused Length,
  every instruction and the frame size in one statement, where the archive's block with a reused `tube_cell` gave the
  instructions only with probe sites. By-value accessors make the cell temporaries share the height step's slot;
  reference-returning ones leave the frame 8 bytes short. Casts such as `(Cell)tunnel->Exit` and `Cell(tube->Exit)` in an
  exact row are the trace of a by-value accessor: look in the references' headers for a declared member before reading
  the sites as unknown. What is left in both rows is slot sharing among 12-byte objects (see the log rows).
- In a root over the floor an empty probe site is not neutral: each call statement adds 4 units of text, 8 of budget. Six
  probe sites after `speed` in the infantry row raised the budget and expanded Move_Coord's constructors; the same six at
  the end of the root gave the image. Place count probes where they do not sit ahead of the decisions they should starve,
  and read a count that works only at the end as "sites late or less text", not as a number of sites.
- A missing spend is told from a missing site with graded pads in the first initialiser or statement: the ScenarioClass
  NoInit constructor 0x65B780 is exact with any charged pad of 41 to 251 there and unchanged by free pads of 23 to 35, so
  it lacks a spend, not a site. Weighting each helper by one and two scalar stores (4 and 8 units) finds the helper just
  under the free 40: CDTimerClass's NoInit constructor is 33 to 36, and six of them charged are the image's calls. The
  Yuri's Revenge twin gets the same spend from two class arrays RA2 does not have, so a twin that matches there can still
  be one spend short here: compare the member lists before the text.
- A plain member the image never calls (no rel32 call or jump) and still emits was expanded at every use. For
  SidebarClass::First_Used_Column 0x681980 (70 units, charged) and Update_Column_Availability 0x67CA50 (198 against about
  170) that leaves a contradiction the size model does not resolve with any reference form: the standalone member has no
  room for a 70-unit charge and Recalc needs the member 26 units lighter. rebuild/tools/il_lab.py measures a plain member
  when the scratch copy declares it inline (build/r/f41/sbvar.py).
- Three sites of one helper in a large root (netshare Scenario_DlgProc): with a = sites between the first two, b between
  the last two, the image's "middle refused, outer two expanded" needs spends between S2 and S3 below T times b and room at
  S1, which pads and count probes at three places each confirm (a pad between S1 and S2 refuses S3 first; sites anywhere
  between S2 and S3 behave alike). Write the inequalities before sweeping counts.

## A held variation row closes when the twin matches; a register pair one reference apart; a charged comparison refused by sites between; home slots that follow reload order (found in the rebuild (lane F40, high))

Found in the rebuild (lane F40, high):

- When a twin matches a function that sits on variation_candidates.csv, read its text for every held form before
  anything else. ra2-decomp's Drive While_Moving (961b13a) has all three forms held since lane F2 session 2 word for
  word (the train test with the unit in a local, `&Map[Coord(coord)]`, the arrival test through a `Cell` local): drive
  0x4A1000 and, with the sibling's forms and the twin's `target` local, ship 0x676F60 are exact (11,456 B). A sibling's
  private constants (`_ship_sinking`) bind by `check --learn` once the row differs only at them.
- netdlg2 MPlayer_Host_Dialog_Proc 0x5BEFE0 (61 B): the exchange of message and lparam is lparam against the tool
  tip's `pt.x`, one reference apart. One more real reference to lparam below the top call, or one fewer to `pt.x`,
  gives the image's registers; the set-up case's zero register is not what decides (with no zero register the pair
  stays, and dropping lparam at the set-up call moves the zero register instead). Extra tests of message at the top
  change the prologue, which is why "more reads" seemed to do nothing. No reference has a code-free reference there.
- fly Nearing_Target 0x4BE720: a comparison under the free limit is never refused, whatever the sites after it;
  ra2-decomp's `abs(As_Int()) >= abs(rvalue.As_Int())` makes DirType::operator>= a charged site, and then four empty
  sites between the strafe test and the turn statement give the image's whole call list and every instruction from
  there to the end. Sites after the later direction, or spend before both, flip the later (larger) direction first:
  to refuse an early small site and keep a later large one, the missing sites lie between the two. A heavier body of
  the small callee does not do it.
- map Zone_Reset 0x54EBD0 (1,165 -> 12 B in the twin's text matched the same night): what is left is two home slots
  and the order of their two reloads after an inner loop (this and zone_degree). The slots follow the reload order,
  and neither follows reference counts (three more references to one of them, inside or outside loops, change
  nothing). Read such a pair as an order of eviction in the inner loop, not as a frame sort.

## A coordinate stored again after a decrement is a cell difference; where the shared return sits tells which block is last; sites after a nested call are read at each place (found in the rebuild (lane F42, high))

Found in the rebuild (lane F42, high); nothing exact, one draft moved:

- map Can_Repair_Bridge 0x569320 (1,385 -> 1,332 B in the tree; 15 B with six probe sites). A walk that steps back
  and then stores the other coordinate unchanged (`dec word [X]` then `mov [Y], cx`) is `walk -= Cell(1, 0)`:
  TPoint2D's operator-= subtracts both members and the zero keeps its store. `walk.X--` has no second store and
  `walk += Cell(-1, 0)` folds it away. The walks forward are plain `scan.X++`. When a loop step of the archive leaves
  one extra store, try the compound operator with a constant cell before any other form.
- Both terms of a difference computed before either subtraction (`idiv`, save the remainder, `idiv`, then two `sub`)
  are the arguments of one `Cell(a, b)` handed to operator-, not the archive's two-argument constructor of the
  differences; a divisor that stays in a callee-saved register across both divisions is read through a kept pointer
  (`type->Width` twice), not a named `int width`.
- The shared `return(true)` epilogue is emitted at the last return of its kind in source order. The archive's
  `if (found) {..} else if (cellptr != NULL) {..}` and a switch on the flag give the same block layout, but the
  if/else puts the epilogue after the last walk and the image has it after the bridge walk: the bridge block is
  last in the source. Read the epilogue's place before choosing between two orders with the same layout.
- A nested call the image refuses at both of two sites (Adjacent_Cell's operator+ 0x42ADD0, cross-jumped into one
  call) answers to inline sites after it: four give one site, six or more both, in either block order. Probe the
  count at the end of the function first; a single-call static or inline helper around a whole block is over the
  size cap and is called, so it cannot stand for the missing sites.
- fly Nearing_Target 0x4BE720: with the As_Int comparison, the four sites count only between the
  Is_Complete_Turn site and the second direction. A probe placed ahead of the `if` that holds the comparison does
  nothing; one after the statement that holds the later direction refuses that direction. Map each probe position
  before reading a count: "between the two" here is three statements wide.
- netdlg2 MPlayer_Host_Dialog_Proc 0x5BEFE0: the register pair of message and lparam also turns with the order of
  two statements in one case (`pt.y -= rect.top` before `pt.x -= rect.left`), with the rest of that case then
  wrong. A pair that is one reference apart can be moved by statement order far from the pair's first use; test
  the orders of the tied variable's own statements before looking for a missing reference.
- A near twin compiled whole can be byte-neutral in every form (wonline Negotiate_Scenario_Transfer 0x750330: ten
  forms, the same two loads): then the tie is not in the function's text and the row waits for a header or a
  count reading, not for more statement forms.

## Slot sharing left over is statement scope: a statement temporary against a named local, if/else against an early return; read a twin's attempt log as well as its source (found in the rebuild (lane F43, high))

Found in the rebuild (lane F43, high). Lane tools in build/r/f43: tmap.py lists each frame symbol of an /FAs listing with the
source lines that use it; frame.py (lane F35's) maps the image's slots onto those names when the instructions are equal.

- UnitClass::Tunnel_AI 0x6FAA30 (1,730 B, exact) was 222 bytes of slot sharing with every instruction right. Reading the
  two maps side by side named both causes. (1) The image keeps `coord` in a slot it shares with temporaries and puts the two
  Cell_Coord results into the 8-byte slots. A named function-level `coord` whose address reaches a call (`Map[coord]`) is
  live over its block and shares with nothing; the same value as a temporary of the statement
  (`Map[Adjacent_Cell(LastTubeCoord, tube_dir)].Cell_Coord() - ...`) is live only there, and then the two Cell_Coord
  temporaries conflict with it and fall to the 8-byte slots. The instructions do not change. (2) An object of a later
  arm sharing with the wrong member of an earlier pair (the occupier vector with the else arm's new_coord where the image
  has the first arm's) and a late local one slot off came from an early `return;` out of the first arm of what the archive
  writes as if/else. With the same code bytes, `if (a) {...; return;} rest` and `if (a) {...} else {rest}` give different
  liveness to everything after. When only slots are left, compare the block structure with the archive's before
  simulating the placement order.
- What did not give it: named or reference-bound locals for the two cell coordinates (copies appear), a block around the
  statements (the frame shrinks), the local declared in the inner block (the empty constructor site moves and a nested
  constructor call expands).
- ra2-decomp's data/attempts.csv describes banked forms that are not in its source yet ("held for a ruling", branch names,
  "matches only with ..."). Two of the lane's forms came from such rows (the adjacent cell as a statement temporary, the
  inner-block reading of the tunnel mouths). Read the rows of the target's twin address after every pull; a described form
  is a hypothesis to compile, cited by the row's date.
- A declaration the archive has whose one use a later edit folded into another statement still counts as an inline site
  (an empty constructor). Without the archive's `Coord coord;` the first distance's TPoint3D constructor expands. It landed
  flagged, cited to the archive's line.
- DriveLocomotionClass::Draw_Matrix 0x4A0050 and the ship's twin: a named Matrix3D built from a call result shares a frame
  slot with other temporaries, the same value as a plain temporary of the product does not (frame 0x1c4 against the image's
  0x224). What is left is the order in which five expansions of one accessor chain get budget: the image fills the first
  chain of each Get_Slope_Matrix expansion before the second, ours the second first at every root size (pads of 1 to 32
  stores step through i c c c i, i c c i i, i c i i i, all). A sweep that never passes through the image's pattern says
  the two chains' relative cost is wrong, not the root's budget.
- Planning_Execute 0x614BA0: three decisions each bound one site count (after Commit_Plans not lower, after the expanded
  Planning_Path_Add not higher, after the second search one lower), read with a single empty site at five places with and
  without one site removed. A root under the 1000 floor does not answer to text pads at all; try 1 to 16 dead stores first
  to know which kind of root it is.

## A sweep for unit functions written out by hand: what the image shows, what it does not decide; a member read named before a call (found in the rebuild (lane F44, high))

Found in the rebuild (lane F44, high). The lane swept every parked row for blocks that are a small function of the unit
expanded (lane F41's Fetch_Super_Weapon case), with a detector instead of reading drafts one by one (scratch,
build/r/f44/sweep.py: the operand sequence of each unit function of 12 to 220 bytes, searched in order inside each parked
row's image body; sites found plus direct calls against the times the draft names the function).

- The detector finds real cases, and most are byte-neutral. A twin's or main's hand-written copy of a helper compiles to
  the helper's expansion when its statements are the helper's: Request_All_User_Pings twice in
  Wonline_Game_Options_Dialog_Proc, Clear_Cell_Data_Spreads in Create_Urban_Area, Exit_New_Object in Exit_Object,
  Is_Real_Player_Entry in Set_Slot_Names. The call pays only when the row's residue is a size or budget decision (Do_MISSION_GUARD);
  when the residue is a register or operand-order tie the call form is the same bytes or one tie further away.
- Hits of two or three operands are false more often than not: sibling accessors share a lookup prefix, and a sibling
  function shares its prologue. Read a hit only when the function has four or more operands in it or when the tree has no
  other use of it.
- After an expanded void helper the statement that follows decides where its early exits land. In the dialog procedure the
  image sends the helper's two early exits to the shared `return 0` block and gives the loop's fall-through its own copy:
  that is `Helper(); goto shared;` at both sites; `return 0;` or `break;` at either site merges the copies differently
  and shortens one conditional jump by four bytes.
- An operand-order tie can answer to which named objects the root has. Replacing the two hand-written ping loops by the call
  removed ten locals from the root and flipped `lea esi, [eax + ecx]` to `[ecx + eax]` in an unrelated g_UserList.get
  earlier in the function; one to eight unused locals moved nothing. The Session.Players and vector Add ties
  (Negotiate_Scenario_Transfer, OnUserList, Apply_Endpoint_Map, dropship) may be of this kind: look for a block in the
  root that is a helper expanded, or a helper call that the original wrote out, before trying statement forms at the site.
- A member read named before a call exchanges two callee-saved registers. gdlgsupp Fill_Color_Combo 0x4D2080 was 34 bytes
  off for four lanes with the entry pointer and the item index in each other's register; `wchar_t const * name =
  ColorEntries[i].Name; index = SendMessage(item, 0x4C2, 0, (LPARAM)name);` is exact. The unit's exact sibling
  Fill_Side_Combo has that form for the same step. When a twin has a literal where RA2 reads a member, RA2's statement has
  no reference text: take the form of the nearest exact sibling in the same file first.
- A function the image never references and the tree never uses is not evidence by itself: the image keeps hundreds of
  unreferenced functions (the link had no unreferenced-function removal), so "needs a use" (lane F39) holds only inside a
  unit whose other helpers are all accounted for.
- voxel Init_Voxel_Matrices 0x718060: the same exchange (offset and pointer in each other's register) goes away with the
  archive's two references in the light vector loop, leaving one read through the pointer where the image indexes the
  array. Before trying statement forms on an esi/edi or ebx/ebp exchange in a loop, diff the loop against the archive for
  references and named member reads that the draft wrote as indexed expressions.

## An expanded helper's parameters can decide an operand-order tie; a zero register against a second constant; a loop offset that starts at zero (found in the rebuild (lane F45, high))

Found in the rebuild (lane F45, high); nothing exact, two causes found:

- wonline Negotiate_Scenario_Transfer 0x750330: bisect an operand-order tie by deleting blocks before trying forms. Deleting
  the guest branch or the host tail whole gave the image's `[esi + eax + 4]`; no single statement of either did; writing the
  expanded Set_Connection_Status(i, 0) out by hand in the same loop did, alone. The two parameter temporaries of a call
  expanded inside the loop are enough to turn the base and index of an unrelated load there. No reference writes the helper
  out, so the form is held; when a tie sits in a loop that also holds an expanded helper, test the helper written out first
  to learn whether the tie is the loop's temporaries, then look for evidenced ways to the same count.
- netshare Send_Map_Preview 0x5C7EF0: `mov ebx, 455` in the middle of a function and `xor ebx, ebx` only near the end is two
  constants competing for one free register, decided by uses. A form that seems to fix a block's layout (`== true` on a bool
  call) may only be removing one use of 0: check the image's own compare (test al, al) before reading the form as the
  author's. The row is one use of 0 over or one of 455 short ahead of the last block.
- voxel Init_Voxel_Matrices 0x718060: a loop offset that starts at 0 shares the register of a zero pushed before the loop
  (`xor edi, edi` ahead of four `Set(0, 0, 0, 1)` calls, then `mov [i], edi`). The offset and pointer exchange is therefore
  set where that zero is allocated, ahead of the loop; 96 forms of the loop body leave it.
- A sweep of small statement forms through v.py costs about 2.5 seconds a form: write the product of the axes as edit sets
  and read the distinct scores first (build/r/f45/vxsweep.py).

## A forwarding overload is one more nesting level at every site; two exchanged home slots follow the order of first definition and a member read once; second names of one object hide as unbound sites (found in the rebuild (lane F47, high))

Found in the rebuild (lane F47, high); one header form and one row landed:

- dsurface.h `Build_Hicolor_Pixel(RGBClass const &)` forwarding to the three-value overload (ra2-decomp 10faa4d)
  changes the expansions where three globals are packed in one function (ownrdraw Owner_Button_Proc 0x5F0320: 1,968
  bytes with the open-coded shifts) and leaves most sites as they were (18 sites in exact rows, 17 unchanged). What
  it costs is a nesting level: techno Draw_Shaded_Line 0x6D0DC0 lost Point2D::operator- to a call inside its
  line-end helper, and a guarded draft (ldprgmgr Draw) lost 218 bytes of expansions at two sites inside loops. Both
  answers were reference text: the twin's own shorter helper (`return(Rect(point - Point2D(2, 2), 3, 3));`, no named
  offset) and the three-value call written with the accessors, as the twin writes it elsewhere. When a header form
  from a twin costs a row, read the twin's text of that row before anything else: it was matched under that header.
- The forward does not settle the channel order everywhere. sidebar StripClass::Draw_It 0x67F800 keeps its 6 bytes
  under both forms, and 94 plain forms of the statement give four different orders of the three channel reads: the
  order is the function's tie, read after the header is right, not through it.
- Two pointers in each other's home slot with every instruction equal (convert and shape at [esp+0x28] and
  [esp+0x40], both kept in registers and stored at each definition because an expansion between takes the registers):
  the slots follow the order in which the block's values are first defined, not the order of the declarations.
  Declaring a third local first without a value changes nothing; defining it first exchanges the slots and moves
  its store. Dead locals, pass-through locals of an outer value and declarations in the enclosing scope do not move
  it. A member the block tests three times, read once into a local at the top of the block, does (`int kind =
  data->ButtonKind;`), and only inside the block: one more definition ahead of the pair. It is a looked-up local with
  no reference text, so it lands flagged.
- Unbound sites in a draft whose names nobody else uses are worth a look before binding: the draft's drawer
  functions and four colour and shape globals were second names of objects txtlabel2.cpp defines under other names
  (same addresses in symbols.csv from another unit's rows). --learn would have bound both names to one address. Check
  each inferred address against symbols.csv and use the definition's name.
- A count-sensitive row later in the unit (Trackbar_Proc 0x5FB270) went off and came back while the opened function's
  prototypes changed. Check the unit's whole row list after the last text change, not after the row turns exact.

## A twin's member can be the text the tree already has; an operand order that differs between two expansions of one member in one function is a count of assignments, the unit's other functions included (found in the rebuild (lane F48, high))

Found in the rebuild (lane F48, high); one name landed, no row:

- Read a twin's commit against the tree before pricing it. ra2-decomp d27b937 put the sidebar's row counts behind
  the TibSun members; its Max_Visible (the side read, an if/else local, one sum) was already the tree's
  Get_Row_Count 0x6820A0, so what the commit gave was the name. Its body for the doubled count (the whole chain
  again, `/ 50 * 2`) is a Yuri's Revenge difference: RA2's Add 0x67C530 expands the doubled member and calls
  0x6820A0 inside it, so RA2's calls Max_Visible. A member the image calls from inside another member's
  expansion fixes the nesting of the outer one.
- One sum, two orders in one function. SidebarClass::Activate 0x67E210 expands the row sum three times; the if
  arm's two copies subtract StripTop first, the else arm's copy subtracts the side's extra first and keeps StripTop
  in a scratch register. No form of the member can do that, and none did: term orders, a nested if-and-return
  helper, the flag in a local, the twin's written-out loops with `Max_Visible() * 2` all leave the same three
  instructions. A conditional-expression inline gives the order with other registers. When copies of one
  expansion disagree inside one function, stop varying the helper.
- The ruler that moved it is a dead initialised local: `int p = 0;`, k of them at the top of the function.
  Activate is exact for k = 8..12, or with 3..6 of them inside Max_Visible (three expansions). Uninitialised
  declarations count nothing, nor do forward declarations ahead of the function, nor lane F32's dead reads of
  distinct static addresses, nor an inline's parameters (`Region.Set(x, y, w, h)` for four member stores); a named
  local with an initialiser counts one (`int tab_x = ...; Set_Position(tab_x, ...)`), and so does each such local
  of every member the function expands. So a twin's written-out block and the call it stands for differ by the
  callee's locals: the written-out if arm moved Activate's window up by two.
- The count is not the function's alone. Reposition_Sidebar 0x6819A0 with the twin's whole text (its named
  locals, `Max_Visible()` for the rows) has every instruction and three operand orders left; it is exact with 5,
  6, 10 or 11 dead locals alone, and with none when Activate's guard is open and Max_Visible holds three. The
  count-sensitive SelectClass::Action 0x6809F0 is exact with no guard open, off with AI's alone, exact with AI's
  and Activate's, off with Activate's and Reposition_Sidebar's, exact with all nine. A window measured on a unit
  with guards closed is a window of that state; measure such rows with every guarded draft of the unit compiled
  (lane tool build/r/f48/v.py takes several guards joined with `+`).
- A twin's named locals are part of its text for this measure: they are what its author needed for the same ties
  in Yuri's Revenge. Take them all before scanning, then scan to see how far the twin's count is from RA2's
  (Reposition_Sidebar: four short). The scan is a diagnostic; the locals it would add are a count form and stay
  on variation_candidates.csv.
- A written-out head can be a member of the unit expanded, and the member's own text then has two readings.
  Reposition_Sidebar's first block is Recalc_Horizontal_Layout 0x67BA60 (ra2-decomp calls its layout member
  there). The call gives the image's head only when the member is written on SidebarRect.X, as the twin's layout
  text is; with the tree's `int x` form the expansion merges the two arms' last store and is 11 instructions
  longer, although both forms give the member's own row. The form that expands right is the evidenced one; here
  it turns Action (count-sensitive) with nothing gained yet, so it waits for the row it serves.
- Update_Column_Availability 0x67CA50 sits at the edge of its budget from the other side too: one assignment
  more in Max_Visible and its last Update_Build_Buttons calls the doubled count where the image expands it. With
  lanes F38 and F41's reading (the member is about 26 units over the plain limit for Recalc), the three members
  Max_Visible, the doubled count and Update_Column_Availability are one system: a form for any of them is to be
  measured on Add, Update_Column_Availability, Activate, AI, Reposition_Sidebar and Action together.
- SidebarClass::AI 0x67DC90 does not answer to the count (0 to 23 dead locals: 480 bytes or worse). Its
  paging-down block comes out right with a conditional-expression inline in Page and its up block does not (the
  flag sinks below the TopIndex test); lane F33's if-and-return helper remains the only exact form.

## A twin's inline wrapper lands where the twin uses it, not where it happens to help; a spilled local with a zero register is one reference short; a whole-function register exchange is one reference over (found in the rebuild (lane F49, high))

Found in the rebuild (lane F49, high); two rows and one header landed:

- narrow.h's `Narrow_Text` (ra2-decomp 61ba2ad) is an inline over the conversion function, so both names of an argument
  list are converted before the call. scenario Wait_For_Players_To_Load 0x65C520 was exact at the first compile with the
  twin's whole text (77 bytes after 45 forms without it), and the twin's two session functions keep their bytes with its
  forms. The wrapper also turns netshare Send_Map_Preview 0x5C7EF0 exact, by what it does to a register choice, at two
  lines where the twin's own matched text of that function calls the conversion directly: that is a helper overriding
  the twin at its own site, and it is held (owner ruling, variation kind C). Before using a twin's helper at another
  site, read the twin's text of that function first.
- A header from a twin that carries its own prototype of a function the tree already declares is adopted without the
  prototype (include the declaring header instead), and included only by the units that use it; count-sensitive rows in
  other units then cannot move (queue Print_CRCs stayed exact).
- techno Area_Modify 0x6C5270: a guard note that calls a row "the twin's own dead end" goes stale; the twin was matched
  ten days earlier with one reference local (`Rect const & bounds = Map.MapRect;`). Check the twin's manifest for the
  address before believing a guard.
- techno Laser_Zap 0x6C9DF0: `xor ebp, ebp` with a local kept in memory, where the image keeps the local in a register
  and has no zero register, is the local losing its register to later values. A second assignment of the local, or one
  compare with 0 fewer on a register candidate (the clamp test, the target's NULL test), gives the image's code; zeros
  pushed as arguments and a constructor's zero bytes do not count. Spellings that fold to the same tree (`a = p - q`
  against `a = p; a -= q`, `+=` on a known zero) do not add a reference.
- reinf Do_Chrono_Reinforcements 0x63A880: esi and edi exchanged for a whole function with every instruction equal is
  the rank of two values (the loop's object against the inner loop's cell pointer). Removing any one reference to the
  object turned every other instruction right; a do-while, a separate pointer for a later loop and reorderings that keep
  the references do not.
- xsurface Plot_Line 0x773F00: the archive's text is itself a reconstruction; where the image keeps a value in one stack
  slot and steps it there (start.X in the steep loop), the source read it once ahead of the branch, and main's old
  draft may already have that shape (155 -> 9 bytes).

## A twin's member call the draft wrote out is an inline site: diff the draft against the twin token by token before reading sites; a twin helper can be one level too deep for the sibling image (found in the rebuild (lane F50, high))

Found in the rebuild (lane F50, high); one row landed and one judgment flag cleared. Lane tools in build/r/f50: tdiff.py
prints a normalised text difference of a guarded draft against the twin's function; gsweep.py opens every guard alone and
scores it against its image bound or row.

- InfantryClass::Tunnel_AI 0x5025C0 (1,876 B, exact) had been read by three lanes as "about six empty inline sites missing
  late in the root" (the first distance's Length expanded where the image calls 0x41B780). The scratch that carried the
  twin's text differed from the twin in one token nobody had listed: the occupier loop's `object->RTTI == RTTI_INFANTRY`,
  which the twin writes `object->Is_Infantry()`. The member is an inline over Fetch_RTTI, two nested sites late in the
  root, and it is the whole cause (the Length call and a push order 0xC0 bytes earlier). When a row's residue is "N sites
  short" and a matched twin exists, diff the two texts mechanically (comments stripped, one statement a line) and look at
  every place the draft spells out what the twin calls: a property read against a member, a test against Is_/As_ helpers,
  a temporary against a named local. Renaming the twin's text into the tree's names is where such tokens get lost.
- UnitClass::Tunnel_AI 0x6FAA30: the flagged unused `Coord coord` (kept for its one inline site) is gone. An earlier lane
  had tried the twin's inner block for the tunnel mouths without it and was 1,300 bytes off; the twin's text has a second
  difference from the archive in the same function, the scatter coordinate as a named `Coord scatter_coord(0, 0, 0)`.
  Both together are exact; either alone is not. A twin form measured alone and found wanting is not measured: take every
  difference of the twin's function at once, then remove them one at a time.
- A twin's file-local helper does not always carry over. reinf Do_Reinforcements 0x639970: the image calls Coord's cell
  constructor 0x61EA80 at the paradrop's Unlimbo; Yuri's Revenge calls the TPoint3D base inside the expanded constructor,
  and the twin's `_Place_Reinforcement` helper reproduces exactly that here (0x41B630 called, the constructor expanded):
  one level deeper than Red Alert 2's image. The call set says which level a helper gives; when it names the callee's
  callee, the helper is the sibling's shape, not this image's.
- The same reading in the other direction does not have a twin answer: building Take_Damage 0x43EE70 needs fewer sites
  after its second distance (Red Alert 2's own run-away loop), techno Draw_Post_Render 0x6C2C40 more before its last
  (the talk bubble timer's operator int is a call in the image), and neither twin text differs there. Take_Damage's draft
  is back to one cause with the archive's `Cell(*offset++) + Get_Cell()` (the twin's order added four hunks).
- skirmish Skirmish_On_WM_COMMAND 0x6829F0: a unit function the image calls once and expands at three other places
  (Skirmish_Is_Computer, 64 B, defined after its caller) is the auto-inliner's choice, not a written-out copy. The one
  call sits in a block Yuri's Revenge has out of line as its own function; that function as a file-static here still
  expands the callee. The byte-sized store of the result (`test al, al`, `and esi, 0xFF` at the uses) reads as an
  `unsigned char` local of an int-returning call.
- palette Set_Scheme_Table_Theater 0x603750: two registers exchanged for a whole function with every instruction equal
  did not answer to eleven spellings of the pointer's reads (the global after the inline, a reference, a split
  declaration, an early return): references the optimiser folds do not change the rank. map Compute_Zone_Connections
  0x54FDA0: a call instruction reached from three places (a loop's first step and two continue paths) looks like a
  `for` header's step, but the header form and the archive's `for (;;)` with the step first compile to the same bytes;
  what differs is which of the cell pointer and the facing gets the register.
- The queue's "matched twin" for a row can be the other overload: Tactical::Draw_Tiles' matched Yuri's Revenge function
  is the Rect overload (exact in the tree); the cell overload has no reference text. Check the argument list before
  counting a twin.

## A declaration whose place emits nothing still ranks the register candidates: move each one-line declaration through its block before reading references; a store behind the copy it should precede is the first arm of an if/else (found in the rebuild (lane F51, high))

Found in the rebuild (lane F51, high); one row and one header landed. Lane tools in build/r/f51: mvsweep.py moves each
one-line declaration of a guarded draft to every other place of its own block and scores each compile; mk.py turns a
text file of variants into edit sets for v.py.

- techno Laser_Zap 0x6C9DF0 (560 B, exact). Lane F49 read the row as "one reference of zadjust short, or one compare with
  0 over" (the image keeps zadjust in edi and has no zero register) and 25 spellings of the references left it. The
  cause was a declaration two blocks earlier: the twin declares `RGBClass const * spread = &weapon->LaserOuterSpread;`
  beside the duration; the pointer is a folded address, so the line emits no instruction where it stands, and declared
  after the colour block (anywhere from there to `int zadjust = 0;`) the function is the image's. The compiler ranks
  equal register candidates by the order of their first definitions, and a definition that emits nothing can be moved
  without any other change to the code. A "one reference" diagnosis on a twin text is first answered by moving every
  declaration with an initialiser through its block (mvsweep.py: 11 compiles here), before any spelling of the
  references. Declarations without an initialiser do not count: 240 orders of them in Plot_Line changed no byte; what
  counts is the first assignment.
- xsurface Plot_Line 0x773F00: the same effect, `int y = start.Y;` read after the pitch test instead of ahead of dx
  (the load is shared with the straight parts, so the line emits nothing), is what gives the steep loop's registers
  once the pitch block is right. The pitch block itself: the image has `sub esi, ebp / mov eax, esi / mov [pitch], 1 /
  jns`, the store of 1 behind dy's copy. A store waiting to be placed is put between two dependent instructions
  (`mov ebx, edi / store / sub ebx, ecx`, `sub esi, ebp / store / mov eax, esi`): with `int pitch = 1;` anywhere ahead of
  the test the store lands before the copy, whatever the order of the other statements (about 900 orders). A store
  behind the copy was emitted after it: the first arm of an if/else that stores in both arms, which the compiler puts
  ahead of the branch (`if (c) { v = 1; .. } else { v = -1; .. }` gives `mov v, 1 / jcc / mov v, -1` when the arms hold
  more than the store and their tails merge; two bare stores become a setcc). Exact in scratch with `dy = abs(dy)` in
  both arms, a doubled statement no reference has: held as a variation.
- A row diagnosed by a diagnostic that adds an assignment is checked by reading the image's jump targets. Laser_Zap with
  no initialiser and `zadjust = 0;` on both zero paths is the image less its first `xor edi, edi`: the compiler sends
  both paths into the clamp's `xor`, and the image's three jumps land behind it. The listing tools print jumps as
  `jmp L`; decode the targets when a variant is "one instruction short".
- reinf Do_Chrono_Reinforcements 0x63A880: `tries++` written in both arms of the inner loop gives the image's esi and
  edi and loses its zero register: the image re-makes eax = 0 at the end of each arm because the source has one
  latch block (one `tries++` after the if/else) that the compiler copies into both arms later. A zero kept in eax
  across a loop header (`xor eax, eax` ahead of the loop and at each back edge, `push eax` on the exit path) is that
  shape; the register exchange is separate.
- face.h `DirType::operator>=` through As_Int() (ra2-decomp 081a238) changes no row of its 212 includers and is in the
  tree; fly's out-of-line copy 0x4BFB30 has one caller in the image (Nearing_Target), so it lands with that row, not
  before it. Inline sites inside the arguments of the Is_Complete_Turn call (a step built from two conversions and an
  operator) do not count as sites after it; DirType::Turn in its place (four sites after the comparison in its body)
  keeps its stores and is 1,520 bytes off.
- The same two sweeps over the other near drafts closed none (about 1,400 compiles over reinf, netshare Set_Slot_Names,
  planmgr Planning_Left_Press, sidebar Reposition_Sidebar, tactical Draw_Pixel_Effects, init Allocate_Surfaces and the
  first third of voxel): a moved declaration answers only where its place emits nothing, and most declarations in
  those functions load or store where they stand. netshare Set_Slot_Names 0x5C8DD0 (4 bytes) is the opposite case: the
  image's load order wants `open` declared ahead of `closed` and its registers want the other order (185 orders of the
  four entries, as locals or not: 2 bytes at best). A statement moved across a call can give a row's registers and
  still be wrong: reinf with `object->WarpingOut = true;` ahead of Move_To has the image's esi and edi and the store on
  the wrong side of the call.

## A soft flag is first checked against the newest twin and the archive under their own names; an operand-order tie can be settled by a conversion elsewhere in the twin's text; template instances are emitted in first-instantiation order (found in the rebuild (lane F52, high))

Found in the rebuild (lane F52, high); a hardening pass over the eleven soft judgment rows. Lane tools in build/r/f52:
hdiff.py compares every handler of a dispatcher with two references token by token, callers.py lists the direct calls
to an address, prov.py edits single manifest records in place.

- hover While_Moving 0x4FCBC0 rested on two coined helpers (the adjacent cell with the table entry first, the tube
  height step). The twin matched after the row landed. Its tube block alone gives the image's instructions with the
  two cell sums in the wrong operand order (same size, 3,057 bytes by position); the tie is settled by a statement
  thirty lines later, the twin's `Cell c = HeadToCoord;` (implicit conversion) where the tree had
  `HeadToCoord.As_Cell()`. Six other twin statements are byte-neutral. A coined helper that exists to give an operand
  order is the sign of a tie decided elsewhere: take the whole twin text before reading the order.
- A header flag that says "no reference has either form" is checked under the references' own names. OwnerDraw's
  colour masks are the archive's `ODRComponentMask`, `ODGComponentMask`, `ODBComponentMask` (code/ownrdraw.h:340),
  three scalars as the tree has them; the flag was written after a search for the tree's names.
- A member taken from an older game with its body from the archive is a joined form, and the note has to carry both
  measurements: ObjectClass::Direction(Coord const &) written out at infantry Start_Driver is 784 bytes off, and Red
  Alert's own body through the free `::Direction` is 741 bytes off (no operator== call). hover Process depends on the
  same member: the twin's file-local `Facing_To` is 1,897 bytes off there.
- hover Process 0x4FBFC0: two twin statements that are only exact together (`delta.Length()` for the planar distance
  and `Move_Point` for the step; the step alone is 1,897 bytes off). Try a near-matched twin's statements as a set.
- Template instances leave the compiler in the order of their first instantiation in the unit, inline-expanded uses
  included. rules has two byte-identical TGet_Class<AnimTypeClass> copies (ten callers, two callers); with the ten
  members non-const and the two const the object emits the const copy first, against the image. So the image
  excludes that assignment and leaves two: the tree's (the two non-const) and its mirror (every anim member but the
  two non-const). The rules object also emits TGet_Class<BuildingTypeClass const> ahead of
  TGet_TypeList<InfantryTypeClass const *> where the image has them the other way round (0x653E90, 0x654060): a
  first-instantiation order the whole-file build does not check, open for a later lane.
- Not closed, searched: taction's dispatcher (the three looked-up locals carry about 130 budget units no reference
  statement supplies; Waypoint_As_Coord in the LIGHT handlers is before BASE_BUILDING and refuses its As_Cell),
  uicmnds Select_All_Combatants (the twin's written-out loop leaves budget for Show_Player_Message, 98 bytes),
  techno Can_Deploy_Now, Evaluate_Object and ownrdraw Owner_Button_Proc (no new reference text).
- A count-sensitive row can come back through reference text instead of a count: wonline Encode_Game_Options
  0x73CCB0 (4 bytes, two frame homes exchanged since the globals.h scalars) is exact under the current headers with
  the twin's `wchar_t const * description = Session.Options.ScenarioDescription;` ahead of the Wstring, one more
  definition ahead of the homes. Before a count-sensitive row goes to the flex list, compile its twin's statements.

## A handler's calling convention decides the scheduling of its expanded calls; a callee the image calls late must still be small enough to be a site; twin text that rests on the sibling's own members (found in the rebuild (lane F54, high))

Found in the rebuild (lane F54, high). Lane tools in build/r/f54: v.py (edit sets against one row, call-list diff), yr.py
(call list or listing of a Yuri's Revenge function), tdiff.py (normalised text difference against the twin).

- planmgr Planning_Left_Press 0x617340 (818 B, exact): 17 bytes had stood since lane F29, argument scheduling in three
  expanded Planning_Refuse copies (`push 0` against `mov edx, 0x2000`) and one `mov al, 1`. No count moved them (1 to 48
  declarations ahead of the function included). The twin declares the handler `bool __fastcall (Point2D)`; the tree had
  `__stdcall` from mischa85's two-int name. With a struct by value both conventions push the same bytes and the caller's
  code is the same, so only the mangled name tells them apart, but the callee's expanded fastcall calls are scheduled
  differently. When a residue is scheduling inside expanded copies and nothing else, compare the declaration's tokens with
  the twin's (convention, by value or reference) before any count.
- A callee the image calls near the end of a root still has to be a site. planmgr Planning_Add_Order 0x614EC0 calls
  Planning_Copy_Members 0x6167F0 last. Main's text of that function is written out (the member constructed in place) and
  is exact for its own row, but it is too large to be an inline candidate, so the root has one site fewer and every
  nested share ahead of it is larger: the search's Member_Owner expanded where the image calls it. ra2-decomp's short
  text (`last->Member_Owner(i)`, `node->Add_Member(owner, &event)`) is exact for the row too and is a site. Two texts
  exact for a function's own bytes are not equal for its callers; when a root is "one site short" look at what its last
  calls are made of.
- With that, the planning family closes on twin text alone except one spend: `return member->Get_Owner();` in
  Member_Owner, Planning_Connect_Selection whole (its file-local Connect_Node_Target, the selected node stored directly),
  Planning_Copy_Members and Planning_Add_Order whole give Planning_Execute 0x614BA0 exact and leave Add_Order 472 bytes
  off (Last_Node expanded). Each piece measured alone had failed in earlier lanes; lane F50's rule (take every difference
  of the twin at once) holds across a unit's functions, not only inside one. The twin gets the last spend from the string
  lookup written in place in its refusal helper, which the shared line number rules out here; the held Recount form
  supplies it (variation_candidates.csv, with a ready patch: planmgr 331/331). Not landed: the owner keeps the status quo
  while the interim state would lose bytes.
- Compare the sibling's image before trusting its text for a budget row. netshare Scenario_DlgProc 0x5C69E0: Yuri's
  Revenge expands the vector constructor in all three copies of the list helper; Red Alert 2 calls it in the middle copy
  (0x5CD770) and expands Clear there. The twin's text reproduces its own image, which is ours today, so it cannot give
  the middle copy. The root is over the 1000 floor (two dead stores at its head change the last copy's calls), and
  Yuri's Revenge's added selection test is root text: the two images differ by budget, not by statements.
- scenario ScenarioClass(NoInitClass) 0x65B780: the two images are the same shape (three vector constructor calls). The
  twin's class has two Yuri's Revenge members with empty inline constructors ahead of the lists (`Point2D
  StartingPoints[8]`, `Cell HouseHomeCells[8]`); Red Alert 2's class has no room for them (the waypoints end at 0x7C6,
  the timer starts at 0x7C8). The twin's extra sites are its own members, so the missing site here is a member this
  tree declares flat or a constructor form; every reference declares the briefing positions as four ints.
- wonline OnChannelJoin 0x75F530: the tie that follows the function's count of distinct static addresses counts only
  the function's own text. 46 dead reads inside it give every instruction; the same reads in the member defined before
  it or in a file function ahead of the class change nothing, and so does defining it out of the class as the twin
  does. It is not a declaration-count row.
- A new declaration in a shared header can flip a watched count row in another unit after a merge. `extern char
  CPUModel;` in getcpu.h was neutral on the lane's base and moved queue Print_CRCs 0x62A360 out of its window once
  main's headers had moved. Both references declare the byte in the source file (mischa85 inside the function, the form taken: the structure gate allows no file-level extern); there it costs nothing.
  Check the watched rows again after merging main, not only before.
## A twin header that moves a count-sensitive pair is taken whole before it is held; each row has one counter that every declaration moves by its weight; a plain function called early and expanded late can be a repeated block that was one inline (found in the rebuild (lane F53, high))

Found in the rebuild (lane F53, high); one row landed, three exact forms held with numbers. Lane tools in build/r/f53:
lab.py compiles a unit against its own copy of rebuild/include (tree.INCLUDE_ROOT pointed at the copy), so header
variants run five at a time and the tree is never edited; sw2.py and sw3.py sweep `struct P;` lines at a header place
and on a function's own line; var.py runs a file of one-statement variants and prints the first hunks.

- voxel Init_Voxel_Matrices 0x718060 (3,290 B, exact). The twin's matrix3d.h and vector4.h declare no operator=;
  removing the two alone flips map Zone_Reset 0x54EBD0 and queue Print_CRCs 0x62A360, which had the row held. The
  twin's vector4.h differs from the tree's in one more place: its two index operators are live (Renegade's too; the
  archive has them commented out). With the header whole both rows stay exact. When a twin header change costs a
  count-sensitive row, diff the whole header against the twin's first (comments stripped, one declaration a line):
  the rest of the difference is evidenced text with a weight of its own.
- Weights, in `struct P;` lines ahead of TechnoTypeClass, period 64: the operator= pair -4, the index operator pair
  +9, the twin's UnusedField struct (one int, an inline default constructor) +12, `#include "cast.h"` in map.cpp
  +28, the twin's four other map.cpp includes +3 together. A removed inline member counts as much as it did when
  added, so a header's net weight is the sum over its declaration differences.
- Zone_Reset counts alike from any place: exact over 11 consecutive counts of 64 whether the lines stand in a header
  or on its own line. Print_CRCs does not: from the header place it is exact at 16 scattered counts (-2 to +3, +5,
  +29, +38, +39, +42, +45, +46, +50, +51, +55), from its own line at a different set. A row that reads the same from
  both places has no way back through unit-local declarations; one that differs can be met at its own line.
- techtype's rules constructor 0x6D9B40 (2,961 B) is exact with the twin's UnusedField and stays held: on top of the
  voxel headers it needs an evidenced -10 to -20 on Zone_Reset. Searched: dead declarations in the 231 headers both
  units include that neither reference has (none), the twin's map.cpp include list (+31, wrong direction and short of
  the far window by 13), the twin's ability.hh (Yuri's Revenge has an out-of-line assignment and destructor there;
  RA2's image has neither after the deleting destructor).
- wdtsel Do_Target_Anim 0x72E780 (2 bytes: the sum's two X loads exchange ebp and edi) does not answer to declaration
  counts, dead locals or the cursor against the reference. It is exact with the point bound as
  `Point2D const & target = a + b;`: the temporary's lifetime moves the rank of the two loads. Held: the twin has
  the plain object at this site. A reference bound to a temporary is worth one compile on any row whose residue is
  the destination register of an inline operator's sum.
- mono Mono_Dialog_Proc 0x59DCE0 (1,148 B). A twin that writes blocks out is read against the unit's own small
  functions first: the WM_PAINT block with its dead `cmp esi, esi` is MonoClass::View expanded (`Current != this`
  with this loaded from Current), the page keys are Mono_View_Page, the command is MonoClass::Disable, the page
  number Get_Handle; none of the four has a direct caller in the image. No header change was needed for a function
  an earlier lane had left for missing declarations. What is left is Clear, a plain function defined later in the
  file: called at the first three page keys, expanded at the last two. Empty inline sites ahead of the switch do
  nothing; five or more after the last page key give the image, with no upper end up to twenty, so this is not the
  site division of lane F27 at its last site. Budget spent ahead of the keys does the same: the four speech keys
  (four identical blocks in the twin) through one file inline are exact. A block a twin repeats word for word ahead
  of a refused nest is a candidate for a charged inline; without a reference for it the form is a variation.
- A plain function later in the file is expanded at an earlier site (lane F41) even when the twin avoids it with a
  second declaration of the same function under another name: that device does not carry over, and the twin's
  inline copy beside it expands at the first site instead of the last.
- cell Place_Veins 0x47AD00 (2,191 B, exact) and partsys Smoke_AI 0x60BB70 (1,240 B, exact). A twin text that is
  "16 frame bytes short" in the tree is read by its call list first (lab.py prints `CALLS` with each compile: the
  image's direct calls against ours, in order). Place_Veins called Get_Vein_Frame in the image and expanded it in the
  tree: the tree's Get_Vein_Frame, exact in its own row with nested ifs, is lighter than the twin's two-continue text
  and falls under the plain-function limit. A callee's row being exact says nothing about its weight at other sites;
  when the image calls a unit function the draft expands, take the twin's text of the callee before any spend probe.
  The two file inlines that had kept that callee out of line for Redraw_Veins went with it. Smoke_AI was the first
  compile of a twin matched the same evening, file helper and mid-file include as the twin has them.
- gs.py opens every draft guard alone and prints its call list against the image. Of 27 comparable drafts ten have the
  image's calls and four differ by one header inline with lane history; no other draft has a plain unit function
  expanded where the image calls it.
- reinf Do_Reinforcements 0x639970: one call differs (Coord's cell constructor expanded). Any one inline site after
  the paradrop makes it exact, sites ahead of it do not, two spends ahead do. The tail holds only the announcement
  test; the twin's Get_House there is an out-of-line member in Yuri's Revenge and the archive's Speak has no code in
  the image, so no evidenced site: held.
- tactical Draw_Radial_Indicators 0x6AC420: a twin matched with a branch RA2 lacks can lose a zero register with it.
  The twin's text less its super weapon branch gives the image's frame and calls and no zero register (the image
  holds zero in ebx through the first half and spills a coordinate for it); 21 one-statement variants left it.
## A matched twin is diffed against an exact row too; a block the image sets up like a call is a function expanded, and its nested sites are decided on a share; an operand-order tie is met by the smallest of the equal choices (found in the rebuild (lane F55, high))

Found in the rebuild (lane F55, high); one exact row rewritten in twin text, three rows placed on their image bounds.
Lane tools in build/r/f55: su.py (named edit groups on one function, alone, all together, leave-one-out), vd.py (a
Python list of edit sets against one row, no text encoding), gsub.py (one guard opened with every subset of the
others), cnt.py (declarations ahead of a function), ils.py (il_lab over scratch texts of one callee).

- super SuperClass::Place 0x69D850 (4,388 B) was exact with a flagged named local when ra2-decomp matched its twin.
  The twin's text differed in seventeen places, each a group of tokens. Alone, seven of them break the row (one by
  2,549 bytes: Is_Ready() for the member read moves the frame); together they are 47 bytes off, and the leave-one-out
  run shows why: three one-token groups each move the same operand-order tie of the cell sums. A newly matched twin is
  compiled whole first, then with each difference left out in turn: differences that fail alone are parts of one
  form, and a tie shows as several unrelated groups that each "fix" the same hunks.
- That tie (the X loads of `ChronoMapCoords + offset`) follows the function's expression count, and Yuri's Revenge's
  function holds more statements, so the twin's own text cannot meet it here. Check the two images at the tie's place
  before choosing: RA2 has Yuri's Revenge's two load orders exchanged between the bridge test and the occupier read.
  Of the equal ways to meet it, keep the one that leaves the fewest tokens off the twin, and record the tie in the flag.
- strtable Read_Text_File 0x6F9790: a block that starts with constants loaded into callee-saved registers and stored
  to stack slots ahead of a test (`mov edi, out; xor ebp, ebp; mov esi, in; test eax, eax; mov [esp+0x24], edi; mov
  [esp+0x28], ebp`) is an expanded function's parameters and its first locals. Written as one static function the
  block gives the image's "expanded in the loop, called after it": the two nested sites share the function's budget
  and only one fits, where the same two sites in the root both fit under the root's 2 x S.
- When the helper gives the nested decisions and a later root site is then refused, measure the gap with out-of-line
  statements in the root (11 to 32 here: 8 units short, a wide window above): a gap of a few units is the wording of
  the small helpers ahead of it (assignment-in-condition loops against for loops), not another site.
- ownrdraw Is_Listed_Kind 0x5E0DA0 (the predicate three roots call and the tree expands): il_lab reads 95 to 100
  units; equal-code texts reach 165 and still expand; the plain-function limit refuses seventeen if/return statements,
  which compile to other bytes. Nothing in the function's own statement shape (static local, local type, buffer,
  inner block) refuses it. Adjust_Control_Position 0x5E9410 joins the family at one call and, with the call, one byte.
- reinf Do_Chrono_Reinforcements 0x63A880: when a whole-function register exchange has a matched twin with more
  code, look at the twin's image. Yuri's Revenge has RA2's registers with one more reference on each side of the
  contest (the object of the outer loop, the cell pointer of the inner one), so RA2's text is not the twin's less its
  additions: something in it weighs like the missing inner-loop reference.
- A guard label saying "no bound" or "unplaced" is checked against image_bounds.csv before anything else: two of this
  lane's rows had bounds, and the score on the bound named the one call that differs.

## What counts as an inline site behind a nest; a reference's function boundaries move the count; a register pair no spelling moves (found in the rebuild (lane F56, high))

Found in the rebuild (lane F56, high); no row landed, two drafts placed on true counts, one row measured exact under
three forms and held for a ruling. Lane tools in build/r/f56: rv.py / lf.py / gv.py (a Python list of edit sets against
one guarded draft, five at a time, with the call list, bytes and hunk count), st.py (reads a register state out of the
saved diffs), ord.py (the object's function order for a variant), h1.py (header variants against several units).

- strtable LoadFile 0x6F8E30 (1,134 B): the share of a nested helper (lane F14: the header reader must get 155 to
  185 units, ours got 385) is the root's remaining budget over the sites still to come. Measured with empty inline
  sites and with linkage changes: a file-static function is a site whatever its size and whether or not it is then
  expanded (Read_Text_File static: one more); a plain function is a site only when it is small (Get_Str_Option(),
  6 bytes: one more; Read_Text_File plain: none); a member function defined out of class is none (Is_Initialized,
  ReadFile); a site ahead of the nest is none. So a call the image keeps as a call still tells linkage when a nest
  ahead of it is short of sites.
- A written-out block that the reference has as its own function is a site, and can be more than one: the counting
  pass as Generals' getStringCount (static, expanded, same bytes) took the row from four sites short to two. Take the
  reference's function boundaries before counting sites; main's four coined wrapper sites were covering for two real
  boundaries.
- The image keeps every external function, called or not (GetLanguage, GetLanguageName, Get_Str_Option,
  Get_Jabber_Option, Is_Narrow_Text and Is_Language_English have no caller), so a helper with no body in the image
  was static or inline, and a helper with a body may be either. A helper that would be expanded if it were static
  (Read_Text_Entry into Read_Text_File) is plain.
- LoadFile is exact with any two of three unevidenced sites (Read_Text_File static, ReadFile a static function, the
  option through Get_Str_Option()); three break it. When several equal forms close a site count, list them all with
  what each touches (here: a parked function's linkage, a twin-named member, an accessor nothing calls) and leave the
  choice to a ruling.
- strtable Read_Text_File 0x6F9790: bind a parked draft's globals in symbols.csv before reading its score (755 by
  position was 740 with 21 instruction groups, all in one block). The block's register pair (run start in ecx, input
  in edx in the image; esi and ecx here) did not move for some 430 spellings, loop heads, types, signatures, linkages
  and probe sites. What moves it is not text: the run start takes ecx only when the input loses its register (a
  block of the loop removed), and then the input lives in a new frame slot. A state that survives every spelling and
  flips only on removing code is decided by which web is coloured first; the image also loads the first character
  through al (ours through bl in every state), so the two differ in one more web than the pair.
- palette: a member declaration added to a template class in a header four units include (hashtable.h, the twin's
  Find and Next) turned both count-watch rows by 4 bytes; a forward declaration of a struct did not. Check the two
  count-watch units first when a header gains a declaration, before the unit the change is for.
- A guard label saying "no independent bound" was wrong a third time (palette Set_Scheme_Table_Theater): the lane
  sweep that fixes labels from image_bounds.csv is worth one run over every guard.

## A call list is solved with measured sizes before any spelling; a bool predicate shows in its callers; an accessor is a site (found in the rebuild (lane F57, high))

Found in the rebuild (lane F57, high); one exact row rewritten, one draft's call list solved in scratch and held.
Lane tools in build/r/f57: gh.py (gv.py with a header edit set per variant), fs.py (functions over a patched source
and header, with the call list checked against the image's and our listing saved), ng.py (edit sets with no guard
opened, for what a change costs the unit's exact rows), run.sh.

- ownrdraw Init_Control_Animation 0x5E8130: write the image's inline decisions down as a list (which lookups are
  expanded, which helpers, which nested calls stay) and solve it with il_lab sizes before trying texts. Seven root
  sites at the floor budget of 1000 give the image's list only if each helper is 9 to 15 units leaner than written
  and Control_Animation_Art is a site at all; both were then found (Get_Record in the helpers: 10 units; Art over the
  auto-inline limit).
- The auto-inline limit for a function not declared inline is exact in this unit: 174 units expand, 176 do not
  (measure an over-limit function by adding `inline` to its definition in scratch). A helper the image expands and
  ours never does, whatever the budget, is over the limit.
- A file-local accessor that casts a byte array to a view struct (`Animation(record)->Frame`) is an inline site at
  every use: fifteen of them after a helper divide its nested budget to nothing. Fields read through such an
  accessor in a root that expands helpers are members in the original.
- A lookup written direct in the root expands its hash call too; the image calling keyHash from an expanded
  getPointer means the lookup sits one inline level down (Get_Record), as lane F14 found for Enable_Animated_Control.
- A function that returns 0 or 1 in eax and whose every caller tests al is a bool function returning a logical
  expression, not a BOOL function with if/return: VC6 materializes `a || b` as an int. Scan the image for the
  callers of an out-of-line predicate and read the instruction after each call.
- A struct in a header that gains real members (eleven declarations here) turned three count-sensitive rows in
  three units, and six one-line text changes in exact helpers turned one more in their own unit: run the change
  with no guard opened (ng.py) and the includers (inc.sh) before believing a draft's gain.
- The register state left (zero in ebp, the parent in edi, the window reloaded from its slot in the image) did not
  move for some twenty spellings or for use-count probes: with the calls right, a whole-function register state is
  again not a matter of text.

## A matched twin shows a level only where its own image refuses the call; a wrapper's size is charged to the root, a second site inside it halves the share; read the reference's other branches (found in the rebuild (lane F58, high))

Found in the rebuild (lane F58, high); no row landed, one row measured exact under a held twin form, one "new
evidence" row refuted. Lane tools in build/r/f58: v.py (edit sets and header edit sets against one unit, guards opened
by a substring, image-bound rows, call list and instruction diff per variant), bis.sh, callers.py, refs.py, yr.py.

- wonline CChatEventSink::OnFind 0x762F70: before adopting a matched twin for an inline-level miss, read the same
  sites in the twin's image. Yuri's Revenge 0x7A9970 expands keyHash at the first lookup and shrinkVector in the
  find queue, where RA2 calls both: the larger function has the larger budget, every level expands, and the twin's
  matched text (lookup direct, queue written out) carries no information about levels. Compiled here it was eleven
  calls worse than the draft.
- Which budget is charged, measured in place with spends and nested probes: an inline wrapper's own size is taken
  from the root's budget, so padding a wrapper around a lookup lowers the lookup's share only by the pad over the
  sites left (612 units of pad did not refuse a 48-unit keyHash). A second inline site after the lookup inside the
  wrapper halves the share at once. OnFind is the image's code, registers included, with the lookup in an inline
  function that holds getValue and one more site and is 12 to 48 units over the bare wrapper; with 0 the 48 units
  the refused keyHash gives back expand shrinkVector later, with 60 later sites starve.
- A largest-accepted-spend sweep at several places of a root (bis.sh) reads the remaining budget along the function
  and tells forward order from a wrong reading: here over 972 at the top, 732 to 792 before the queue, 312 to 372 in
  the else branch. Check that a spend was refused by the object's symbols (the spend function emitted out of line),
  not by an unknown call target in the diff: an unbound template member looks the same.
- A callee with one caller in the whole image (callers.py: keyHash 0x767CD0 only from OnFind, 0x767550 only from
  Player_Info_Tooltip) is a refused site, never a design: look for the level above it, not for a declaration.
- ownrdraw Is_Listed_Kind 0x5E0DA0: a return type or a cast at the call does not enter the inline decision. The
  mischa85 form (unsigned int, callers testing `(char)f(kind) != 0`) left all three callers expanded and its casts
  turned a count-sensitive row of the unit. A "matched" name in a reference's names.csv is evidence for the callee
  only; check that the reference has matched a caller before taking its call form as evidence for the call.
- particle Spark_Behavior_AI 0x609540: a reference repository can hold its near-misses on another branch
  (ra2-decomp banked-forms: 130 files, 56 addresses, one score line each). List a reference's remote branches at each
  pull. Its held helper form (a payback parameter, NULL at every caller) makes the row exact here through one dead
  statement; the sixteen subsets of its four pieces show which piece each row answers to (Spark to the ally check
  alone, BounceClass::AI against the early return), and operator[] spellings of the same reads do nothing, so the
  piece is not a site count. Dead code at every caller is a variation row whoever wrote it.
- cell Draw_Shroud_Or_Fog_Shape 0x474260: an ebp frame in an /O2 unit with no alloca or setjmp is the mark of an
  `__asm` block, and the block is the stretch whose registers are loaded from named frame slots and whose loops close
  with `dec / jg`. Check the frame before drafting loops: with no archive `__asm` at that point the row has no C++
  form under the rules (ra2-decomp keeps such functions as MASM in src/ra2asm).
- map Can_Repair_Bridge 0x569320: a reference's banked near-miss can be worth more than its score line says. The
  twin's flag-free text took the draft from 1,332 bytes to three instructions in one compile (an `if (found)` in
  place of a switch on the flag, `while (true)` with the two arms joined by `search = next`). In this function
  `for (;;)` is not `while (true)` (one more call), and a declared-then-assigned Cell costs an inline site (the
  default constructor) that turns a lookup into a call: keep the twin's initialised declarations.

## A swap by reference shows a parameter's type; one array against separate globals shows in hoisted loads; x87 operand orders follow the count of local symbols (found in the rebuild (lane F59, high))

Found in the rebuild (lane F59, high); two drafts placed from ra2-decomp's banked texts (4,371 to 3,479 and 1,745 to 11
bytes), one nine-lane row measured exact under a held global form. Lane tools in build/r/f59: v.py (F58's, with a
frame-slot-blind instruction diff, the hunk positions per variant, regex edits and byte-exact manifest edits), pat.py
and refs2.py (a byte pattern or the loads of one global across the image, with the row that holds each), da.py.

- techno TechnoClass::Fire_At 0x6CA890: read a diff with the frame slots masked before counting it. The draft's 531
  differing lines were 133 once `[esp + n]` was blind: one inline decision and a handful of operand orders, with every
  slot displaced by one frame-size step.
- Which helper spelling restores a refused inline is measured one site at a time: of the bank's nine As_Foot and
  As_Building uses, the single pair `As_Foot(target) != NULL` / `As_Foot(target)->...` keeps Horizontal_Speed out of
  line; the others compile to the same bytes or re-read the flags after a call (the image tests them once).
- The x87 order of a sum of squares, of `X *= scale` (scale duplicated against the member loaded first) and the
  operand an `and` writes all follow the function's count of local symbols. One unit each: a referenced int local
  (a dead store counts, an unreferenced int does not), a class local, an inline expansion; a constructor with a base
  constructor is two. The states come in windows, not a period (0-2, 3-5, 6-7, 8, 9-12, 13, 14-29 here), and from 30
  on the same count turns an inline decision. Survey with referenced ints, which cost no inline budget; class-typed
  probes refuse a helper before the window is found.
- Read the same site in the twin's image before treating an order as text: Yuri's Revenge sums the flak vector X, Y,
  Z where RA2 has Z, X, Y under the same source, so no spelling of Length is the answer.
- netshare Change_Slot_Type 0x5CBF20: a `swap(a, b)` of a parameter and a local decides which of the two is cached in
  a register, and through that whether the compiler can prove a later equality. With the entry as an int and a cast
  local the function returned early from the refused branch and 393 lines differed; with the parameter itself a
  pointer, 18. A draft that differs in whole-function register roles around a by-reference helper has a parameter or
  local of the wrong type or one copy too many.
- A name's signature in one reference (mischa85's inferred int) is checked against the other reference's text and
  the image bound's twin name before a draft is scored on it.
- Loads of several globals hoisted ahead of an expanded predicate come in an order that tells one array from
  separate variables. With `LobbyEntries[7]` the three loads ahead of Is_Real_Player_Entry are reversed and the
  count loop's registers rotated; as seven globals (the twin's declarations) both sites are the image's, their
  declaration order and names do not matter, and Set_Slot_Names 0x5C8DD0 is exact with the twin's own text. Under
  the array the tree's rows had needed "read once into locals" forms to be exact.
- A global form is measured on every row that reads it before it is believed: the same change turns
  CChatEventSink::OnPrivateGameOptions 0x761C50 by one byte, a `lea` operand order that follows the parity of the
  function's distinct data symbols (one lobby symbol: exact; two: turned; three: exact). Two rows that disagree
  about one declaration are a held form, with both figures, for a ruling.
- VC6 drops a compare the left side of an `||` has already decided: `x == A || (P(x) && ...)` with P testing
  `x != A` compiles without the second test. A written-out predicate that omits one entry of the helper's list is
  the helper after such an `||`.
- map Can_Repair_Bridge 0x569320: bind a guarded draft's function statics (`_?_x@?1??Function@...`, with the
  leading underscore, in the unit's references) before reading its score: 12 bytes were 3. The image's frame is
  coloured by lifetime (offset, the search cell and four later walk cells share one slot; a dead reference
  parameter's home holds a local), so a slot miss is an interference miss: the image's search cell does not
  interfere with offset. Scopes, declaration order, named temporaries and added locals do not change that here, and
  one referenced local is enough to turn an inline decision in this function.
- Landing order: format (fmtnew) before the catalog graft. A line formatted after the graft leaves the catalog
  with the old source hash and the owner's whole-file build stops with "Source hash drift"; the lane's own build
  passes only because it ran before the format step.

## A matched twin that misses by one inline decision is read against its headers' operators; a member moves one edge of a count window; a count is surveyed over its whole period before a site is given to it (found in the rebuild (lane F60, high))

Found in the rebuild (lane F60, high); no row landed, one row measured exact under a held twin header form, one earlier
reading corrected. Lane tools in build/r/f60: v.py (F59's, with a `refs` entry per variant for scratch symbol
bindings), run.sh and run2.sh (one line per variant; run2 adds the starts of the slot-blind hunks), F59's pat.py,
refs2.py, da.py and bis.sh.

- map Can_Repair_Bridge 0x569320: when a twin's matched text compiles here with every register right and one inline
  decision wrong, diff the twin's headers for the operators the function expands before touching the text. The
  recorded header diff (twin_header_diffs.csv) lists methods by name and does not see operators: ra2-decomp's coord.h
  gives Cell its own `operator ==`, and that member alone makes the matched text exact. The same body reached through
  the base template (`TPoint2D<short>::operator ==`) leaves the last nested lookup of the function expanded.
- Tell a resolution effect from a count before pricing it: forward declarations (1 to 32) and inline definitions
  (1 to 8) ahead of the function did nothing, the one member did. A header form that works only as itself is evidence
  about the callee chosen, not about a counter.
- A reference's member can be its own matching device. The twin pairs `Cell::operator ==` with a TPoint2D operator
  declared without a body and defined out of line per unit, so a site calls or expands by its operand type; the
  archive and mischa85 have one inline operator. Say so in the hold; the image's 35-byte out-of-line copy fits either
  name.
- Zone_Reset 0x54EBD0 has two limits, not one window that shifts. Forward declarations on its own line: exact at 0 to
  2 and 56 to 66. With one inline member added to a class in a shared header the upper edge comes down by 4 (56 to
  62), with two by 8 (56 to 58), and the lower edge stays at 56; a member declaration without a body moves neither.
  So an added inline member needs a removed inline member to pay for it, and forward declarations cannot stand in:
  search evidenced removals, not `struct` lines.
- One includer run prices a header form for the whole tree (282 units in about four minutes at six jobs): the Cell
  member turns exactly the three known count-sensitive rows (Zone_Reset, Print_CRCs, SelectClass::Action) and renames
  one out-of-line copy. Put the header back and run the includers again before any other measurement.
- techno Fire_At 0x6CA890: survey a count over a whole period and from several places before saying a site follows
  it. Here the period is 32, the place does not matter, int, double and class locals share the counter, and three of
  the sites (the flak sum, the X product of Set_Speed, the ZAdjust mask) do not move anywhere in it. A site that stays
  through a full period is text or another mechanism; a sum whose order no spelling of the callee changes (three
  groupings of Length compiled to the same bytes) is neither that callee's text nor the count.
- A probe that changes an inline decision is not a count probe: extra basic blocks move the prologue, and the
  archive's one-expression `zadjust` expands Horizontal_Speed at every count. Read the call list of each probe.

## A dead frame slot can be a converted inline parameter; a count window is first met with values the function already computes; a predicate can be the inline site a wrapper stood for (found in the rebuild (lane F61, high))

Found in the rebuild (lane F61, high); six rows landed under the 2026-11-24 flagged variation forms (WinMain,
Explosion_Damage, Reposition_Sidebar, Do_Reinforcements, Skirmish_On_WM_COMMAND and their template copies), five
measured and left parked. Lane tools in build/r/f61: v.py (F54's; a guard substring must not hold `::`, the entry
spec is split on colons), apply.py, inc.py (includers of a header, rows that change), rdata.py and rdres.py (the
data symbols a unit's object defines, their bindings and relocation targets), noprov.py, gate.sh.

- startup WinMain 0x68E280: a frame one dword too large with every instruction the image's is a dead slot, and an
  ebp frame keeps the dead ones. Here it was the home of an inline member's int parameter stored to an unsigned
  member (`void Set_Scroll(int position) { ScrollOffset = position; }` called with a constant): the conversion
  keeps the parameter's slot though the constant is propagated; with equal types there is none. Find the owner by
  taking the call out (frame 4 smaller) before reading a header edit as a count device.
- Read the frame from a listing (/FAs names every referenced local with its offset) and compare the gaps: the
  image's unreferenced stretches are its dead locals and temporaries in declaration order, so their place says
  which statements held named values. A named local passed straight to an inline constructor replaces that
  argument's temporary at the frame's end by a slot in place; an expression argument keeps its temporary. That
  gives a form with the same code and one slot fewer or more without touching a header.
- The slot order of an ebp frame can follow local names (three renames moved 2 to 18 bytes of offsets): port a
  matched text with its names before judging its statements.
- A `__try` scope table is `$T<n>` with n the declaration count. Bind it under the bare `$T`, as the shared audit
  reads it; a numbered binding is stale at the next header change. A table of pointers a function reaches only
  through the table needs its string literal bound by hand (no code site infers it).
- combat Explosion_Damage 0x47E2C0, sidebar Reposition_Sidebar 0x6819A0: survey the count with referenced int
  probes over a full period first (16 here: exact at +3 and +19; 6, 7 and 11 to 14), then meet it with values the
  function already computes, named where they are computed. Test each candidate alone: one that counts and moves
  nothing leaves the probe-of-one byte count; a value read ahead of a loop, a shared negation or a call result
  taken early changes code and is no candidate; a local holding a call result less a local can count nothing.
- sidebar Activate 0x67E210: when the window is eight wide of the text and the function computes three values,
  there is no such form. Reference locals to array elements changed code and missed the window.
- reinf Do_Reinforcements 0x639970: an accessor wanted as one more inline site is priced as a header member
  before it is written: `HouseClass * Get_House(void) const { return(House); }` in the class, or declared there
  and defined inline after it, turned map Zone_Reset by 4 bytes each way. The same accessor as a file inline costs
  nothing. Try a twin's accessor at the twin's other sites too: here two of them lost their rows, so the sibling
  image has the site in one place only.
- skirmish Skirmish_On_WM_COMMAND 0x6829F0: where a pass-through wrapper made a row exact by its sites, look for
  the expression at those sites that is worth a name. Thirteen GetDlgItem wrappers were not needed: a predicate
  at five of them (`SendMessage(item, BM_GETCHECK, 0, 0) == 1`) gives the image's inline decisions, and a helper
  at the four enable sites or the three slider sites changes nothing. Then diff the ported text against the
  answer key statement by statement: a flag's type (unsigned char against BOOL), a member read into a local, a
  chained assignment and an argument computed ahead of its call were the rest.
- unit Unit_Draw_Voxel 0x6FF690, map Register_Zone_Connection_Entries 0x564B60, foot
  Search_For_Tiberium_Weighted 0x4CBB40: a one-expression predicate in place of the written-out test compiled to
  the same bytes and did not move a nested decision; wrappers around a whole block grew the frame; and a draft
  can sit on the one count where its inline decisions hold, so that every probe loses a call. Check the call
  list of a count survey before reading its byte counts.

## A twin's forms are taken together and then read by count; a term of a sum that is a named value is added first; channel orders that no count gives (found in the rebuild (lane F62, high))

Found in the rebuild (lane F62, high); one draft brought from 3,479 to 6 bytes on ra2-decomp's matched twin text (2e5b2c1),
one row measured and left at 6 bytes, one binding. Lane tools in build/r/f62: v.py (compile a scratch copy of a unit, compare
one row, `--blind` masks frame slots, `--sites` names the state of chosen sites, `--base` lists rows that change), t.py
(named toggles over one function's text, plus referenced-int probes), win.sh (the byte count per probe count), fl.py (a table
of variants of one statement).

- techno TechnoClass::Fire_At 0x6CA890: a twin form that "moves nothing alone" is still measured with the twin's other
  forms and over a short count survey. The velocity spelling (`Nonzero_Check(); velocity *= speed / velocity.Speed();`)
  compiles to Set_Speed's bytes alone, and so does each of the twin's other statements; together with the twin's flak block
  (the vector copy-initialised, the scatter angle a named double in both arms) the same text is 12 bytes at three to seven
  more referenced locals. Each further twin statement then shifts that window by the locals it adds or removes, and two of
  them (the reveal test through `As_Object` into a named pointer, the firing direction assigned straight from `atan2`) put
  the draft inside it with no added local.
- Read each site's state, not the byte total, while surveying: the three products of the speed scaling turn one at a time
  (X at one count, Y at the next, Z after), so a total of 3,4xx bytes can be one product away from 6. A total hides it
  because the frame size changes with the last product.
- One statement can fix a site the count never reaches: the X product stayed wrong over a whole period (lane F60) and
  followed the removal of one named double (`double angle = atan2(...); dir = DirType(angle);` against the twin's
  `dir = atan2(...)`).
- The order of a sum of three squares is the compiler's, not the text's: `Z*Z + X*X + Y*Y` written out compiles to X, Y, Z,
  eighteen orders of named doubles keep the image's order away, and neither referenced locals nor live stores ahead of the
  site move it. What moves it is a term that is already a value: with Z*Z held in a named double the sum starts with it
  (the image's Z, X, Y). No reference has such a local, so the draft keeps `Length()` and the 6 bytes; a file helper with
  the named square leaves 2 bytes (the X and Y loads change places), the same in place 10.
- A third reference is checked against its own claim list before its text is measured: RobinDigitalPro's 1.001 rebuild
  does not claim TechnoClass::Fire_At, marks its flak block as steering, and that block compiled here keeps the site wrong.
- sidebar StripClass::Draw_It 0x67F800: before taking a twin's named locals, read in its attempt log what they were for.
  The four print styles met a count for Yuri's Revenge's observer rows, which RA2's function does not have; here they
  change nothing, and the twin's by-value colour with the three-value call turns the text colour instead (48 bytes).
- A pixel's channel order can be surveyed with distinct live globals where referenced ints do nothing (1 to 16 at five
  places: no change): stores to n extern ints ahead of the function turn the two pixels separately (18 to 21 and 52: the
  outline to Red, Blue, Green; 32: the text colour to Green, Blue, Red; 64: both). None of these is the image's Blue, Red,
  Green with Blue, Green, Red, so the row is not a count either.
- A worktree needs the `private` link beside `build/r` (rebuild.py reads private/original-target.interactive.json), and the
  copied `build/r/last` can be older than the tree: `--base` then reports rows as changed that are only missing there.

## A third reference's "N bytes off" is first reproduced in its own tree, then diffed token by token; a landed row moves the unit's local count for rows after it; parenthesised products count (found in the rebuild (lane F63, high))

Found in the rebuild (lane F63, high); one row landed on ra2-decomp's twin line (SidebarClass::AI, with twin locals in
two exact rows to keep the unit's count), two drafts brought to 2 and 6 bytes on RobinDigitalPro's 1.001 texts, two
Robin leads read and refused. Lane tools in build/r/f63: v.py (compile a scratch copy of a unit, compare rows, `--diff`,
`--base`), v3.py and t3.py (several rows per variant on one line), t.py (named text edits), mk.py (open guards by a
substring), swap.py and hyb.py (a reference's function, or its hunks ahead of a function, in our unit), rv.py (a Robin
unit with Robin's headers, relocations masked, `--where` for the differing instructions), da.py.

- foot Search_For_Tiberium_Weighted 0x4CBB40: reproduce a reference's score in its own tree before porting its text,
  then port the function with no edit at all. The first port replaced `cellptr->Fetch_CellID()` by the member (our
  draft's spelling) and read 1,207 bytes where Robin's tree read 2; a bisect over the 191 hunks ahead of the function
  found nothing, because the difference was the port. An accessor is an inline site: with it the distribution's
  vector constructor is called as in the image, without it the constructor expands.
- When a reference's unit compiles against our headers, compile it whole (delete what does not compile) and read
  every row: it separates header effects from text effects in one run.
- Parentheses count. `MAX(1.0, x)` and the same conditional written without the macro's parentheses differ by the
  state of four Cell sums: each parenthesised product is a unit of a count (1 to 4 keep the sums, 5 turn them), a
  parenthesised literal or call is none, and a named local is a unit of another count that does not pay for them.
  A macro and its written-out body are two texts for this measure.
- One site can be right under each of two texts and under neither together (the sums with the conditional, the
  return's register with the member read directly). Say which statement each site follows; do not sum the bytes.
- sidebar StripClass::Draw_It 0x67F800: a reference's near match can rest on its header. Robin's 5 bytes are its
  dsurface.h, where the RGB overload of Build_Hicolor_Pixel is written out green first; here it turns the outline
  right and the text pixel wrong. Diff the headers of every inline the function expands before the function text.
- strtable Read_Text_File 0x6F9790: two copies of a loop's read with the first through another register is a first
  value held in its own local (740 to 6 bytes). The helper sits at the inline limit: one more local in it and a
  sibling helper is called, which reads as a far worse score and is not a verdict on the form tried.
- sidebar SidebarClass::AI 0x67DC90: screen a twin statement by statement on the adopted text before taking it
  whole. The whole twin text was 1,298 bytes; one line of it (a Point2D local built from SidebarRect) is exact.
- A row that lands changes the count for every later row of the unit, and a guarded draft counts nothing while its
  guard is closed. With AI compiled, SelectClass::Action and Reposition_Sidebar turned by 4 bytes each; with
  Activate's draft compiled too they were exact again. Survey with the landing state (the new row open, the
  remaining guards closed): referenced ints in a small function ahead give each row's window (Action from 8,
  Reposition_Sidebar 4 to 9), and a probe function of its own costs units as well, so read the two surveys apart.
- Meet such a window with reference text first: the twin's named locals in the rows between (seven in
  StripClass::AI, one in Get_Progress) are one unit each, move no byte of their own rows and are flagged [iv-a] as
  a count-calibrated choice between two reference texts. The windows are not linear in a later row's own locals
  (Reposition_Sidebar with 0 to 3 of its six named values: 4 to 58 bytes), so measure, do not subtract.
- A worktree's copied build/r/last names objects of the lane it was copied from; the catalog needs every unit
  checked once in the new worktree (441 units, about ten minutes at six jobs) before `fastcat.py catalog`.

## A dispatcher's case order sets the inline budget of its expanded sites; a twin is ported whole before any of its forms is judged; a shared call tail records which cases leave by break (found in the rebuild (lane F64, high))

Found in the rebuild (lane F64, high); one row landed on ra2-decomp's twin text with the earlier tree's leaves at five
places (wonline Wonline_Main_Dialog_Proc 0x7469C0, 7,172 B, from 1,257). Lane tools in build/r/f64: v.py (compile a
scratch copy of a unit with chosen guards open, compare every row, `--diff`, `--base`), t.py (one-shot text
replacements on a function text, spliced and scored), reorder.py (case blocks of a switch in a given order), da.py.

- A placement new called out of line under an expanded chain is the depth limit, not the budget (a callee of 40 IL
  units or less is free at any budget). A member expanded where the image calls it (growVector here) is the
  budget. The draft's three levels of single-caller inline helpers over the request were too deep (four placement
  new calls); with the helpers written out at their sites the depth was right and the budget too large (growVector
  expanded, 2,288 B). Neither is a header question: the row had been parked for a Make_Room level in arraylist.h.
- The budget a site gets is the root budget divided by the inline-candidate sites from it to the end of the body
  (the N_i of the /Ob2 rule), so the place of a case in a dispatcher's text decides what its expansions may take.
  The twin has the timer and refresh cases first: with every later candidate site still ahead of them the request
  expands and growVector does not. The same cases written out at the end of the switch expand it.
- The object's block order did not show this. Moving the timer cases from last to first, the options case past two
  others, or the focus case ahead of the command switch left the layout as it was each time, so the image's block
  order is no evidence of the text's case order here; the inline decisions are.
- Port a twin whole before judging its forms. Three of them were needed together: the direct calls and case order
  (budget), `g_NickName.c_str()` (four more candidate sites, and with them the image's length) and the message text
  held in a named local ahead of the call (without it the name is loaded before `text.get()` and kept in a
  register; with it the load follows the call as in the image). The accessor alone reads as a regression of
  5,450 bytes by position.
- A shared tail tells how cases leave. The image keeps one `SetFocus(GetDlgItem(window, 0x540))` at the
  tournament button's case; the options case jumps to its start, the join and host cases to its last two
  instructions. The twin's break-and-return layout (a default in both switches, a break after the inner one)
  compiles the join and host tails in place (44 B). The merge needs all of: no default in either switch, a return
  right after the inner switch, the options case returning, the join and host cases breaking. Each alone and each
  pair changes other blocks or nothing, so such leaves are tried as a set taken from the other reference (here the
  earlier tree's accepted text), not one at a time.
- Where a break and a return reach the same statement the bytes can still differ: `break` in an inner switch whose
  end is `return 0` and a `return 0` written in the case are two texts for the tail merge.
- The copied build/r/last was current enough here: `fastcat.py catalog` rechecked nine units by itself and wrote the
  catalog in under a minute; only the worked unit's population changed.
- sidebar StripClass::Draw_It 0x67F800 (left at 6 bytes; draft unchanged): the order of the three channel terms
  follows where the pixel is evaluated, not only how it is spelled. From the by-value copy: a named local through
  the inline gives Blue, Green, Red (the draft); the same call written as the Draw_Rect argument, or inside an
  inline helper taking the colour by value, gives Green, Blue, Red (36 B); the expression written out in place of
  the inline (Red | Green | Blue) is evaluated first term, third, second: Red, Blue, Green. The image's Blue, Red,
  Green is none of these with a reference's operand order. ra2-decomp's two statements exactly as written (the
  copy read through the three accessors, the text pixel straight from the global) are 45 B and turn
  SelectClass::Action by 4 B through the added local.

## A frame miss is read slot by slot before any register work; a string web loses its register to a parameter by one reference; one inline charge and one register order can be the same miss (found in the rebuild (lane F65, high))

Found in the rebuild (lane F65, high); nothing exact. netshare Net2DecodeGameopt 0x5C3FF0 (8,191 B) keeps its guard: the frame
and the size are the image's, the top register order and one inline charge are left. Lane tools in the session scratch
(f65/var.py: named text edits on the function, compile, instruction-diff count; fm.py: a frame map of both listings with
a push-depth walk, uses listed per slot).

- A frame 12 bytes large with every call agreeing was three things, each read from the slot map, none from trying sizes:
  a 12-byte array of an expanded helper that the image keeps in a dword slot (the twin prints three numbers a slot,
  this executable one: `text[4]`, which then shares the port's slot); two buffers the image keeps inside another
  object's slot (the lists start where the INI object does and the address bytes begin 56 bytes on, so they are at
  most 56 bytes, not the twin's 84; any size from 32 to 56 gives the same bytes, so the size is a recorded choice);
  and explicit `Wstring(...)` temporaries where the twin converts implicitly (an explicit temporary is passed through
  the constructor's result in eax and takes its own slot; the implicit one is passed by `lea`).
- Port a twin whole before reading the gap. The earlier port had kept four of the tree's own forms where the twin's
  text gives the image: `break` in the NAT cases (the image's `add ebx, 2` ahead of a free that reloads the copy is
  the shared tail, duplicated by the compiler), `unsigned long net = 0` with `*(unsigned long *)node = address`
  (a late immediate store, no second zero), and GameoptWindow with the dialog kept in one variable (`mov esi, eax`
  ahead of each test where the result is a named local; the function's own row and every other site stay exact, so
  the second inline of the same body, Find_Lobby_Dialog, went).
- The top register order (the image: zero in edi, the copy in ebx, the sender in ebp; ours: the copy in edi, the
  sender in ebx, 4 cached in ebp) is one reference of the sender parameter: deleting its use in the port case or in
  the map-state case gives the image's order and all but 71 instructions; deleting one of the two in the accept case
  does not, and adding references to the copy or to zero does not. So does one more expanded inline site in an arm
  ahead of the main path, which also makes the INI's second list node call GenericNode's constructor as the image
  does: the function is one inline charge short, and the charge and the register order turn together. Wrapping
  existing text in a helper (the twin's accept-reset function as a static) changes neither. The twin's three
  map-state calls compile to the image's one call and add two references, the wrong way; the one-call form stays.
- With the order right, what is left names the next reads: the GetDlgItem and ShowWindow pointers exchanged in NAT
  case 3 (the image colours the first before the second), two zero pushes in the observer case that the image does
  not take from the zero register (the block that lends edi to the colour box id), the map name against the
  virtual table pointer in the campaign case, and `found` in bl once the node constructor is called.
- `tailmap.py --help` runs the whole map; read its docstring instead.

## Dead probes do not read a count window; a named value counts only where it replaces no compiler temporary (found in the rebuild (lane F66, high))

- Wonline_Game_Options_Dialog_Proc 0x74A710 (7,899 B) stood at 403 B for five lanes: one sum order (`requested - observers +
  count`) and the registers after it. Earlier surveys used unused locals (1 to 8: nothing) and file-scope declarations, and the
  only exact form known was six reference locals with equivalent names (refused). Unused locals are not in the count. Referenced
  probes (`int p; p = 0;`, 1 to 16 at the top) read it at once: 403 B at +1 to +5, exact at +6 to +14, 403 B at +15 and +16.
- The reference aliases were not special: they were six referenced locals. Any six count.
- Not every named value counts. Tested one at a time on top of five probes (the candidate either makes the row exact or does
  not): a local that names what the compiler already held in a temporary of its own counts zero (a call result passed straight
  on: the slot total, VerNum's number, a first map index, a default country, GetSurface results, a slider position; also a
  parameter copied once: `int timer = wparam`). A local counts one when it names a cast of a parameter (`(HWND)lparam`,
  `(unsigned short)(wparam >> 16)`), a global or member read (`g_CurrentChannel.maxUsers`, `Session.Options.AIPlayers`,
  `g_UserInfo[i].house`, `Online_Session_State`), or a call result ahead of a second call in the same statement
  (`GetDlgItem(window, 0x540)` ahead of SetFocus counted at one of three sites only: test each).
- Method for a tie row: (1) referenced probes 1 to 32 to find the window; (2) list values the function computes or reads;
  (3) test each on top of window-minus-one probes; (4) land the most natural ones, flagged compiler-local, with the survey in the
  provenance note. Prefer values used twice and names that match a neighbouring case (the action button's `HWND input`).
- The tool's score for a row with unbound string literals stays above zero when every instruction is the image's (21 here:
  five TXT_ literals); `check --learn` binds them once nothing else differs.
- The same probes turn inline-budget misses (lane F66, later rows). Start_Quick_Match 0x759E20 (an expanded callee's
  second clear called where the image expands it) is exact from +3 to +17; Dialog_On_WM_PAINT 0x5FEE70 (keyHash called
  under an expanded lookup) from +6 to +17; Palette_Scheme_Count 0x603D50 at +1, +2, +9, +10, +17 (period 8). A count
  unit can come from an expanded callee's text: the twin's `SchemeNode * entry = *node;` in SchemeListIterator::Next
  gave Palette_Scheme_Count its unit with nothing added to the function itself. Read the twin's text of every helper
  the row expands before naming values in the row.
- Batch surveys that found no window in 0 to 17 (so the miss is something else): Search_For_Tiberium_Weighted, Set_Slot_Names,
  Coord_Scatter, Create_Urban_Area, Nearing_Target, Take_Damage, Allocate_Surfaces, OnFind, Run_Online_Menu,
  Is_Tested_Control, Enable_Animated_Control, Draw_Post_Render, OnChannelJoin (0 to 33), Scenario_DlgProc (1,217 to
  1,093 at +3, never the image's calls), Projectile_Motion and Read_RMG_INI (worse from +1).
- A second counter: named bools. WDT_Write_Map_Ini 0x72A880 (one lea order in an expanded Resize, ten lanes) does not
  answer to referenced ints (+4 turns an inline decision instead). It answers to conditions held in a named bool and
  tested on the next line: exactly two of them (any two of grow, empty, valid) give the image's order, one or three do
  not. OnChannelJoin 0x75F530 (17 B, the memmove source of an expanded ArrayList add) is the image's code with 14 to
  24 simple conditions held in named bools (any of them; compound `&&` / `||` conditions, named ints, named call
  results and named pointers count nothing there). So: when referenced-int probes read nothing, survey with
  `bool b = <condition>; if (b) {` over the function's own conditions, singly for neutrality, then cumulatively.
- Dropship_Screen 0x4A6B90: of six sites two follow the referenced-local count (+5 to +11); the other four turn only
  when the index conversions inside vector.h's own members (Add, Delete, ID use `(*this)[..]`) are unsigned, which
  is the header form. A scratch unsigned overload beside the int accessor with casts chosen per call site separates
  the two causes; explicit casts at call sites are units of the local count (32 casts stood for the +5 to +11 window).
- A lane merging main several times: take main's catalog whole (`rm -rf manifests/catalog; git checkout main --
  manifests/catalog`), commit the merge, recheck every unit (six jobs, twelve minutes), then `rebuild.py catalog` and
  graft only the lane's units. graft.py reads the committed catalog from HEAD, so the merge must be committed first.


## A row that will not move by its own text is read through the helpers it expands; a second name for a member is a data symbol the function counts (found in the rebuild (lane F67, high))

Found in the rebuild (lane F67, high); two rows landed (netshare Change_Slot_Type 0x5CBF20 on its image-derived bound,
2,003 B, and Set_Slot_Names 0x5C8DD0, 920 B) with the seven lobby entries as separate globals. Lane tools in
build/r/f67 (removed at hand-back): gp.py (one guarded draft compiled open and compared with its image bound, slot-blind
diff, every row of the unit listed), var.py (exact-string variants), syms.py (the data symbols a function references,
by address), sweep.py (declaration probes), rev.py (one name against another, use by use).

- netshare Change_Slot_Type: when a twin is newly matched, diff its whole file against ours helper by helper, not only
  the function. The last site (the order of three hoisted loads ahead of an expanded count loop) did not answer to the
  function's own text: named single-use values in every combination moved nothing, while removing any unrelated
  statement rotated the three loads. The text that decided it was the body of Control_Slot 0x5C9800, expanded at the
  top of the function: `return(id == 1048 ? 7 : -1);` here, `if (id == 0x418) return(7); return(-1);` in the twin.
  Both are exact out of line. A helper that is exact on its own row is still unproven text wherever it is expanded.
- A hoisted-load order that rotates (A B C, B C A, C A B, and the mirror orders) under unrelated edits is a count the
  function carries, not a spelling of the loop. Do not hunt it in the loop.
- List a function's data symbols by resolved address before reading a one-byte `lea` operand order. Two symbols whose
  addresses lie inside one object are one object under two names: Online_Session_State 0xA3D2A4 is
  Session.TournamentState (Session + 0xC), AllowDisableableSupers 0xA3D2C3 is Session.Options.SWAllowed,
  Online_Session_Return 0xA3D2A8 is Session.unknown_10. ra2-decomp writes the member in all three places.
- The unit of that count is a distinct data symbol referenced in the function body (its expanded helpers included).
  Unused extern declarations ahead of the function (0 to 12) change nothing; one use of the second name elsewhere in the
  file changes nothing; the three uses inside Pick_Lobby 0x744090 decide its inline decision.
- The two names disagree by row today. With the member everywhere: OnPrivateGameOptions 0x761C50 and Host_Game are
  exact, Pick_Lobby and Wonline_Game_Options_Dialog_Proc 0x74A710 are lost (each short of one data symbol). With the
  second name everywhere and two lobby symbols: only OnPrivateGameOptions is off, by one `lea`. Landed: the second
  names stay, and OnPrivateGameOptions writes its tournament test on the member (flagged spelling). The clean end
  state (members only) opens when Pick_Lobby and the dialog procedure each find one more data symbol.
- A mixed state is worse than either: the member in Is_Tournament_Session alone stops Host_Game sharing one load of
  the state between its written-out test and the expanded helper.
- Read an inline miss as a pattern over its sites before touching text (lane F66, Read_RMG_INI 0x579960). A listing with
  wide diff context (difflib's n raised in a scratch run of rebuild.py check --asm) gives, per site in source order,
  called or expanded for the image and for the draft. Ten statements with the same temporary destructor read
  CCCCCCCCxCx in the image and CCCCCCCCxxC in the draft: the budget is divided by the sites still pending, so late
  sites expand first, an expansion charges the next site, and the site after that has fewer sites behind it. Map each
  knob by the pattern it gives, not by the byte score (a 127-byte displacement and a 1,549-byte one were one step
  apart). Here the image's pattern needs one pending inline site more after the last statement than any reference
  text has, so the row stays parked; the pattern table is in b_log_f66.csv.


## A count window can also be read by rows after the function; a member class is a header declaration every includer counts (found in the rebuild (lane O98, high))

Found in the rebuild (lane O98, high): a sweep of the parked tail for F66's count windows, beside lane F68's all-unit
probe survey (referenced probes k = 1 to 10, 12, 14, 17 at the top of every not-exact function, build/r/f68/allsweep.csv
in that lane). Lane tools in /tmp/o98 (removed at hand-back): bsv.py (one function, row or image bound, with every
compilable guard open: `probe` k probes at the top, `bool` each `if (c) {` held in a named bool singly then the neutral ones
cumulatively, `prefix` a separate function holding k probes just ahead of the definition), vt.py (one guard opened, text
replacements, every row of the unit checked and the image bound measured).

- One window in the tail: SidebarClass::Activate 0x67E210 (58 B) is exact with 8 to 12 referenced probes. It is held, not
  landed: eight names would be needed and any eight of the function's values do (the OnChannelJoin ruling).
- A window can be read by rows after the function as well. Eight referenced locals anywhere ahead of SelectClass::Action
  0x6809F0 (in Recalc, One_Time, Page, Set_Owner, or Activate) turn Action's two parameter loads, and nine or more also
  Reposition_Sidebar 0x6819A0. With 40 to 248 more locals in Set_Owner both come back. A separate function holding the same
  probes just ahead of Action leaves it exact at 8 and 16. So when a probe makes a row exact, check every row of the unit,
  not only the target. Probes in Max_Visible or Remove_Buttons make Activate exact too, but they lose Update_Column_Availability,
  Select_Tab and both AI rows.
- The TechnoTypeClass constructor 0x6D9B40 (15 B, one member's scheduling) is exact with src-final's Leptons class
  (shared/leptons.hpp, `Leptons() {}` and `Leptons(int value) : Value(value) {}`) as ThreatRange (+0x504, the INI's
  GuardRange) and its 18 users reading `.Value`. But the class declaration alone, with the member left an int, loses
  six rows in other units by the header's declaration count: house, map, queue Print_CRCs 0x62A360 (count_watch),
  sidebar Reposition_Sidebar, startup and unit, about 28.8 KB in all. Dropping the default constructor brings unit back
  only, and the NoInit constructor needs it (C2512). Refused as a header form under which other functions stop being exact.
  It reopens if those count-sensitive rows leave their edges.
- No window (referenced probes 0 to 17, named bools singly and cumulatively, and prefix probes 1 to 32 where measured):
  StripClass::Draw_It (6 B), Select_By_Type (7), MPlayer_Host_Dialog_Proc (61), ScenarioClass(NoInitClass) (103),
  Draw_Tiles (535), Draw_Shroud_Or_Fog_Shape (642), Get_String_Count (777), Extract_Compressed_Events (801),
  Draw_Radial_Indicators (820), Init_Control_Animation (1,049), Draw_Ellipse (1,229), StripClass::Recalc (1,660;
  one named bool on `Debug_Map || !BuildableCount` gives 1,597), Adjust_Control_Position (1,749), Static_Proc (3,056),
  Movement_AI (3,504), Set_Map_Dimensions (3,665), Coord_Dist (3,931) and AI_Slot_String (7,723; no simple conditions);
  named bools only, after F68's probe sweep: LoadProgressManager::Draw (1,878), Control_Proc (5,018), Draw_Depth_Antialiased_Line
  (5,794; cumulative sets wander 5,755 to 5,918), Combo_Proc (6,532) and List_Proc (13,798).
- Split_Region 0x56EF20 (1,285 B) is at a local minimum, not below a window. One probe more gives 2,571 B, and one
  single-use local fewer (heap_size, max_index or the remaining cell) gives 1,750 to 2,581 B.
- Translate_Copy (6 B inside Read_Text_File) was measured by F68: 6 B at 0 to 4 probes, 854 B from 5.

| row | miss (B) | window | result |
|---|---|---|---|
| SidebarClass::Activate 0x67E210 | 58 | probes 8-12 | held (count met by choice; Action/Reposition flip) |
| TechnoTypeClass ctor 0x6D9B40 | 15 | header member class (Leptons) | held (six rows elsewhere lost) |
| StripClass::Draw_It 0x67F800 | 6 | none | parked |
| Select_By_Type 0x6F81B0 | 7 | none | parked |
| MPlayer_Host_Dialog_Proc 0x5BEFE0 | 61 | none | parked |
| ScenarioClass(NoInitClass) 0x65B780 | 103 | none | parked |
| Draw_Tiles 0x6A8560 | 535 | none | parked |
| Draw_Shroud_Or_Fog_Shape 0x474260 | 642 | none | parked |
| Get_String_Count 0x6F8E30 | 777 | none | parked |
| Extract_Compressed_Events 0x6282D0 | 801 | none | parked |
| Draw_Radial_Indicators 0x6AC420 | 820 | none | parked |
| Init_Control_Animation 0x5E8130 | 1,049 | none | parked |
| Draw_Ellipse 0x7746C0 | 1,229 | none | parked |
| Split_Region 0x56EF20 | 1,285 | none (local minimum) | parked |
| StripClass::Recalc 0x6802D0 | 1,660 | none | parked |
| Adjust_Control_Position 0x5E9410 | 1,749 | none | parked |
| Static_Proc 0x5F2B50 | 3,056 | none | parked |
| Movement_AI 0x71E220 | 3,504 | none | parked |
| Set_Map_Dimensions 0x5484E0 | 3,665 | none | parked |
| Coord_Dist 0x45F710 | 3,931 | none | parked |
| AI_Slot_String 0x5C3FF0 | 7,723 | none | parked |
| LoadProgressManager::Draw 0x535BF0 | 1,878 | none | parked |
| Control_Proc 0x5EE460 | 5,018 | none | parked |
| Draw_Depth_Antialiased_Line 0x4AC650 | 5,794 | none | parked |
| Combo_Proc 0x5F4BA0 | 6,532 | none | parked |
| List_Proc 0x5F6690 | 13,798 | none | parked |


## A count window can lie below zero: a twin text one named local over; survey every draft with referenced probes before choosing rows (found in the rebuild (lane F68, high))

Found in the rebuild (lane F68, high); one row landed (map MapClass::Can_Repair_Bridge 0x569320 on its image-derived bound,
2,109 B). Lane tools in build/r/f68 (removed at hand-back; copies in private/dossiers/fable/f68_tools): ps.py (k referenced
probes after a marked line of one function, score per k), allsweep.py (the same over every not-exact row or image bound of
every unit with guards, one compile per unit and k; results in the dossier as allsweep.csv), t.sh with var.py (named text
edits, one score line), combo.py (every combination of two texts' differing forms).

- Can_Repair_Bridge: the matched twin text was 193 B off (one nested Map lookup expanded where the image calls it) and exact
  only with a header member that turns three count-sensitive rows. Referenced probes (`int p; p = 0;`) had never been run on
  it. On the twin text: 193 at +0 to +4, worse above. On the older draft, which has fewer named values: 3 B at +0 and +1, 196
  from +2. So the twin text was already past the upper edge and the window lay below zero. One named local fewer (the
  top-left cell written inside the search cell's sum, parenthesised) is exact; one probe on top of that is 193 again.
- Read a probe sweep in both directions. A row whose score is best at +0 and jumps at +1 is an edge row: try one named
  local fewer before anything else. Candidates are single-use locals whose removal changes no instruction; test each, since
  some change code (here the connection pointer, the direction and the tile type did; a shared `overlay` gave the right
  calls with other slots).
- The survey (13 values of k, 0 to 17, 46 functions) found one more window: sidebar SidebarClass::Activate 0x67E210 is exact
  at +8 to +12 (lane O98's row). Edge rows by the same reading: mapgen Split_Region (1,285 at +0, 2,571 from +1), foot
  Search_For_Tiberium_Weighted (2 at +0, 1,045 from +1), mapgen Read_RMG_INI (221, then 1,456), missile Projectile_Motion.
  Flat to +17, so not count rows: Plot_Line, Do_Chrono_Reinforcements, Read_Text_File, Draw_Ellipse, Select_By_Type, Draw_It,
  MPlayer_Host_Dialog_Proc, Extract_Compressed_Events, Nearing_Target, the six ownrdraw procedures, Net2DecodeGameopt.
- An edge can be the inline budget itself. In Search_For_Tiberium_Weighted every referenced probe costs the vector
  constructor's call (the function has no spare inline site), so a probe sweep there reads the budget and says nothing about
  the register it was meant to move.
- `__forceinline` on a helper is a usable diagnostic (VC6 SP3 accepts it): with Collapse_White_Space forced, forms of
  Translate_Copy that cost budget could still be read at the two instructions that differ. Diagnostic only, never landed.
- Three near rows share one shape that no spelling has moved: a store to memory and a register-only instruction, both
  placed ahead of a branch or return, the image with the store second (Read_Text_File: `mov bl, al` then the store of the
  advanced input; Plot_Line: `mov eax, esi` then `mov [pitch], 1`; Select_By_Type: `pop ebp` then the store of the mode).
  The one known form that gives it (Plot_Line with the store in both arms of an if/else, the first arm's store hoisted
  above the branch) puts the store there by hoisting. An inline sign helper with two returns becomes a setcc like the bare
  if/else. Not found for the other two: a guarded do-while with the step inside the arm changes the frame instead.

## A store directly ahead of a branch is an else arm's store, or the end of a read whose value was read once before; an image function nothing calls is an inline site of its user (found in the rebuild (lane F69, high))

Found in the rebuild (lane F69, high); three rows landed (uicmnds Select_By_Type 0x6F81B0, 741 B; strtable Read_Text_File
0x6F9790, 1,469 B, new row; strtable StringTable::LoadFile 0x6F8E30, 1,134 B; strtable has no guard left). Lane tools in
build/r/f69 (removed at hand-back; copies in private/dossiers/fable/f69_tools): F68's gp.py, var.py, ps.py and t.sh with one
wrapper per row (s.sh, sf.sh, u.sh, x.sh, m.sh, lf.sh, sc.sh).

- The three "store second" rows (F68) are one reading, not one spelling. In each the image has `flag-setting instruction /
  register-only instruction / store / jcc` and the draft has the store one place earlier. The compiler moves the test up over
  at most the two instructions ahead of the branch, so what differs is the order of those two before the move: in the image
  the store was created after the other instruction. Ask where a later store can come from, not how to move the earlier one.
- Source 1, an if/else whose arms end alike: the tails are merged, and what is left (two constant stores) is too late for the
  sbb/setcc form, so the else arm's store is hoisted to just ahead of the branch, behind anything already there (a pop of the
  epilogue, the first instruction of the merged tail). `x = a; if (c) x = b;` gives the same instructions with the store one
  earlier; a bare if/else or a conditional expression gives sbb/and or setcc. The arm order matters (the other order was 3 B).
- When that is the shape, look for the common tail as an existing function before writing a statement twice. Select_By_Type:
  the tail `TypeSelectMode = n; AttackMoveMode = false;` is the unit's own Set_Type_Select_Mode 0x6F6780, so the text is the
  setter in each arm. Plot_Line 0x773F00 has the same shape (the tail is `dy = abs(dy)`) and nothing to carry it: still held.
- Two new call sites of a free helper still cost: they raise the count of pending sites that divides an expanded callee's
  share (here Is_Of_Type inside the expanded All_Technos_Pass stopped expanding). A helper with no out-of-line copy is known
  only through its expansions, so its text is the first place to look for the units: `return a && b;` is lighter than
  `if (a && b) return(true); return(false);`.
- Source 2 (Read_Text_File), a read with post-increment whose value was already read: `char first = *p; ch = *p++; if (first)
  do { ... } while ((ch = *p++) != 0);`. The two loads are shared, ch is assigned from the shared value, the increment is
  stored, and the test uses the first read: copy, then store. A copy written after `first = *p++` comes behind the store; a
  copy written with nothing between it and `first = *p` folds into one load (the loop register is loaded directly and every
  register after it changes). Only a store that may change what was read keeps the two apart.
- `__forceinline` as a diagnostic (F68) made this findable: four spellings were exact under it and all four stopped
  Collapse_White_Space expanding without it. Then the budget is its own question: a root whose own size is over 500 units has a
  budget of twice its size, so the missing units can lie in the root's text. Diff the root against its reference for statements
  that compile to nothing: Generals' `if (!stricmp(...)) { DEBUG_ASSERTCRASH(...) }` had been carried as a bare call; as an if
  with an empty body it gives the units back and every row is exact. Measure with referenced probes in the root first (one or
  two brought the expansion back), then find the reference's statement.
- An image function with no caller ("nothing calls it") is expanded where its value is used. Get_Str_Option 0x6FA020 is one of
  LoadFile's two missing pending sites; the other is Read_Text_File file-static, as the file's other text pass already was.
  Before coining anything for a budget or a shape, list the unit's small functions and its uncalled ones.
- Tooling: switch tables can decode as instructions (Read_Text_File's do), so a table is looked for in every image-derived
  body, not only in one that fails to decode (rebuild_catalog.py, owner commit); the symptom was the strict audit's
  "DIR32 not at original operand boundary" at the table's offset.
- Read, unchanged: Projectile_Motion 0x593870 (ra2-decomp has more than 800 minutes on the twin since 25 November; its only
  match needs two header forms that flip four of its rows), Read_RMG_INI 0x579960 (F66's pattern stands: one pending inline
  site short behind the last list statement; no uncalled function of mapgen fits the tail), the ScenarioClass NoInit
  constructor 0x65B780 (one pending site short behind AllowableUnitMaximums; no class member follows the lists, so the site is
  in the body: operator bool, the conversion twice and Length() do not give it), the TechnoTypeClass constructor (any one of
  many scalar members as a class with a one-argument constructor: interchangeable, and no existing class is evidenced for one).

## The uncalled list as a tool: what it finds and what it does not (found in the rebuild (lane F70, high))

Found in the rebuild (lane F70, high); no row landed. Lane F69's lead (an image function nothing calls is an inline site of its
user) was made a tool and run over the parked tail. Lane tools in build/r/f70 (removed at hand-back; copies with both lists in
private/dossiers/fable/f70_tools): uncalled.py (every unit row that no call or jmp rel32 in .text targets and whose address
occurs nowhere in the image as a dword), unused.py (of those, the ones whose name the tree's text uses only in declarations and
definitions), v.py (named text variants of one function from a Python table, one score line each), calls.py (the call list of
the image against the draft, by name).

- Size of the list: 2,101 unit rows have no caller, 389 of them in units that still hold parked drafts. Most are
  already expanded by the tree's text where they belong. 153 are used by no text at all; those are the candidates.
- A candidate is worth a compile only when a parked draft writes its body out. Search the draft for the function's statements,
  not for its name: sidebar's StripClass::Draw_It held `button->IsHovered && !IgnoreInput`, the body of SelectClass::Is_Hovered
  0x681690, with a comment that the function exists. The call compiles to the same code and is the image's site; it is in the
  draft now. It did not move the row's 6 bytes, so an evidenced site is taken for what it is and the miss is read again.
- The lead closes rows as well as opening them. For Run_Online_Menu, OnFind, Scenario_DlgProc, Read_RMG_INI, the ScenarioClass
  NoInit constructor and the Is_Listed_Kind family, no uncalled function of the unit does work the function does at the place
  the budget needs a site. Their missing sites are therefore not small free functions of the unit; what is left is a header
  inline (a member or an accessor) or the root's own size.
- A function can be uncalled because the game no longer uses it (Search_For_Tiberium_Weighted in RA2, Is_Tested_Control). Read
  its users in the archive before treating it as a site of anything.
- An uncalled function next to a parked row is not evidence by position. The three ahead of Read_RMG_INI are the random
  generator's distribution helpers; the two in reinf are a constant predicate of the archive and a stub.
- A helper that takes a member by reference does not remove a reference to the object from the root: the address is kept in a
  register for the helper's two uses (Do_Chrono_Reinforcements with Begin_Piggyback_Locomotion, 84 to 596 B).
- The byte scan for callers over-counts (a rel32 pattern inside another instruction, or a dword that happens to equal an
  address, hides an uncalled function) and never under-counts, so every function it lists has no direct caller and no stored address.
- Tooling: `rebuild.py catalog` in a lane worktree records a source hash for every row of a touched unit, so a change inside a
  guard still needs the unit grafted (private/tools/c2land/graft.py UNIT after restoring units.json and the config).

## A predicate a draft wrote out, minus the compare the compiler folded, is still the predicate's inline site; a register order that follows one variable's references case by case (found in the rebuild (lane F71, high))

Found in the rebuild (lane F71, high); no row landed. netshare Net2DecodeGameopt 0x5C3FF0 (8,191 B) keeps its guard with the
inline charge found and the register order narrowed to one operand. Lane tools in build/r/f71 (removed at hand-back; copies in
private/dossiers/fable/f71_tools: m.sh one measure, v.py named text variants from a Python table, img.py the image listing with
call names, calls.py the call-list diff, v1.py to v19.py the surveys below).

- The missing inline site was a predicate the draft had written out. The observer test read `node != NULL && node != Open &&
  ... && node != Hard && SpectatorFlag == -1` because the image shows six compares; the twin's text calls FUN_005E93F0, which
  is this unit's Is_Real_Player_Entry 0x5C9320 (seven compares). The seventh, with the observer entry, follows `node ==
  LobbyObserverEntry ||` and the compiler folds it away, so the written-out form had copied the folded result. With the call
  the size is the image's (8,176 to 8,191 B) and the INI's second list node calls GenericNode's constructor. Diff a draft's
  conditions against the twin's calls even where the instruction counts differ by one compare: a compare the compiler can prove
  is not in the image.
- The uncalled list was read first (the brief's check): netshare's uncalled functions with no user in the text are
  Set_Scenario_Item_Text, Unlock_Slots and Close_Slots_From; none does work this function does. Handle_Reset_Ready (uncalled)
  and Handle_Start_Reminder (called elsewhere) are both expanded here by the draft already. The site was not an uncalled
  function but one with callers of its own in netshare and wonline: read the twin's calls, not only the uncalled list.
- What is left is the order at the top (zero in edi, the copy in ebx, the sender in ebp; ours the copy in edi, the sender in
  ebx, 4 cached in ebp), and it is the sender's reference in the map-state case: with `options`, a constant or NULL passed to
  Set_Player_Map_State instead of `name` every other instruction of the function is the image's (1 byte differs, the operand
  itself). The NAT case 3 pointers, the observer case's zero pushes, the campaign case's map name and `found` in bl all follow.
- It is not a count of the sender's references. The table (sender present in: port case Z2, accept case A with its two
  exclusive calls, map-state case K; G = `DebugString(name)` statements added at the top of the start-reminder case as a
  probe) with the image's order marked +:
  Z2 A K: -; A K (no Z2): +; Z2 K (no A): +; Z2 A (no K): +; Z2 alone: +; A alone: -; K alone: -; none: -; one accept call
  only (either), with or without K: -. Z2 A K with G1, G2, G3: -; with G4 to G9: +. Z2 A (no K) with G1: -; G2 to G8: +.
  K with one more reference inside its if: -; with two more: +. No sum of weights fits (A alone against Z2 alone; K removed
  plus G2 against G1). The cases are judged against each other, not added.
- Not the cause, each measured on the new text: referenced probes 1 to 24 at the top (the order never turns; from +12 the node
  constructor expands again, so the function sits eleven probes inside its budget), probes 1 to 8 inside the Z, A, G and K
  cases, named bools over six conditions, the twin's lock wrapper in three spellings (same code), the twin's three map-state
  calls (same code), an inline helper around the map-state switch and call (same code), a conditional expression for the state,
  an alias local for the sender, early returns in the accept and map-state cases, the Z cases returning instead of breaking,
  `string` against `token` in every case (same code), the case order (K first, K before G, P before K, A last), one reference
  fewer to the options text at each of its sites, 4 replaced at each of its five sites (the lock test's 4 gives zero in ebp:
  another order, not the image's), zero stores added in the start-reminder case (1 to 6).
- F65's "one more inline site in the G or P case turns the order" was an extra AI_Slot_String, a loop with string
  instructions: it moved the weights of the cases, not the budget. The budget and the order are two separate misses; the
  first is closed.
- A count by position can rise when the code comes closer (7,723 to 7,828 here: the size became the image's, so the tail no
  longer lines up by accident). Read the instruction diff with the order probe applied (2 lines) beside the byte count.
- netdlg2 MPlayer_Host_Dialog_Proc 0x5BEFE0 (61 B, message and lparam in each other's registers) is the same kind of miss,
  read with the same probe: lparam replaced by wparam at each of its sites one at a time. Only the set-up case's
  `Options_Dialog_Proc(window, OD_SUBCLASSED, wparam, lparam)` turns the pair (7 B left: that operand and the case's zero
  register); the two coordinate reads do not (67 and 69 B), the edit-text case does not (61 B). Writing `message` for the
  constant in that call folds back to the constant (61 B), so one more reference to message is not available there. netdlg2
  has no uncalled function. In both rows a parameter passed once, at the end of one case of a long dispatcher, after calls
  it stays live across, weighs more in our compile than in the image; a per-site substitution probe finds the site in one
  pass (as many compiles as the variable has references) and should come before any count survey on a register exchange.

## The uniform named-bool form reads two ties at once; an uncalled function written out in its user is one unit of the user's count (found in the rebuild (lane F72, high))

Found in the rebuild (lane F72, high); one row landed under rule (b) of the named-bool ruling (wonline CChatEventSink::OnChannelJoin
0x75F530, 5,780 B, flagged compiler-local). Lane tools in build/r/f72 (removed at hand-back; copies in private/dossiers/fable/f72_tools):
F68's gp.py and var.py, nb.py (the simple if conditions of one function listed, held in named bools by index list, one score line),
names.py (the names), sb.sh and sbk.sh (sidebar variants with k referenced probes, every row checked).

- OnChannelJoin under rule (b). The function has 42 simple if conditions. Held singly, 41 are neutral and one is not: a bit test
  (`user->flags & 0x8000`) held in a bool is materialised (`shr eax, 15 / test al, 1`) in every spelling, so it cannot be part of
  any set. Test each condition singly before any cumulative run; one non-neutral member hides the window (4,324 B for every set
  that holds it).
- A count window can uncover a second tie. From 14 held conditions the expanded add has the image's order, and then two stack
  loads ahead of the colour loop exchange depending on which conditions are held: right for the first 16 to 26 in source order,
  the first 38 and all 41; wrong for the first 14, 15, 30 and 34, for the last 14 to 24, for the first 15 plus any one later
  condition, and for every natural kind (call results, comparisons, plain value tests, truth tests, constant compares). So the
  second tie reads position as well as count, and a kind spread over the function does not meet it.
- The uniform form does: every simple condition that opens an if statement, the bit test excepted because its bool changes the
  code, else-if conditions excepted because they have no line of their own. That exception is forced by the compiler, not chosen.
  When testing rule (b), run the uniform form first; the kinds are the fallback, not the other way round.
- The window had moved since F66 measured it (14 to 24 then; 14 and up now, with the second tie inside it). A held row's window
  is re-read on the current base before any form is chosen.
- SidebarClass::Activate 0x67E210 stays held. New for the record: robin's 1.001 notes give the mechanism (local symbols are
  numbered in inline-expansion order; an expanded copy whose symbols lie past a fixed index loses a hoisting; an initialised local,
  a named reference and a by-value parameter of an expanded call are one unit each, `this` is none). Activate_Tab 0x67D7E0 has no
  caller in the image and no user in the text, and Activate's if arm held its three statements written out: with the call the
  code is the same and the window is 7 to 10 probes instead of 8 to 12. Seven is the only count that leaves SelectClass::Action
  exact. No one rule fixes seven named values there, so nothing landed; the call is in the draft.
- A unit that counts for the expansion numbering and not for the text count ahead of a count-sensitive row is a parameter of an
  expanded call. When a window and a watched row pull against each other, look for a written-out function first: the uncalled
  list names the candidates.
- Named locals inside shared helpers are not a way through: one in Max_Visible is three units in Activate (three copies) and
  loses Update_Column_Availability; one in Remove_Buttons loses AI.
- The uniform forms run over every guarded draft (34 units; all simple conditions, comparisons only, truth tests only) make
  no other function exact, so rule (b) has one row. A sweep of this kind costs three compiles a unit; conditions of class
  type stop the all form compiling (building, netdlg2, ownrdraw, queue), and those units were read singly by lane O98.


## A twin's file history is read before its text; a struct passed by value shows as a second read of the returned temporary; one reference decides a chain of callee-saved registers (found in the rebuild (lane F74, high))

Found in the rebuild (lane F74, high); one row landed (ownrdraw OwnerDraw::Static_Proc 0x5F2B50 on its image-derived bound,
4,512 B, new row). Lane tools in build/r/f74 (removed at hand-back; copies in private/dossiers/fable/f74_tools): F68's gp.py,
e.py (exact in-place replacements), k.sh / kk.sh (one named variant, one score line, and whether the top of the function has
the image's zero register), d.py (slot-blind or slot-exact instruction diff with string operands masked), vv.py.

- Static_Proc stood at 3,056 B with a draft assembled from twin pieces. The twin's file had changed after every lane that
  read it: `git log -S` on the reference showed ra2-decomp reshaping StaticHandler on 2026-11-24 (record through Find_Data,
  default case as a goto to a shared tail, both movie starts through a file-local inline Play_Static_Movie). That helper is
  the form the owner had held as coined two days earlier. The twin's text taken whole was exact at the first compile.
  Before working a twin-backed row, run `git log --since=<the row's last attempt> -- <twin file>` and `git log -S<helper>`
  in the reference; a held variation row is checked against the reference's newest text, not the text of the day it was held.
- Clean-form tests follow the port, one at a time: the twin's once-used `movie` local was not needed (dropped); its
  written-out Stop_Static_Movie body in WM_DESTROY was (the call there is 3,622 B off and turns Trackbar_Proc 0x5FB270), so
  it stays, flagged reference-borne.
- A row with no units.json row is added as `bound: image-derived` from image_bounds.csv (entry, body, padding, symbol) and
  its string literals are bound with `rebuild.py check --learn`; `rebuild.py catalog` rewrites units.json and the config, so
  copy both first, restore them, then graft the unit.
- LoadProgressManager::Draw 0x535BF0 (3,978 B, guarded, 1,828 B): ra2-decomp matched the Yuri's Revenge twin on
  2026-11-26 (e27159e8). Its forms in RA2's text (static helpers on one result local, the name and unit areas written out
  through an inline centring helper into one shared `box`, the early return) give the image's top with the old helper
  signatures, but the briefing area is then expanded where the image calls it.
- A struct argument passed by value shows at the call site as two reads of the callee's returned temporary: the copy into
  the named local (`origin = Copy_Point(&box)`: load, store, load, store) and then the fields again for the pushes. With
  `int x, int y` parameters the pushes reuse the first loads. So Shade_Text_Area 0x536C70 takes `Point2D point`, as the
  twin's FUN_005541C0 does; its own row is exact either way. A by-value struct parameter is not expanded without the
  `inline` keyword (the twin has it on both text helpers); with it the image's two expansions and three calls appear.
- With those the function has the image's calls, frame and 3,984 B, and ebx and ebp are exchanged in every web that uses
  them (the top's zero register, the country, its name, the text colour, the briefing point). It is one decision: the webs
  form a chain of conflicts (zero with country, country and name with the text colour), so the first one placed fixes the
  rest. Read with F71's substitution probe: the text colour's use at the briefing call or at the loading call replaced by a
  constant, or one more read of the country's name, leaves 11 lines (the probe). More reads of the text colour on top of
  the extra name read do not turn it back, so it is not the difference of the two counts. Removing the scheme local or the
  `box` copy also turns the top, with other code changed. Not found as text: one shared text variable, the colour argument
  cast or typed unsigned short, the name declared apart from its call, the helper results returned early or through a
  local, Draw_Area_Text on a pointer, the centring helper with fewer locals.
- The two inline-budget states pair with the register states. Lighter text (the three-value colour call at either site,
  early returns in all three string helpers, 12 referenced probes) gives the image's registers and expands
  Get_Briefing_Area; with that function kept out of line by pragma (diagnostic) the budget goes to Deconstruct_Hicolor_Pixel
  at the unit name, which the image calls. The image has the heavier state's calls with the lighter state's registers.
- The `inline` keyword on a function whose only callers sit inside a closed guard removes its out-of-line copy and its
  row. Such a draft is kept as a patch (private/dossiers/fable/patches) and described in the guard label until the guarded
  function lands.
- Draw_Radial_Indicators 0x6AC420 (893 B, 820 by position): the image's zero in ebx is not a count of zero constants.
  One to five more stores of zero to globals at the top give no zero register, and making the centre's Z a constant
  (freeing its register) does not either. The count takes ebx first here and ebp in the image.

## A twin matched since the last pull is ported form by form with the image's call sites as the judge; a register exchange can follow the length of the code a value lives across (found in the rebuild (lane F73, high))

Found in the rebuild (lane F73, high); no row landed, two drafts improved and one exact form held. Lane tools in build/r/f73
(removed at hand-back; copies in private/dossiers/fable/f73_tools): F69's gp.py with `--bindstr` (unbound string literals bound
by content, so a listing shows registers and not 0 against an address), allcheck.py (every unit checked before and after a header
change, rows that change listed), hdr.py (the header forms of one twin commit switched on and off singly), lv.py, lt.py and bv.py
(named text variants from a Python table), callsum.py (call counts by target, image against ours).

- Two twins had matched since the last pull (ra2-decomp 1368d8de Projectile_Motion, e27159e8 LoadProgressManager::Draw). Read
  `git log --since` on the twin's file before the row's own record: both leads were in the log, not in tail_twins.csv.
- missile Projectile_Motion 0x593870 (2,101 B) is exact with the twin's text: two conditional expressions (`(airburst ||
  veryhigh) ? 10 : min(cell_distance, 5)`, `delta.Z = airburst ? 0 : delta.Z / 4`), `frame_velocity(velocity, velocity.Z)` through
  the twin's planar constructor, `velocity.Magnitude()`, and DirType::Turn naming its difference (`DirType diff(towards - *this)`).
  Each of the three header forms moves WinMain, queue's Print_CRCs or both, by declaration count. Measured over every subset (T Turn, M Magnitude, C the constructor,
  A the archive's unused `TVelocity3D(double angle, T magnitude)` removed, which is the twin's header taken whole): WinMain
  0x68E280 is exact at none, C, TM, CA, TMA, TMCA; queue Print_CRCs 0x62A360 at none, MA, CA, TMA. The function needs T, M and C,
  so one of the two rows always stops being exact (TMC: both; TMCA: Print_CRCs, 4 B). The constructor defined in the class gives
  the same result. Held; the draft keeps the two conditional expressions (179 to 51 B) and the patch is in the dossier.
- A check of every unit against a header change needs a baseline made in the same session. build/r/last carries
  `UNIT.preguard.json` beside `UNIT.json`, and a copy from another lane is stale for units checked since: the first comparison
  missed Print_CRCs for both reasons. Take only `UNIT.json`, and run the units once on main's headers first.
- WinMain's counter was read with probe members in velocity.h (diagnostic only): on top of TMC it is exact at +4, +6, +7 and
  +12 and off at +1 to +3, +5, +8, +10. Not a period that a real declaration could be chosen for.
- ldprgmgr LoadProgressManager::Draw 0x535BF0 (3,978 B), 1,828 to 966 B. The twin's Yuri's Revenge text differs in content
  (co-operative briefings, a map preview), so it was carried over form by form and each form judged by the image:
  - The image copies the returned point twice at each Shade_Text_Area site (once to the local, once for the pushes, both read
    from the returned object). That is a Point2D passed by value, the twin's signature. With `int x, int y` the pushes reuse the
    loaded registers. The out-of-line row stays exact under the new symbol.
  - By value the helper is past the size at which a function not declared inline is expanded (no site expanded, four calls);
    declared `inline`, as the twin has it, two sites expand and two call, as the image. An inline function nothing uses is not
    emitted, so while the draft is guarded the `inline` declaration sits inside the guard.
  - The name and unit rectangles built in place and copied to one `box`, the helpers taking the country and returning through
    one local, and the centring helper with its four locals are the twin's; together they bring the listing from 183
    differing lines to 167 (1,238 to 966 B).
- What is left there is one exchange: the image holds zero and later the text colour in ebx and the country in ebp, ours the
  other way round, and the image makes a second zero in edi for the two campaign text pointers. Read as: with zero in ebx the
  campaign's picture name takes ebx from it, so the campaign stores get their own register. What decides it:
  - Not a count of locals: 1 to 12 referenced probes inside an expanded helper change nothing, and at the top they change
    nothing until one more makes Get_Briefing_Area expand (the root's size is the inline budget).
  - Any code added to the multiplayer tail gives the image's registers: Get_Briefing_Area expanded (the picture name chosen by
    if/else, six casts, or three probes: then every instruction but that expansion is the image's, 57 lines), Shade_Text_Area
    expanded at the briefing, or Deconstruct_Hicolor_Pixel expanded under the unit name. One unit of the root's size separates
    the two states, and no intermediate state exists (cast ladder 1 to 12: the flip is at 6, both effects together).
  - Dropping the multiplayer branch's `scheme` local gives the registers too, with a different load of the colour.
  So the text colour, which lives from its computation to the end, loses its first register when the code it lives across is
  longer. The image has that length with nothing extra expanded: the missing text is inside the tail and compiles to no
  instruction of its own, or to instructions the draft already has in another form. Not it, each measured: a named unit name
  pointer, `Rect box = name_rect`, a copy-assigned box, the unit rectangle drawn without the box (worse), the three-argument
  pixel form (changes the budget), one `scheme` or colour variable for both branches, the first origin unnamed, the campaign's
  side or scheme unnamed, the else after the campaign's return, the early return against a nested if.
- bullet BulletClass::AI 0x45F710 (6,438 B, 3,931 B off): the twin's forms since the draft was taken (9ede9535, 1368d8de) are
  Magnitude for the Flight_Speed helper (same code here), `captured(previous, previous.Z)` and Coord_Dist for the two
  Distance_To calls. With the twin's header the last two move the wrong way here (5,727 and 5,780 B: both Length calls expand
  where the image calls them and two more point constructors are called), so the draft is unchanged. Coord_Dist does give the
  image's out-of-line `Coord(int, int, int)` call that the draft lacks.


## A site that takes a call's result as its argument is a different unit from a site on the named local; a callee that must be refused in one unit and expanded in another has a size window, and it can be empty (found in the rebuild (lane F75, high))

Found in the rebuild (lane F75, high); no row landed. Lane tools in build/r/f75 (removed at hand-back; copies in
private/dossiers/fable/f75_tools): F74's gp.py, e.py and d.py, k.sh / kn.sh / kl.sh (one named variant of foot, fly, ldprgmgr),
feat.py (Search_For_Tiberium_Weighted read as three features: the fourth Add called, the four Cell sums, the tail register),
sft_grid.py (form grid), ge.sh / gh.sh / he.sh (a face.h form tried and put back, fly and hover read), inc.py (every unit
checked at six jobs against a saved copy of build/r/last: rows whose status changes).

- foot Search_For_Tiberium_Weighted 0x4CBB40 (1,467 B, 2 B): read by feature instead of by bytes. Three things move: whether
  the fourth `celldist.Add` is called (the image calls all four), the operand order of the four Cell sums, and the register of
  the CELL_NONE copy. The draft (Fetch_CellID) has the calls and the sums and the wrong register; `cellptr->CellID` has the
  register, expands the fourth Add and loses all four sums. The twin's clamp forms are code-neutral with the accessor
  (`numharv = max(1, numharv)`, `int divisor = max(1, share)` or MAX, `radius * 3 / numharv` with no ringspan local: all 2 B),
  and with the member read `max`/MAX for the divisor keeps the fourth Add called (the if form does not) with one sum right of
  four. A grid of 177 measured forms (numharv x divisor x weight x tail, f75_tools/sft_grid.out) has no cell with both sums and tail.
- What decides it is one inline site after the loops plus one symbol. An empty inline called after the x loop (before or after
  Sample, or inside the if) gives "fourth Add called, one sum of four, tail right": the site alone is the budget. A site ahead
  of or inside the loops does nothing. The sums then need a symbol, and which symbol matters: an identity inline around the
  call itself, `CellClass *cellptr = Site(celldist.Sample());`, with the member read, is exact (diagnostic only;
  patches/f75_foot_sft_identity_site_diagnostic.patch). The same identity on the named local (`Site(cellptr)->CellID`,
  `Site(cellptr) != NULL`), a reference-returning form, a by-value Cell wrapper at either return, a predicate on the pointer,
  and an identity around `&Map[cell]` or the harvester type all miss. So the missing text takes Sample's result as an argument
  before it is named. Not found as real text: Sample split into two levels in ddist.h (a Pick body under Sample, or
  Sample(pick) under Sample(void)) does not do it (nested, not a root site), and Fetch_CellID returning `Cell const &` gives
  the member state and flips foot 0x4C3000. Next angle: what RA2 wraps a distribution's sample in (a checked or typed
  conversion of the sampled pointer) in audbag, house and teamtype, the other users of Sample.
- A probe that adds IL raises this root's budget (2 x S above the 1,000 floor): one referenced local expands the fourth Add.
  Read "every probe costs a call" as the root sitting on its own size, and probe with empty inline sites instead of locals.
- fly Nearing_Target 0x4BE720 (1,633 B): robin's text is exact here once its pragma'd FlyTurnLimit::Magnitude_At_Least is bound
  to 0x4BFB30 (the "2 B" was the unbound call). Its text is src-final's with our names; the coined part is only the fly-local
  class, the helper and the pragma. With the header's `dir.Is_Complete_Turn(LinkedTo->PrimaryFacing.Current(), DIR_STEP_8)`
  in their place every instruction is the image's except that operator>= is expanded (14 instructions; 1,056 B by position
  against the draft's 547, 64 differing lines against 146: patches/f75_fly_nearing_target_robin_text_header_turn.patch).
  Four empty sites after `if (turn) {` close it (three do not; F-lane's result reproduced on this base).
- A heavier operator>= does refuse there, against the earlier record (which was on the older draft). The ladder, fly only:
  not refused: the one-liner, `if (...) return(true); return(false);`, two named ints with `return(mine >= theirs)` in either
  order, a named bool, a conditional, ints then abs in the return. Refused: `int mine = As_Int(); int theirs =
  rvalue.As_Int(); mine = abs(mine); theirs = abs(theirs); return(mine >= theirs);` (Nearing_Target exact and the out-of-line
  copy 0x4BFB30 exact, 36 B), two ints with if/return (copy 32 B, not the image's), written-out negations, MAX forms.
- It cannot land: the same header is expanded in hover. With the refused form hover Process 0x4FBFC0 calls the operator
  where the image expands it and Motion_AI 0x4FDAF0 changes; bodies one step lighter (one int assigned and then abs'd, the
  other inline) already change Motion_AI and are not yet refused in fly; only the forms with a single named int leave hover
  alone, and they are not refused. The size window between fly's refusal and hover's expansion is empty, so the operator's
  body is not the lever and the four sites stand. Not it either: operator- through As_Int, the difference copy-initialised,
  built from the two As_Int values, unnamed, or by `-=`; the second direction as the free Direction, DirType(Direction(..)),
  DirType().Direction(..) at the root, an explicit Coord(coord).
- When a shared inline must be refused in one unit, run the units that expand it in the same pass (gh.sh: fly, its own copy,
  then hover, building, unit, infantry through inc.py). A form that is exact in the row's unit and its out-of-line copy is
  not a finding until the expanding units are read.
- ldprgmgr LoadProgressManager::Draw 0x535BF0 (F73's 966 B draft; 1,092 by position here, 163 differing lines): read as an
  order of choice. In the image the country and then its name share ebp (the country is reloaded from its slot after
  Country_Name), zero and later the text colour share ebx; ours has the pairs exchanged. Every earlier probe fits one rule:
  the first of name and text colour to choose takes ebp (more name references, fewer colour references, or a longer stretch
  under the colour all give the image). The top of the function (test against cmp for the new expression, the second zero
  for the campaign pointers) follows from that choice and is not a separate miss. Not it, each the same code: the twin's
  bodies for Shade_Text_Area (a box and a copied area) and Draw_Area_Text (the colour built blue-first); the whole body
  under `if (ProgressSurface != NULL)`; the campaign picture name as a conditional; the colour or the name declared at the
  top of the branch or of the function and assigned later. Computing the colour after Country_Name is far worse (504 lines).

## A third reference's study of the tree's own draft is read before the draft; a short bit copy in an expanded assignment follows the variables, not a count; a draft's arithmetic is checked against the image before its registers (found in the rebuild (lane F76, high))

Found in the rebuild (lane F76, high); no row landed, three guarded drafts moved (map Set_Map_Dimensions 0x5484E0 3,665 to
590 B; walk Movement_AI 0x71E220 3,504 to 946 B; tactical Draw_Tiles 0x6A8560 535 to 529 B with its arithmetic corrected).
Lane tools in build/r/f76 (removed at hand-back; copies in private/dossiers/fable/f76_tools): F74's gp.py, e.py, d.py; m.sh
and k.sh (one measure, one named variant), pr.sh / pm.sh (k referenced probes at the top or ahead of a marker line), gg.sh
(scratch-temp gauge statements ahead of a marker), tf.py (where an expanded bitfield copy uses the short form), tg.py
(named toggles in any combination, one score line each), hy.py (a reference's text with each diff hunk taken back to the
tree's text singly, or the reverse), tp.py (a reference's function transplanted and measured beside the tree's).

- Robin's 1.001 tree starts from this tree's text (its inventory names `meastes1006_*.cpp` as the source), and it has gone
  on working the same parked functions. Its inventory (docs/inventory.csv: source_status, differing_bytes) and its
  docs/OPEN_PATTERNS.md hold a study per function. For a parked row, `grep <function> docs/inventory.csv` there first: a
  smaller differing_bytes than the guard label's score means text worth a transplant (tp.py), whatever the build
  difference; Set_Map_Dimensions and Movement_AI have the same size in 1.001 and 1.006. Its forms marked STEERING or
  INFERRED are not evidence; they are kept in a guarded draft only as the best score and named in the label.
- Set_Map_Dimensions with robin's BB2 forms: the saved cells indexed (`cells[cellcount]`, `cells_base + i`), the shift in
  its own Cell, freshcalled set ahead of the restore block, `delete cells`, the object loop on its own counter (the image
  has two `xor` for two zero starts where one variable gives one), and the tube ends through a nested inline (the image's
  two calls of TPoint2D<short>::operator+= 0x56AA20 with Tubes[i] loaded once; the flat statements expand both). The
  size and the instruction count are the image's; four hunks are left.
- Hunk one: TibSun and ra2-decomp clear cellcount at its declaration ahead of `if (!reset_cells)`. That form gives the
  image's `xor edi, edi / mov al, [reset] / mov [cellcount], edi / test al, al / jne` and its `test esi, esi`, and then
  keeps operator new's result in a callee-saved register up to the loop (the image stores it to both slots at once and
  reloads it), with ebp and edi exchanged from the top and cellcount in a new slot at the bottom of the frame (4,816 B).
  Cleared inside the block (robin) the frame and registers are the image's and the store is one place late. Not found:
  the declaration at five places, an else arm holding the store (the order comes right, the registers after the block
  do not), the reversed arms, the assignment chained or reordered, a destination pointer local, probes 1 to 16.
- Hunk two is one short bit copy. The expanded CellClass assignment copies each one-bit field as load, copy, xor, and,
  xor, store; the short form drops the copy and xors into the loaded register. The image's save loop has none and its
  restore copy has one, at bit 16 of the word at +0x140. It is not a count: referenced probes 1 to 62 at the top, 1 to 12
  between the two copies and 1 to 8 inside the restore loop leave it where it is. It moves with the variables the
  copies and the later bridge loop read through: no reference in the restore copy, none anywhere (2 B long, 1,739 by
  position); `CellClass const &from = *cptr` there, one at bit 1 of +0x12C; the bridge loop on cptr instead of its own
  pointer, one at bit 11 of +0x140 in the save copy, which is IsBridgeEastWest, the bit that loop reads; other
  combinations give runs of 5 to 38. tf.py lists them; a state with exactly one short copy is the family to stay in.
- Scratch-temp gauge statements (robin's B4: `g = member;`) are too heavy here: one of them anywhere ahead of the
  restore copy gives runs of short copies in both copies.
- A guard that changes the unit's compiler-numbered symbols when open (map: Close_Object's guard variable `$S266` becomes
  `$S268`) reports rows after it as differing or missing. Read the difference before treating it as a lost row: it is a
  binding, relearned at landing. Zone_Reset 0x54EBD0 (count_watch) is a real turn: with this guard open it is exact only
  with 9 to 19 more referenced locals in the function, so the landing form has to be measured on that row as well.
- Movement_AI with robin's batch 71 text is the image's size with 40 hunks, most in the tube block. hy.py over its 29
  hunks against the tree's earlier text: eight change nothing, one (the exit height in one expression) gives 28 fewer
  differing lines for 3 bytes more, the rest turn the call list or the frame (1,588 to 4,627 B). Two neutral reverts
  taken together were not neutral (4,690 B): this function sits on its inline budget, so hunks are judged in sets.
- Draw_Tiles: the draft's elevation test was one level off in both arms (`height - level - 1` where the image computes
  `height - level`, and `+ 1` in the middle column). Robin's comment on 1.001 pointed at it; the image listing confirms
  it for 1.006. A parked draft is what the ports run, so its arithmetic is read against the image even when the row will
  not land. What is left there is one allocation: the image reads Elevation from the cell three times and keeps height
  in edx and draw in al; ours holds Elevation in al and reads Height again.
- Read and left: StripClass::Recalc (ra2-decomp's twin calls the member the image expands; robin's form is a
  target-local second copy of Update_Column_Availability, refused as a second name), Adjust_Control_Position (robin has
  the same one byte and keeps Is_Listed_Kind out of line by pragma), Draw_Ellipse (robin 1,220 against 1,229),
  Draw_Shroud_Or_Fog_Shape (ra2-decomp and robin both carry it as assembly-shaped text).

## Coined trailing inline sites can stand for a root that is too heavy: N sites behind a nest equal 48 N units of the root's own text; read the nest's call pattern, not the frame (found in the rebuild (lane F77, high))

Found in the rebuild (lane F77, high); one row landed reader-free (techno TechnoClass::Draw_Post_Render 0x6C2C40, 3,341 B, with
TPoint3D<int>::operator/ 0x6D9770; held since lane F6 on main's coined Mouse_Hover_Flag / Techno_Is_Selected). Lane tools in
build/r/f77 (removed at hand-back; copies in private/dossiers/fable/f77_tools): gen.py (the function written from named toggles,
one per reference form), g.sh / q.sh (one toggle set, one score line with the bracket call pattern), combo.sh (every subset),
pk.sh (referenced probes), pat.sh (the call pattern), sim.py (the /Ob2 rule run over the function's sites), hdrcheck.sh (every
includer before and after a header change, baseline first).

- Read the miss as a call pattern. Each `center + Coord(x, y, z)` argument is two sites (the Coord wrapper, operator+), each with
  the out-of-line point constructor 0x41B630 nested one level down. The image's four double-bracket statements call it 0, 1, 2
  and 3 times (`D cD ccD cccD`), then four times at every single bracket: the nested share (budget left // sites still pending
  in the root) falls below the constructor's 48 units part-way through. Printing that pattern for every variant (pat.sh) showed
  that the draft's "register allocation differs through the whole function, this in ebp" states were other patterns
  (`D D cccD ccD`), not a register question: a different set of expanded constructors changes the pressure everywhere.
- A free inline site behind the nest raises the divisor for every site ahead of it. By the rule (refuse the nested callee when
  48 > R // N) N + k sites with budget R decide exactly as N sites with R - 48 k, and R is twice the root's own IL size. So the
  two coined readers stood for a root 48 units lighter. Measured the same way: the draft plus 12 referenced probes
  (`int p; p = 0;`, about 4 units each) is where the exact reader text sits, and one reader moves the pattern like six probes.
  When a row is exact only with coined trailing sites, ask what in the root is 48 units per site too wordy before looking for
  real accessors.
- The lighter text was the twin's and the archive's, form by form: a returned object copied straight into its local
  (`Coord center = Center_Coord();`, about 5 probes lighter than a named reference plus a copy), `Point3D dim =
  TClass->Lepton_Dimensions();` in place of a named reference and a Coord conversion (the image's copy through a second
  register is this form's, not a reference's), a test and its cast in one condition with no local, a one-line `if (x < 2) x = 2;`
  (a braced single statement is a unit), a pointer tested without `!= NULL` as a whole condition (inside an && chain it costs
  nothing), `(int)timer` for `timer.Value()`. Spellings that cost nothing here: default arguments written out or not, a pointer
  cast on an argument (one to six stacked casts), the operand order of a constant product, local names.
- F49 had measured each twin form alone as "worse" and the whole twin text as worse. Both readings were right and beside the
  point: on a budget ladder a single form moves the state one notch into a worse pattern, and the whole twin text carries
  Yuri's Revenge's nesting where RA2 has one condition. Take the forms as a set and survey the subsets (128 compiles here)
  with the pattern printed; the near states then line up (overshoot by one unit: 3,360 B with the fourth bracket's expanded
  constructor on the wrong argument; exact; one unit under: the first single bracket expands one more).
- The sibling image can be in another budget state. Yuri's Revenge's twin calls the constructor `cD ccD cccD ccD` and keeps this
  in ebp, which is one of the states RA2's draft passes through. A twin that matches there with plain text is evidence for the
  text, not for RA2's budget; RA2's function is the same text with RA2's own lines.
- What was left to choose was one unit: `int y = dim.Y /= 2;` against `dim.Y /= 2; int y = dim.Y;` (same code; the image
  keeps the half in the dimensions' Y slot, which the twin's `int y = dim.Y / 2;` does not, 4 bytes of frame). Landed flagged
  [spelling]. The window is this text and two lighter steps.
- A virtual and a non-virtual declaration of one function: vtable slot 247 of every TechnoClass vtable holds 0x6C3B20, the
  empty Draw_Health_Bar_Old, which the header also declared as `Unknown_Virtual_3DC(unsigned, unsigned)`. Declared once as
  the virtual and called by name (the archive's line) the row is exact too, but one declaration fewer in techno.h flips
  sidebar SelectClass::Action 0x6809F0 (count_watch) and startup WinMain 0x68E280. Held; the patch is in the dossier. A
  structure fix in a widely included header is checked against every includer on a same-session baseline before it is
  chosen as a budget unit, and a row should not depend on it: this one is exact with and without.
- build/r/last after a header trial holds the trial's results for every includer. Check those units again on the final tree
  before `rebuild.py catalog`, or the catalog leaves out the rows the trial flipped ("unguarded drafts").
- Task 2 rows read the same way (no row landed). A position score hides how near a large function is: building
  BuildingClass::Exit_Object 0x440520 reads 3,380 B off by position and is 33 instruction lines off in two sites, both a
  choice of destination operand in an expanded sum (the member loaded and the local added into it; the cell loaded and the
  table word added into it). Its referenced-probe ladder has period 8 and four states, none exact, and writing a sum the
  other way round is a count unit with no code change; in the two arms of a merged tail it must be written in both or the
  tail does not merge (+16 B). Read every large draft by instruction diff and call alignment (d.py, calls2.py) before
  choosing rows: Exit_Object 33 lines, Draw_Depth_Antialiased_Line 2,548, Draw_Tile 2,066, Combo_Proc 2,707, List_Proc 3,814.
- ownrdraw List_Proc and Combo_Proc fetch their record at the top; through the unit's Get_Record (the twin's Find_Data) the
  image's out-of-line Dictionary::keyHash call appears there. The instruction diff improves and the position score gets
  worse, so the drafts were left as they are and the form is recorded as a lead for whoever ports the twin's handler whole.


## A block the compiler deletes is still charged to the inline budget: size it from the calls the image makes after it; a flag the image never tests is a jump; a wrapper with reference parameters turns an x87 order (found in the rebuild (lane F78, high))

Found in the rebuild (lane F78, high); one row landed (bullet BulletClass::AI 0x45F710 on its image-derived bound, 6,438 B, new
row). Lane tools in build/r/f78 (removed at hand-back; copies in private/dossiers/fable/f78_tools): F75's gp.py, e.py, d.py and
inc.py, k.sh (one named variant: bytes, differing lines, call counts by target), probe.sh (n empty inline sites at one of eight
places in the root or the helper), spend.sh (one charged inline of 12 + 6k units at a place, the place inside a dead block
included), ft.py (two residual differences read as features), spec.json for il_lab.py (the sizes below).

- BulletClass::AI stood at 3,931 B with "every call but one" and looked like one inline decision. It was five separate things,
  and the order they were found in is the method: read the listing's hunks one by one before believing a summary.
  1. The firestorm block's exit: the image jumps to the shared `LastMapCoords = coord.As_Cell()` tail. The draft repeated the
     store and returned. `break` there (3,931 to 3,862 B). A jump to a function's own tail from inside a switch case is a break.
  2. The planar constructor (`captured(previous, previous.Z)`, ra2-decomp's): X and Y copied as four words through a second
     pointer and Z through the x87 stack is a by-value double beside a reference to the base. It is not charged (under 41
     units; the three-value constructor is 48), so with it the helper's share rises and `position += velocity` expands.
  3. The budget inside Ballistic_Move. Sizes read with il_lab.py in the unit: TVelocity3D Speed 58, operator*= 46, operator+=
     54, Set_Speed 68, the copy constructor 46, the three-value constructor 48, the planar constructor free; Coord(int, int,
     int) 44 with TPoint3D's constructor 48 inside; Distance_To free, TPoint3D operator- 72, Length 64; Vector3's constructor
     48, its operator*= 64. The image builds old_coord's Coord in place and calls TPoint3D's constructor, calls operator+=,
     and calls Coord's constructor for new_coord: 44 fitted once and then neither 54 nor 44 did, so the share left ahead of
     old_coord was 44 to 87. Ours was 98 to 103 (a charged probe of 42 to 54 units at the helper's top gives the image's call
     list, 60 refuses the first Coord too). Empty sites inside the helper only move it by the helper's own size over the
     root's pending sites (two of them, 8 units of size, one unit of share) and then saturate; a site added to the root after the helper turns the
     closure's two Length calls instead, because `old_coord.Distance_To(target_coord)` sits in its own window (operator-
     with its constructor expanded, Length refused: a share of 168 to 183). So the missing charge is inside the helper,
     ahead of old_coord, and compiles to nothing: the speed limit block, which every caller switches off with 0.0. A block
     the optimiser deletes is decided and charged like any other. ra2-decomp's text there (`velocity *= (float)(speed /
     speed)`, Speed 58 + operator*= 46 = 104) fits Yuri's Revenge's root; RA2's root (the firestorm block makes it larger)
     needs more: 126 to 158 measured (164 is 2 B off, 170 refuses the first Coord; below 126 a probe is free and cannot be read, by the sizes the edge is near 115), and Speed with `velocity.Set_Speed(max_velocity)` is 126. The same probe placed inside the dead block
     (spend.sh HD) measures the window without emitting an instruction.
  4. With the image's calls the function was one instruction longer and bridge_height and the bridge bit mask held each
     other's register (edi and ebx) through the helper. One more reference to bridge_height after the mask's last use gives
     the image's registers, and nothing natural supplies one. What does is removing the `contact` flag: the image never tests
     it. The no-impact case of a fired projectile (no bridge deck crossed) jumps to the result, `goto done`, and the store of
     the impact follows the arms unconditionally. A bool that VC6 threads away almost completely still costs one instruction
     and one register candidate; when a draft is one instruction long around a flag, write the flag as the jump it compiles
     to. An early return does not do it here: the helper returns the Coord the caller assigns (three values held in esi and
     edi, then stored together), and a second result block is 26 lines off.
  5. The slow-speed test's sum of squares (`Y*Y + X*X + Z*Z` in the image from `X * X + Y * Y + Z * Z`) follows the number of
     Set_Horizontal_Velocity sites: two (the twin's text) give X, Y, Z; one gives the image; none gives Z first. The wrapper
     takes `double const &`, so each site takes the address of two members. Referenced int probes (1 to 12) and eight other
     single removals do not move it: the unit here is the wrapper's expansion, not a local.
- A probe table that saturates is a quantity divided by something large. Two empty sites flipped operator+= and thirty did
  nothing more: that is 8 units of helper size divided by the root's pending sites, a floor division crossing one boundary. Use
  a charged probe (spend.sh) to read a nested budget; use empty sites only for the count of pending sites.
- Includes that a guard carried move with the function when the guard comes off. `ion.h` and `revent.h` at the top of
  bullet.cpp turn the unit's static initialisers ($E names) and one row; they stay where the guard had them, with a comment.
- velocity.h: the planar constructor added beside the archive's constructors turns queue Print_CRCs 0x62A360 (8 B, lane F73's
  table reproduced). In place of the archive's `TVelocity3D(double angle, T magnitude)`, which nothing calls and the twin does
  not have, every one of the 444 units keeps its rows (baseline made in the same session).
- sidebar StripClass::Draw_It 0x67F800 (6 B, unchanged): the outline's by-value copy named and passed as three values
  (`RGBClass c = color; Build_Hicolor_Pixel(c.Get_Red(), c.Get_Green(), c.Get_Blue())`) is the same code as the draft, so the
  copy's form is not the lever; the image's Blue, Red, Green is what the three-value inline gives when its body lists green
  first. The six operand orders written out on the copy (as the Draw_Rect argument and as a named local) are 2,361 to 2,467 B
  off by position: a written-out expression moves the function's other ties (the strip's top and the text pixel) as well.
  robin's green-first RGB overload in dsurface.h is 42 B here and turns three rows among the overload's 14 user units
  (beacon 0x42DA20, ownrdraw Owner_Button_Proc 0x5F0320, techno 0x6D0DC0).
- xsurface Plot_Line 0x773F00 (9 B, unchanged; the doubled-abs form is still the only exact one): not it, each measured: a
  conditional expression in place of abs (333 B), a copy of dy named ahead of pitch (24 B, the declaration moves the loop
  registers), `dy = -dy` in the negative arm ahead of abs (195 B), a constant step local negated in the arms, a goto over the
  second store, abs in the negative arm only, the test on start.Y against end.Y (all 204 to 350 B). A late constant is still
  early enough for the setcc form.
- foot Search_For_Tiberium_Weighted 0x4CBB40 (2 B, unchanged): the other users of Sample (teamtype Suggested_New_Team, house
  AI_Build_Defense) name the result at once and wrap nothing. The class's own unused accessors as a guard around the call
  (Is_Empty, Count, Get_Total_Weight; with Fetch_CellID and with the member) are 856 to 1,054 B off: the test is not folded
  into Sample's own.

## A sum that operator+ never builds in place is one constructor; a count site can be tied to another site's temporary; survey every site of a draft over the ladder, not the score (found in the rebuild (lane F79, high))

Found in the rebuild (lane F79, high); no row landed, building BuildingClass::Exit_Object 0x440520 went from 33 instruction
lines in two sites to 6 in one (17 bytes by position, size and frame right, no probe in the text). Lane tools in build/r/f79
(removed at hand-back; copies in private/dossiers/fable/f79_tools): mk.py (the draft from named toggles and exact
replacements per block), cls.py (one code per compile: each door sum's destination, the frame, the refinery sum), sc2.sh
(that code over a count ladder), scan.py (every constant-facing AdjacentCell sum in the image by destination, with its row),
lab2.sh (a statement tried inside a copy of an exact function), tb.sh (a free test function appended to a unit).

- Read a wrong add destination by what the result is, before treating it as a tie. In the unit exit's first door sum the
  image loads the type's member into the register that holds the coordinate's X from then on and adds the local into it
  (`mov ebp, [edx+0xc54]; add ebp, eax`). `exitcoord = exitcoord + Class->ExitCoordinate` computes into the dying local and
  copies (`add eax, ebx ... mov ebp, eax`) at every count, with either operand first, in either block. The copy is the
  tell: operator+ returns a Point3D, the Coord conversion makes a second object, the assignment a third. One constructor,
  `exitcoord = Coord(exitcoord.X + Class->ExitCoordinate.X, ...)`, is one level less and gives the image's code at once,
  whichever operand is written first. A register copy of a sum's result directly ahead of its stores is a copy level,
  not a count.
- The other door sums (the same statement three more times) stay operator+: their destinations are count sites and come
  right together in one window.
- A draft tuned to a near state can sit on the wrong forms. The old text declared the unit block's coordinate ahead of
  Find_Exit_Cell and built the infantry block's direction from a temporary, the reverse of TibSun's two blocks; under the
  constructor sum the image wants TibSun's forms back (declared where built, from `Coord(to, 0)`; `Coord exitcellcoord`
  in the infantry block). After a structural fix, try each archive form again before any count work.
- Survey by site. One compile per count with a code for every site (cls.py) shows each site's own window: here the unit
  block's temporary (five counts of eight), the infantry block's last sum (four of eight) and the refinery sum (two or
  three of sixteen). A position score or a line count gives only their intersection and hides which site is short.
- Count units with no code change, to place a text in its window without probes: a named cell passed to Adjacent_Cell,
  the sum written directly (`cell + AdjacentCell[f]`) in place of the helper, `Cell(...)` around a helper result, a local
  for a temporary Coord argument. Each is one unit; the windows are not exactly periodic past the first eight (the good
  pair came at +3/+4 and then +10/+11 with int probes, at +3/+4, +11/+12, +19/+20 with unused Cell locals), so
  measure, do not add.
- A count site can be tied to a temporary of another site. The refinery's first sum (`add edx, ecx` in the image, the
  cell loaded from its slot and the table word added) turned in no statement form (about 90) and at no count while the
  unit block had its temporary; it turns at +12..+14 of sixteen, exactly where that temporary goes. A named local or a
  discarded class temporary placed between the two sites moves both together, so position in the text is not the lever.
  In a copy of TechnoClass::Get_Z_Fudge_Tunnel the same statement gives the image's order while the function keeps its
  two later sums or gains three Cell locals, and the image itself has both orders in exact rows of one function
  (Fixup_LAT, Get_Z_Fudge_Tunnel), so the helper text is not in question.
- In those exact rows the rule reads: a cell that is a dying temporary is the destination, a cell kept in a callee-saved
  register is not (the table word is then loaded into the destination). A table-first add on a dying temporary, as this
  draft has, is the unusual one.
- The tie broke when the last operator+ sum next to it changed form: with the infantry block's second door sum as one
  constructor too, the survey reads exact at +10 and +11 unused Cell locals (the refinery sum right at +10..+14, the blocks
  right to +11). A site that never turns in the good window can be waiting on a sibling site's form, and the survey over
  sixteen counts, not eight, is what shows it. The count itself is not available: real forms span three units, and ten
  interchangeable locals are a held variation (owner, 26 Nov), so the row stays a draft with the count recorded.
- ownrdraw List_Proc and Combo_Proc now fetch their record through Get_Record (lane F77's lead, taken under the owner's
  ruling that structure counts over position). Read by call sequence, List_Proc's next difference is block order after
  the record fetch, to be taken from ra2-decomp's ListBoxHandler as a whole.

## A count's unit is measured before names are sought; a twin's recorded lever is tried in this tree first; a switch is read by running its dispatch (found in the rebuild (lane F80, high))

Found in the rebuild (lane F80, high); no row landed. building BuildingClass::Exit_Object 0x440520 stays at 6 instruction
lines (17 bytes), with the count's unit and a second lever recorded; ownrdraw List_Proc 0x5F6690 went from 3,759 to 2,938
instruction lines off (202 to 227 of 274 calls in order). Lane tools in build/r/f80 (removed at hand-back; copies in
private/dossiers/fable/f80_tools): lad2.sh and lad3.sh (k copies of any probe statement, one state or site code per k),
pm.sh (dead reads of distinct statics), sw.py (switch dispatch emulator), lp.sh and ld.py (List_Proc measures),
reorder.py (case groups of a switch in a given order), port1.py.

- Measure what a count counts before looking for names. For Exit_Object's tie the unit is a local that is stored to or
  constructed: `int p = 0;`, a pointer copy, `Cell q;` and `{ Cell q; }` are one each, `Coord q;` two. An uninitialised
  int, a struct with no constructor, an expression statement, a call of an empty inline and an inline's parameters are
  nothing. A local inside an inline counts once per expansion (`inline void F(void) {int t = 0;}` called k times reads
  like k locals). File-scope `struct` and `extern` lines do not move it and neither does the place in the function. So
  "ten more counted locals" can also be a helper with one local expanded ten times, or helper calls where the text
  spells an expression out; and a named value of class type with a real use is not a free unit: it takes a slot and
  moves the frame (TibSun's `int x = Map.LocalRect.X`, `Cell cellnum`, the shared `cell`: frame 0x128 each).
- The same function can hold two windows on one counter that react differently to a form. `to.As_Coord()` for
  `Coord(to, 0)` is code-free and moves the block sites' window by two (the helper's `coord` local) but not the
  refinery sum's, so the two never meet again over twenty counts. Read each site's window per form (lad3.sh), not
  the exact/not-exact answer.
- Dead reads of distinct statics (lane F32's ruler) are a different axis: here they change only the refinery sum's code
  (other load orders at 6-7 and 17-22 reads, the Yuri's Revenge twin's load order at 8-16) and never give the image's add;
  they do not add to the local count.
- A twin's attempts file is a list of levers to try in this tree before any survey. ra2-decomp's lanes found that one
  more direct read of `AdjacentCell[FACING_SW].X` anywhere in the function turns their last add; the same dead read gives
  every byte here at no count change (two reads too; the whole Cell, `.Y`, another facing or an address-of do not; X and Y
  together break 2 KB). It reads as the operand with more references being kept: the X word has two, the Y word one.
  Neither tree has found a real statement that reads X alone and emits nothing, so it stays a diagnostic; TS 2.03 has
  the other add with TibSun's statement, so the image does not need the read.
- A helper call can keep the frame through a reference local: `cell = Center_Coord().As_Cell(); Cell const & from =
  cell; cell = Adjacent_Cell(from, FACING_SW);` gives the same bytes as `Center_Coord().As_Cell() +
  AdjacentCell[FACING_SW]` (frame 0x12c), where the helper called on the temporary or on `cell` itself drops a slot
  (0x128). It is lane F12's bridge-walk form.
- Read a large switch by running it. sw.py takes the listing and bytes of image and draft, runs every message value
  through the compare tree and the byte and dword tables, and prints each case group's entry in layout order. Groups
  that share a body in the draft but have two entries in the image (a narrow-character variant that converts its
  argument or clears a flag and falls into the wide one) are the first thing to fix: VC6 merges consecutive values with
  one target into a range before it picks pivots, so one merged group too many moves the tree's pivot (0x199-0x19a for
  0x19b), adds a jump table and can cost the selector its register.
- Case layout is not source order: with the image's layout order as the source order the draft was 450 bytes larger and
  lost calls. Blocks are placed by the dispatch tree (clusters ascending, a pivot's case ahead of its cluster) and
  inline decisions follow the source order of the groups, so take the order from the reference text and judge it by
  size and calls; here the twin's file order gave the fewest lines and its newest bank order the image's exact size.
- The post-switch block and a shared `return 0` are placed after whichever group falls out last; they are a later
  question than the groups.

## A twin is ported whole and then read case by case against the image; an out-of-line helper inside one expansion dates its site in source order; a key bound by reference to a member keeps the member's address (found in the rebuild (lane F81, high))

Found in the rebuild (lane F81, high); no row landed. ownrdraw List_Proc 0x5F6690 went from 2,876 to 2,215 instruction
lines off (stack offsets blind; 1,276 to 603 with registers blind too), the frame, the switch layout and all but one inline
decision now the image's. Lane tools in build/r/f81 (removed at hand-back; copies in private/dossiers/fable/f81_tools):
port.py (the twin's case groups, names mapped, swapped into the draft one at a time or all at once), seg.py (the function
cut at the switch entries sw.py finds; per case group the lines off, exact and register-blind, and a diff of one group),
ic.py (per case group the direct calls of image and draft, the draft's named from its relocations), m.py, reorder.py.

- Port the whole twin before tuning any site. Case by case on the old draft each port moved the score by a few lines either
  way, because the old cases held the registers; all of them together gave the image's frame, the post-switch block at the
  end and 600 lines. A twin of another build (Yuri's Revenge) is then corrected by reading each case group's
  register-blind diff: what that build added shows as one whole block (a row bound check in the button-down case).
- Score a large switch by case group. The dispatch emulator gives every group's entry in both listings, so each group is
  compared with its own counterpart and a moved block costs nothing. Register-blind lines separate structure from
  allocation; the exact count per group shows which groups only wait on the allocation.
- The inline budget dates a site. Sites are decided in source order (Inline248), so a helper the image calls out of line
  inside one expansion (shrinkVector inside the select-range case's setSize, expanded in the draft) says the site comes
  earlier in the source than the draft has it, where more sites still wait behind it. Moved up beside its neighbour case
  the call list was right, and the shared `return 0` of the erase-background case and the post-switch block fell where the
  image has them: the group that had stood between them was the cause. Read inline decisions per group from the
  relocations (ic.py), not from call counts.
- The image's layout order taken as the source order is still worse with the ported text (15,008 B, the lookups called
  out of line): lane F80's reading holds, groups are laid out by cluster and in source order inside a cluster.
- A buffer's scope sets the frame through slot sharing. The paint case's `wchar_t string[512]` declared in the case
  shares its 0x400 bytes with the record temporary that Restore_Child's expansion needs in the post-switch block;
  declared at function scope the frame is 0x200 larger. The 0x204 over of the old draft was this and one slot.
- A helper is recognised by what it does and drops. The image's two row-text fetches end in a wcslen whose result is
  unused: the unit's Get_Item_Text, which returns it. A hand-written copy without the call can never match.
- `Control_Table.getPointer((unsigned int const &)data->ScrollBar, &sb_data)` binds the key to the member, so the
  member's address is taken once (`lea esi, [ecx + 0xc]`) and every later read and write of the member in the block goes
  through it; a cast to a value makes a temporary and the reads stay `[ecx + 0xc]`.
- A function-level variable assigned in many cases earns a register for the whole function. The twin's
  `parent = GetParent(window)` ahead of each selection notice put the parent in edi and the record in ebx from the top;
  the image holds each GetParent result in a scratch register and never writes the function's parent slot, so each is a
  local of its block. With that the preamble and the small cases take the image's registers (the delete-item, top-index
  query, selected-count and double-click groups exact), while the paint loop still differs (below).
- A local passed to an expanded helper's `T const &` parameter stays in memory for its whole life. The paint loop's row
  index, the function's `int index` handed to Get_Item_Text(HWND, int const &, ...), was read from its slot at every use
  and the freed registers went to hoisted import pointers; the image has the index in ebp. Declared in the case as an
  LRESULT (what SendMessage returns) the reference binds a converted temporary and the index is a register again: 400
  exact lines in that case. A paint-local `int index` does not do it.
- Open, with what was tried. (1) The paint loop still keeps the SendMessage pointer in a register where the image calls
  through memory inside the loop. (2) ArrayList::add's clamp (`if (pos > Entries_) pos = Entries_`) is folded away at the
  two int sites after `position < length()`, and the image keeps it with the flags reused; the result as the argument, an
  LRESULT position and a named count change nothing. (3) The preamble's rectangle sums are scheduled differently (the image loads four values
  before the first store) and the image holds the message in ebx from the three scroll-state tests to the switch. Before
  the parent locals the record sat in ebx there; the lookup written directly loses the out-of-line keyHash and a slot,
  and a reference-parameter helper changes nothing, so Get_Record stays. (4) One inline decision in Restore_Child's expansion at the end differs (the WideText delete
  expanded where the image calls the scalar deleting destructor), so the budget there is within a site of the image's.

## A folded test names the spelling that folds it; a function-wide import pointer is seeded by one block; a draft's allocation is read as who holds which saved register where (found in the rebuild (lane F82, high))

Found in the rebuild (lane F82, high); no row landed. ownrdraw List_Proc 0x5F6690 went from 2,215 to 1,877 instruction
lines off (stack offsets blind; 603 to 565 with registers blind too). Lane tools in build/r/f82 (removed at hand-back;
copies in private/dossiers/fable/f82_tools): v.py (named exact replacements applied to a copy of the unit, one line of
measures per variant), sig.py (what is loaded at the switch head and whether the scroll block pushes immediates), imp.py
(per import, where image and draft load the pointer or call through memory), live.py (per case group, the saved registers
read before written), slot.py (per case group, the uses of one stack slot), segdump.py (one case group's listing).

- VC6 folds a dominated test only under the same operand order. `if (pos > Entries_)` inside ArrayList::add disappears
  after `position < list->length()` and stays, with the flags of the first compare reused (`cmp; jge; mov; mov; jle`),
  after `list->length() > position`. An image that keeps a test the draft folds is asking for the other spelling of the
  guarding condition, not for a different type or argument (the result as the argument, int or LRESULT, a named count:
  all still fold).
- A function-wide import pointer can be the product of one block. With the scroll block's three SendMessage calls taken
  out (as a test) every case of the draft loads the pointer where the image does: at the head of the cases that call it
  twice, through memory in the paint loop. The pointer first computed in the preamble is carried to the switch and wins
  a saved register for the whole function. In the image the block has all four saved registers busy (the message in ebx
  from the three tests, the scroll bar width in edi, the count in esi, the pointer in ebp), the count*height temporary
  takes ebp, the third call goes through memory, and the switch head then loads CallWindowProc and GetWindowLong instead.
  So "the paint loop keeps the pointer in a register" and "the message is not held to the switch" are one difference,
  and it sits in the preamble.
- The draft never carries the message from the tests to the switch: not with a saved register free through the block
  (test: the size case's use of the width removed, so ebx is idle), not with more tests, not through a local copy (same
  bytes). In the draft the selector is loaded at the switch into esi, which the count holds in the block; in the image
  esi goes to CallWindowProc at the head and the message has ebx. Which pointer is loaded at the head and where the
  message lives are tied; neither moved alone.
- A reference parameter of an expanded helper does not keep its argument in memory by itself: a const-reference
  predicate or accessor on a loop counter is folded and the loop is strength-reduced as before. A read through a named
  reference inside the loop does block the reduction and reloads the counter after each store through a pointer, which
  is the image's add-string column loop; no natural text for it was found.
- The image shares the pool slots of spilled values by lifetime: the paint case's count lies in the parent's slot
  (0x28) and its row index in wide_messages' (0x24). A slot seen in two cases does not show one variable.
- Line measures reward a wrong allocation. With the clamp kept the record and the parent take saved registers across the
  switch, 180 fewer exact lines differ, and the preamble and the frame slots are further from the image than before.
  Record the allocation facts (head registers, slot loads per case) beside the score, so the next lane can tell a
  structural gain from a regime that happens to line up.

## A position score can pick the draft with the wrong call list; the register zero after a loop is the function's top zero; a store both arms begin with is hoisted above the branch (found in the rebuild (lane F83, high))

Found in the rebuild (lane F83, high); no row landed and no draft changed. Lane tools in build/r/f83 (removed at hand-back; copies
in private/dossiers/fable/f83_tools): q.sh (one named variant, one line: score, short bit copies), dk.sh (a dead sum of K
distinct extern ints as a gauge), d2.py (an exact longest-common-subsequence diff of two listings, hunks and lines), hz.py /
hg.py (a second text's hunks applied to a first singly or in sets, with the call list compared in order and the prologue
printed), ar.py (named replacement sets), wn.cpp (the Movement_AI text described below).

- Measure a long draft with an exact LCS of the instruction lists, the call list in order and the prologue, beside the bytes by
  position. difflib's unified diff (autojunk) and the position score both follow alignment: walk Movement_AI 0x71E220 at 946 B
  by position (the 1.001-derived text) has 118 calls for the image's 119 and 1,500 instructions for 1,505: its inferred
  adjacent-coordinate helper expands the point constructor 0x41B630 that the image calls out of line at 0x71E929. The earlier
  text (3,504 B by position) has the image's call list and plain frame, 84 hunks and 175 lines by LCS against 69 and 231. With
  the flag write as one statement after the outer if/else (the no-destination arm and the moved-cell arm fall out to it, no
  goto) it has the image's size (4,967), instruction count (1,505), 119 calls in the image's order and the plain frame: 90
  hunks, 178 lines, 3,509 B by position. Kept in the dossier, not in the tree, since the tree's label scores by position.
- That text is on the budget ladder. With the reference `Adjacent_Cell(LinkedTo->Get_Coord(), dir)` at the first site inside
  the 1.001-derived structure the constructor is expanded (one call); one free trailing inline site gives the second call and
  an aligned frame; two give a third call. The archive's separate tails (TibSun walk.cpp: the flag cleared and a return on
  each path of the Mark_Head_To block and of the no-destination arm) make the root lighter and the call list turns (4,912 B,
  two calls off). The archive writes `LinkedTo->IsNewNavCom = false;` twice before the return of the blocked-move arm
  (walk.cpp 412-413), and the image has both stores (0x71EEE1 and 0x71EEED); with the shared tail present that form gives 4,960 or
  4,967 B and more lines, so it is to be taken in a set. The image clears the flag once on the EMP, moved-cell and same-cell
  paths, where the shared-tail text clears it twice: those three own clears and the tail are the next set to resolve.
- Set_Map_Dimensions 0x5484E0, the zero register. The `xor edi, edi` after the cell-height loop is the function's top zero
  made valid again on the loop exit (the zero-trip `jle` lands behind it), in the register the loop counter shares with it. A
  zero store uses it only where that web reaches: a single zero store inside the block with no entry compare is an immediate
  (`do`/`while` as a test), and a second clear inside the block after one ahead of it stays as an immediate store (VC6 removes
  neither). With the clear ahead of the branch (declaration, statement, any declaration place, or an index variable cleared
  there) the top zero and the counter take ebp and the loop's scratch edi from the first instruction on; inside the block
  they take edi. So the image has the web of the clear-ahead forms and the registers of the in-block form.
- VC6 hoists a store that both arms begin with: `if (!reset_cells) { cellcount = 0; ... } else { cellcount = 0; }` gives the
  image's `xor edi, edi / mov al / mov [cellcount], edi / test al, al / jne`, slot and top registers; what differs is the
  entry compare (`cmp esi, edi`: the zero web still reaches it) and `rect` held in edi after the block (3,045 B).
- Forwarding operator new's result to the loop (`mov ebp, eax ... add ebp, 0x28`) comes with the clear ahead of the branch for
  the counted variable; it does not happen when the save loop indexes with `i` (frame 0x5C), nor with the clear in the block.
- The short bit copy is positional. With one unnamed pad bit ahead of IsPlot (a test) it stays at the second flag of the
  restore copy (mask 4). It does not follow the bit the bridge loop reads: with that loop on cptr the save copy's short copy
  stays at bit 11 whether the loop reads IsBridgeEastWest or IsOvershadowed. Other states start their runs at fixed places
  (the first flag of each word, bit 10 or 11 of the save copy). A dead sum of K distinct extern ints at the top moves the
  state in steps (K 1-4 as the draft; 5-7 none; 8-12 runs; 13-16 none; 17-25 one at the first flag of +0x140 of the restore
  copy; 26 and up runs); none is the image's (one, at bit 16 of +0x140 of the restore copy). ra2-decomp's twin 0x565C10
  records the same kind of gauge (K of 16 or more for its last register tie).

## A flag read through an accessor shows as a second fetch of the element; frame slots are read before registers; a ported twin is first checked for the other game's values (found in the rebuild (lane F84, high))

Found in the rebuild (lane F84, high); Tactical::Render 0x6A45A0 landed exact (3,288 B), ownrdraw Combo_Proc 0x5F4BA0 went from 6,042 to
86 bytes by position (37 instruction lines, the image's size, frame and call list), Control_Proc 0x5EE460 measured only. Lane tools in
build/r/f84 (removed at hand-back; copies in private/dossiers/fable/f84_tools): t.sh (one line per compile: position, size, frame, lines,
calls, exact LCS), vv.py (named sets of exact replacements over a base, one line each), cl.py (who holds the counter, the vector, the line
and Frame in Render's timer loop), allchk.sh (a header's includers before and after), sw2.py and seg2.py (lane F80/F81's dispatch emulator
and per-case-group scorer for any entry), d3.py (the LCS diff with unbound absolute operands blind), c.sh / tp.sh (Combo_Proc and
Control_Proc measures).

- Read a draft's frame slots before its registers. A stack-blind line diff called Render 90 lines from the image; with the slots in view
  every hunk before the last block was a slot number, and all of them followed the last block's locals. One count variable shared by three
  loops gave three webs in other slots than the image's; a count of its own per loop (`supers`, `houses`) and a second value for the line
  number where the image copies one home to another (0x14 to 0x18 between the loops: `int line = index;`) put every slot right at once
  (2,058 to 417 B by position). A copy between two homes of what the draft treats as one variable is two variables.
- An element read through an inline accessor is fetched again afterwards. `TimedSuperWeapons[i]->Is_Suspended()` copies the element
  pointer into the accessor's `this` (the image's `mov esi, ecx` ahead of the third condition), and that single-use value keeps the loads
  of `TimedSuperWeapons[i]` from merging into one: the image fetches the element again for the draw (0x6A512D), which gives the loop
  counter and the vector base two references each and both a register, with the line number in memory. With the member read directly
  every load merges, the line number and the frame counter take the registers and the counter goes to memory. Sixty spellings of the loop
  body compiled identically until the accessor: a pointer local at any place, helpers by value and by reference, a loop variable of its
  own, the timer through its conversion, an inline predicate on another condition. main's note that a second index read "is never a
  spelling" (Scout1291) holds for direct reads only.
- The same single-use value can be written as a named condition (`bool suspended = TimedSuperWeapons[i]->IsSuspended;`) or a pointer
  local used exactly once; any second use of the local merges the loads again (16 mixes). Use it only when the accessor cannot land.
- An accessor that the image and a reference both show can still be unlandable: one more member of SuperClass flips WinMain 0x68E280 and
  Reposition_Sidebar 0x6819A0 by declaration count (probe with k members: +1 both, +2 to +4 the sidebar row, +5 and +6 neither, +8
  WinMain; taking out a `friend class` line moves nothing; declaring it in the class and defining it outside counts the same). Probe the
  count rows before choosing where a helper lives.
- Unguarding a function that has a function static renumbers the unit's later initializer names (`_$E294` to `_$E295`) and their `$S`
  guards; rename the rows and let `check --learn` bind the guards, then drop the stale references. `--learn` rewrites symbols.csv in its
  own order: restore the file and insert the one learned line by hand.
- A branch target can be the last difference. Render's background-pass return was written after the blit block; the image's `jne`
  skips it (the return is inside the block). The bytes differ in one displacement, which the inference of unbound names then refuses.
- A twin ported whole carries the other game's values, and they cost far more than their own bytes. Combo_Proc's bank text had three:
  a frame thickness (push 2 for 1), a rules member (GenericClick, a VocType, for GUIComboOpenSound, an int: the enum argument changed an
  inline decision 600 lines away, the WideWstring delete), and a copy of lparam into a field RA2 does not have, which took lparam's
  address, moved the frame 8 bytes and cost the paint case its zero register. Read each case group's register-blind diff for constants,
  displacements and extra stores first (seg2.py -v GROUP); here that was 6,042 to 86 bytes in three edits.
- Where the twin's own record names a residue, expect the same one. ra2-decomp's notes for the twin 0x617250 (99.0) say the handler sits
  on a tie between the record and the result, turned by holding the font's line height across the item-height query plus one more
  reference to the record; RA2 is the same: every form that reads the height ahead of the call swaps ebx and edi for the whole function,
  and one extra store through the record turns it back with that block exact. No code-free reference was found (self-assignment, an empty
  test, an expression statement, a repeated store: none counts); a helper that takes the record by value does not count either.
- Diff with unbound absolutes blind before judging a draft with many statics. Control_Proc reads 198 lines by LCS and 98 with the
  statics blind, and 69 of those are one inline decision: the image expands the last of three Dictionary::remove sites and calls the first
  two. A later site expanded where earlier ones are called is not a budget that ran out; the wrapper spelling (direct call at the last
  site or at the first two), the twin's recorded levers (flat rectangle sums, int offsets, a Rect corner, the declaration apart from the
  assignment) and the archive's member-wise tail do not turn it.

## A parked draft is measured without its own stand-in specializations; a probe's side effects are read before its count; three states, not two (found in the rebuild (lane F85, high))

Found in the rebuild (lane F85, high); nothing landed as bytes. ownrdraw Control_Proc 0x5EE460 now has the image's call list and frame
when measured as it will open; Combo_Proc 0x5F4BA0 measured only. Lane tools in build/r/f85 (removed at hand-back; copies in
private/dossiers/fable/f85_tools): pm.py (one probe statement at the top of every case group, one line each), tq.sh (Control_Proc: position,
size, statics-blind lines, call count, removal calls, frame), dg.sh (a diagnostic compile with one exact edit inside dict.h's remove, the
header restored afterwards), w*.py and x*.py (the variant sets, for vv.py).

- Before reading "the image expands this site and we call it" as a budget, search the unit for `template<>` (lane FH1's rule, missed for
  two lanes here). Control_Proc's "one inline decision" was the unit's explicit specialization of `Dictionary<MessageKey, bool>::remove` at
  the end of the file. It gives row 0x602040 a body while Control_Proc, the only natural emitter, is parked; a specialization defined after
  its first use is always called, so no wrapper spelling, budget lever or twin form could expand the last site. With the specialization
  taken out of the measured text the template's own member decides: the first two removals are calls and the last expands, with keyHash
  and both operator== called, 159 of 159 calls, frame 0x36c, 7,232 B of 7,252, and the template still emits 0x602040 exact. The draft
  measures tailmap prints keep the stand-in, so a draft like this reads worse than it is; say in the guard label which stand-ins must
  leave when the draft opens, and measure with them out.
- A wrapper one level down is what gives "called early, expanded late" (lane F27's N): the unit's Remove_Entry and dict.h's own
  one-argument `remove(key)` decide alike. A direct two-argument call at the last site is decided at the root and then also expands the
  nested operator== (157 calls for 159).
- With the removal expanded, the head of Control_Proc exchanges registers from the contains() test on (zero in ebx, the message in edi
  and the constant 1 in ebp for the whole function, the record in esi; the image has the record in ebx, loads the message per test in the
  else-if chain and starts the constant 1 at Get_Record), while the tail from the removal on is the image's. A diagnostic edit names the
  cause without solving it: with remove()'s `if (entries==0) return(FALSE);` deleted the head is the image's (42 lines, all inside the
  expansion). Moving the test below the percent lines, writing it `entries<1` (no zero use) or returning TRUE from it changes nothing, so
  it is the early exit ahead of the keyHash call, not the compare, the constant or the returned value. One to three extra reads of the
  record and a plain call after the removal do not turn it in this tree (ra2-decomp's twin 0x610CA0 turned on such a call; its tree's
  other levers were not needed here for the inline decisions).
- The next lead for Control_Proc is the frame, not the registers (lane F84's rule, slots first). Even in the diagnostic state with the
  image's registers the low slots are permuted: the image has result at 0x10, call_proc at 0x14 sharing its slot with the set-top arm's
  loop index (call_proc is dead in that arm: its closing `call_proc = FALSE` is threaded to the removal and dropped), `found` at 0x18,
  specific_proc at 0x20 sharing with `target`, the bools at 0x1E and 0x1F; the draft has the index with two later counters in one slot
  at 0x10, result at 0x14, specific_proc and `target` at 0x1C, call_proc sharing with `found` at 0x20, the bools at 0x1A and 0x1B. A
  local the draft orders differently from the image is the likeliest thing that also sets the head's exchange.
- Read what a probe does besides counting. In Combo_Proc one more reference to the record (a read or a store, at any of eight case tops)
  moves the draft to a third state, 6,944 B, where a store also takes 8 bytes off the frame and the paint case loses its zero register.
  Lane F84 met that state through the copy of lparam to +0x1D8 and put it down to lparam's address; it is the record's count. So the draft
  sits in a window one reference wide: this text, the exchanged state under the held line height, the third state one reference up.
- Under the hold a single record reference returns the image's state only at the tops of cases 0x4DD, 0x4F1 and 0x4E8 (a store also at
  0x4BD) and not at the other twenty case tops; two references give the third state; a global store in place of the record reference
  never returns it. A count that depends on where the reference stands is not a plain use count: map every case top with one probe
  (pm.py, two minutes) before describing a tie as "one reference short".
- Not moved under the hold (Combo_Proc): the three line-height reads through one accessor, on the font or on the record; the `item` and
  `index` aliases written out (copies are propagated before counting); the two bool stores as if/else (other code) or as a conditional; a
  cursor variable for the blend loop (16 to 33 bytes over); the colour fill through a helper on the pointer or on the record; seven
  declaration orders of result, wide, pass_on, proc and the record. The lookup written first, which turns ra2-decomp's twin, does not
  turn this tree's draft (300 lines).

## A twin's bank branch is read as well as its main branch; a dropped float narrowing is a count unit of its own; a reference census finds the statement a draft lacks (found in the rebuild (lane F86, high))

Found in the rebuild (lane F86, high); no row landed. dsurface Draw_Depth_Antialiased_Line 0x4AC650 went from 5,794 to 69 bytes by
position (1,664 instruction lines to one order of three loads, the image's size, frame with every slot and 34 of 34 calls); isotype Draw_Tile 0x52C230 measured
only, text unchanged. Lane tools in build/r/f86 (removed at hand-back; copies in private/dossiers/fable/f86_tools): d4.py (lane F83's LCS
diff with relocated operands blind by the object's own relocations, `--regs` register-blind, `--slots` frame slots in view), census.py (per
field of one global struct the loads and stores, image against draft), slots.py (the same per frame slot, push depth corrected), vk.py (the
k-th occurrence of a text replaced, one measure line), lc.py (statement orders of one loop tail), isotype_image_local.cpp.

- Read the twin's bank branch. ra2-decomp keeps its best text for every unmatched function on `origin/banked-forms` (banks/0xADDR.cpp, a
  header line with its score and what is left); a search of its main branch finds no text for those functions, which is what the row's
  record said ("no text for 0x4BC750"). The bank for the twin of Draw_Depth_Antialiased_Line compiled here unchanged.
- A draft whose only difference from the image is behaviour that looks wrong is checked against the image before it is doubted: loop A
  steps xoff and neighoff twice per pixel in the bank text, and so does the image (0x4ACF5D, 0x4ACF97).
- A float local that takes a double product and is read once by a conversion emits nothing (no /Op: the narrowing is dropped), and it is
  a count unit that ints are not. Ladder here: none, loop D's head loads z ahead of the depth pointer; one, other loads move; two or
  three, the image's; four to six, loop A's tail moves. It is function-wide: the pair works in any of the four loops, in the two
  clipped-depth blocks or in the slopes. Dead `int p = 0;` locals at the top are another axis (1 to 4 nothing, 5 to 40 the one-float
  state, never the image's); a double local is nothing. So the unit is the float conversion node, and a function with float parameters
  is probed with float locals before ints. The bank spends its two on loop D's gradient indexes; the tree's draft names the clipped
  fraction in each clipped-depth block (`float ratio`), the same count with a value that has a meaning.
- What is left in that row is one tie. In loop C's tail the image copies the wrapped alpha pointer out of the wrap's register (edx) into
  esi and gives edx to the temporaries of the `if (adda > 0)` block; the draft keeps the pointer in edx and the temporaries take esi. The
  tail's `z += zwrap` is then duplicated per arm by the compiler with different instructions (load, add, store in one arm; an add to
  memory in the other). Writing the statement in each arm gives the image's instructions with registers blind but moves z and zwrap in
  the frame (two more references each), so the slots are counted before the duplication and the source has one statement. Tried without
  effect on the tie: the step and wrap orders, steps folded into the wrap's argument, `2 * xcount` and `xcount + xcount`, the adda
  statements swapped, the float ladder, forty dead ints, the alpha wrap as a conditional expression or through the Wrap_Overflow member,
  and every declaration order of the loop's six locals (the bank's order is the best of each set).
- The tie was a name the unit already uses. Every sibling line routine in dsurface declares `int dx2 = 2 * dx;` in the branch that needs
  it; loop C's `adda -= xcount << 1` written as `int dx2 = xcount << 1;` beside adda and `adda -= dx2` gives the image's tail (the doubled
  count as its own web takes edx, the pointer esi) and makes the float window unnecessary: the bank text with that one local and no float
  is 69 bytes by position with every instruction the image's but one order (loop A reloads the depth pointer ahead of z and the alpha
  pointer on the path past the row step; the image reloads it last). Declared inside the `if (dx > 0)` block it loses a call; the two
  loop-A declaration orders that keep the score, the doubled steps' order and the probe ladders do not turn the last order. When a
  twin's text computes inline what the unit's other functions name, try the name before any count probe.
- For a function that reads one global struct hundreds of times (Draw_Tile: 546 references to IsoDrawData), count per field the loads and
  stores of image and draft before reading any hunk. Every field agreed but SpanHeight (21 loads for 24), which put the whole structural
  difference in the extra-image clip: there the image holds the record in ebx and cliprect.Y in ecx from the block's entry, has no
  register left for SpanHeight and reloads it three times. The same census per frame slot found a value the draft does not have: the
  image stores `record + 1` in a slot (0x52C724) and reads it at both checker sites, a named local. With it every slot from 0x10 to 0x54
  has the image's reference count and the function 1,804 instructions for 1,807 (1,793 before), while the position score falls back
  (6,330 to 6,488): the record then takes ebx, where the image keeps x in ebx to the left clip and the record in memory.
- In Draw_Tile the tail call to the variant's own Draw_Tile is a loop, so every parameter is a loop variable: the image loads
  cliprect.Height into ebx and cliprect.X into ebp ahead of the loop head and stores both home on the way out, where the draft copies
  Height through a temporary inside the loop. After the loop the image keeps the parameter x in ebx (reloaded from its own home after the
  table builder) and the clipped copy in memory until the right clip, the reverse of what it does for y. Writing the left clip on the
  copy or on the parameter compiles the same, and so do both declaration orders; without the `tileptr` local the frame slots are the
  image's but `this` stays in ecx through the loop. Open.

## A bank is looked up by its function, not through the twin map; an edge's reloads keep one cyclic order and only its start moves; a bank's score is its own tree's (found in the rebuild (lane F87, high))

Found in the rebuild (lane F87, high); no row landed. Three drafts were replaced by ra2-decomp's banked text: tactical Draw_Tiles(Cell)
0x6A8560 from 529 to 11 bytes by position, queue Extract_Compressed_Events 0x6282D0 from 801 to 36, xsurface Draw_Ellipse 0x7746C0 to
the image's size and frame (1,254 by position for 1,229, 406 instruction lines for 601). dsurface Draw_Depth_Antialiased_Line 0x4AC650
stays at 69. The list of every bank against this tree's rows is private/dossiers/fable/f87_bank_list.md. Lane tools in build/r/f87
(removed at hand-back; copies in private/dossiers/fable/f87_tools): lane F86's set, run.py (named k-th-occurrence replacements inside
one function, one measure line each with the edge order and the loop-head picks), qrun.py (the same over any base file and row
script), edge.py and heads.py (the order of an edge's reloads; which register holds each compare operand), s1.py to s15.py, qs*.py,
ts*.py and ms1.py (the variant sets).

- Look a bank up by its function. ra2-decomp's bank branch has 21 addresses; the twin map names 16 of them, because its candidates
  leave out twins found only by name and rows whose unit already checks exact. Draw_Tiles(Cell) was one of the five: its bank (98.0 on
  the twin, new in the refresh of 26 November) compiled here unchanged to 11 bytes, where the draft built on the bank of 23 November
  stood at 529. Re-read a bank whenever its branch moves; a label that cites an older commit is a lead by itself.
- A bank's first line scores it in its own tree. "39.6% natural" (Draw_Ellipse) was the image's size and frame here against a draft
  20 bytes short with a frame 12 bytes larger; "76.7% raw" (Split_Region) was 3,161 by position for the draft's 1,285 and yet 86
  instruction lines for 183 with 59 of 59 calls for 56. Port first, then read size, frame, calls and lines, and only then position.
- A bank that names companion bodies (Split_Region: Get_Region, Increase_Height, Grow_Water_Region) is not ported until they are; its
  inline decisions rest on them.
- The reloads a join needs on the path that skipped a block come out in one cyclic order, and only the starting point moves. In
  Draw_Depth_Antialiased_Line's first loop the three are z, the alpha pointer and the depth pointer: the image starts at z, the
  draft at the depth pointer, and a third state starts at the alpha pointer. Every one of about 300 variants that kept the frame
  slots gave one of the three rotations and never another permutation, so a difference of this kind is not a statement order and no spelling of the three
  variables reaches it: their declaration order (18 forms), the steps folded into the wraps, the tail's statement orders (28), the
  compare's operand order and the loop top's read order all leave it.
- What moves the start: one constant new to the function (a table bound written 257, or the row step's threshold in the same loop)
  moves it one place; two or more new constants at once put it back; a float narrowing in any loop (subsets of up to four) does
  not move it; the doubled count as a named local moves it one place from the image's start whatever its scope (17 placements, 8
  spellings: one code) as long as it lies outside the `if (dx > 0)` block, and inside the `if (adda > 0)` block it is the
  inline form again. Taking the doubled alpha delta out as a variable (all four uses written 2 * abs_adelta, as the sibling
  routine writes its zdelta) gives the image's start and moves the frame. The other loop heads' operand picks move with the same
  levers but not in step, so the state is not a count modulo anything; it reads like a candidate list whose order depends on what
  else is in it. Record such a tie as the rotation and the levers that move it, and do not spend statement orders on it.
- A copy written as the save and its step in two statements is not the copy with a stepped cursor: `memcpy(dest, ...); dest++;`
  moved the frame of Extract_Compressed_Events by four bytes against `memcpy(dest++, ...)`, and so did `*dest++ = value`. When a
  bank steps a cursor inside a call's argument, keep it there.
- A named difference with three uses and with four are two allocations (Draw_Tiles: `int diff = height - level;`). The image tests
  the difference where the text must test the operands to stay at three uses; the fourth use, written as the variable or as the
  expression again, returns the earlier allocation with a larger frame. The compiler counts the value, not the name.

## A bank's companion bodies are part of the bank; a member-address web and an expanded constructor can be one state; a sibling's exact text is the control for a web the twin could not close (found in the rebuild (lane F88, high))

Found in the rebuild (lane F88, high); no row landed, two drafts moved by structure. walk WalkLocomotionClass::Movement_AI 0x71E220 went from
178 to 61 instruction lines (3,509 to 2,999 B by position, 119 of 119 calls in order, 1,505 = 1,505 instructions, frame 0x38); mapgen
MapRegionClass::Split_Region 0x56EF20 went from 183 to 17 lines (56 to 59 of 59 calls, the image's 4,012 B bound, frame 0xA0; 1,285 to 1,603 B
by position), with three exact companion rows retexted and every exact mapgen row still exact. Lane tools in build/r/f88 (removed at hand-back;
copies in private/dossiers/fable/f88_tools): vr.sh / vm.sh / vt.sh (one named variant of a scratch copy, one measure line with the web state
and the constructor call count), hy.py (two sibling bodies cut into regions and recombined), mv.sh (a variant of an exact sibling), dc.sh.

- Port a bank's companion bodies with it and check the whole unit. The Split_Region bank also carries Get_Region, Increase_Height and
  Grow_Water_Region. Get_Region indexing RMGCellData itself (not through Get_Cell_Data) is the whole of the gain: the accessor is then too
  heavy for the nested share inside the two Increase_Height expansions and ~MapRegionClass also stays out of line, as in the image (86 lines
  and 4,128 B with the Split_Region text alone; 17 and 4,012 with Get_Region). That one line flipped two exact rows, and each had an answer in
  reference text: Grow_Water_Region wants the bank's body (its own two deletes for Delete_Forest_Search, the bounds test spelled out for
  Is_Point_Within: 213 B, then 1,512 B with only the deletes, exact with both), and Create_Region_From_Cell (99 B: Cell(0,0) inside its
  Recount_Cells expansion called out of line) wants ra2-decomp main's Recount_Cells, which declares `Cell empty_cell` and stores its two
  members, so there is no constructor site. Lane O39 had moved Get_Region to the accessor form for Grow_Water_Region's budget; the bank
  moves both back together. Not taken: Increase_Height(int), since the image's symbol has a char and the text reads the same either way;
  Delete_Forest_Search stays for Place_Forest (34 B off without it). Create_Urban_Area (count-sensitive, parked) reads the same before and
  after (1,341 B by position, 7 lines).
- This root sits on the edge of its budget: `i = i - 1` for `i--` in one loop header turns two calls (4,080 B). Loop spellings are tried
  with the call list in view.
- Split_Region, what is left (the bank records the same for the twin): the new_regions loop reloads i at its top past a jmp and keeps
  the region in eax; the draft keeps i in eax across the back edge. The cells loop just above forwards i in edx across its back edge in
  both, so i is not address-exposed; the two loops differ in which web the latch's decrement belongs to. Tried without change: the region
  declared in the loop (frame 0xA8), `--i`, `!(i < 0)`, the index through a pointer, the declaration order of i, j and region, `int i`
  without the initialiser; a second counter or a named index turn the call list.
- Movement_AI: the refreshed bank ports whole (the zone guard first, guard returns, one IsNewNavCom store at the end, `bool moved` tested
  twice, a named `CellClass & next`). No name was missing: the expansion's IsInPlayfield is this tree's IsLocked, and Cell::As_Coord,
  ObjectClass::Distance(Coord) and DirType exist. What is left is the twin's own residue: &DestinationCoord is held in edi from the first test
  through the MOVE_TEMP and MOVE_MOVING_BLOCK arms, where the image holds it in esi to the end of the path block, reads the members
  directly in the MOVE_TEMP arm and takes the address again at 0x71EC9E; that also keeps edi from the second Adjacent_Cell sum.
- That web and the point constructor at the first Adjacent_Cell site are one state in this text. Every variant measured is either (address
  held throughout, constructor called at 0x71E929: the image's call list) or (the image's three short webs, constructor expanded, 118
  calls). Root weight moves it one way (mech.cpp's named `Cell exit` and `Coord offset` together in the tube block, five or more probe
  locals, a guard statement ahead of the first test) and one trailing inline site moves it back, both at once. So the web is not a
  common-subexpression decision: it is register pressure at the Adjacent_Cell sites, and the image has the pressure without the expanded
  constructor. `Map[LinkedTo->Get_Coord() + AdjacentPoint[dir & 7]]` at the second site gives the image's size (4,967 B) and its three
  coordinate loads ahead of the table's, with the address still held (87 lines); that site is the next read.
- An exact sibling is the control. mech.cpp's Movement_AI is exact here and its image has the same three short webs, so the compiler
  makes them from natural text; its body compiled inside the walk class keeps them, and regions of the two bodies recombined (hy.py)
  place the cause in weight, not in one statement. Sibling spellings that changed nothing: `int dist` ahead of the test with the (int)
  cast, `Cell dest = DestinationCoord`, `TryTryAgain != 0`, the cell as a pointer, Cell_Object(Point2D(0, 0), false), As_Cell() for the
  conversions.
- Draw_Tiles(Cell) 0x6A8560 stays at 11: the difference incremented in place for the middle column, a named middle difference, a nested
  test of the difference and the difference written out again in the outer test are all the four-use allocation (513 to 549 B).

## A coupled pair of states is tested for which one drives the other; a budget edge is found with one assignment; frame slots read the allocator's order and ignore declarations (found in the rebuild (lane F89, high))

Found in the rebuild (lane F89, high); no row landed and no draft changed. walk Movement_AI 0x71E220 stays at 61 lines, mapgen Split_Region
0x56EF20 at 17, map Set_Map_Dimensions 0x5484E0 at 590 by position (its bank ported whole in scratch: 34 lines against the tree's 29). Place_Forest
0x585DC0 takes `[reference-borne]` for Delete_Forest_Search. Lane tools in build/r/f89 (removed at hand-back; copies in
private/dossiers/fable/f89_tools): lane F88's set, vs.sh (a Split_Region variant with the slot-aware line count beside the blind one), sl.py (frame
slots paired over the matched instructions, image slot > draft slot per variable), mp.sh / vp.sh (Set_Map_Dimensions), v_bankrobin.cpp.

- When two differences always flip together, find which drives. In Movement_AI the address web of &DestinationCoord and the point constructor at
  0x71E929 were recorded as one state. Replace the first Adjacent_Cell site with a plain copy (a control that has no constructor there) and add the
  statement that flips the pair: the web stays whole. Put a call back between the two sites with the constructor expanded: the web stays short.
  So the expansion at the first site shortens the web, not the other way round and not a third count, and the image (short web, constructor
  called) has a second cause this text lacks.
- In that control the held address sits in esi, the image's register at the top; the draft holds it in edi because the adjacent-point table
  pointer, live across the constructor call from the first site to the second, has esi first. The image has the table pointer in esi and the
  address in esi before and after it, so its address web ended before the table pointer's began (read from the control; the allocator's rule is not proven).
- The budget edge has a direction and a size. Here more root gives more expansion: one assignment (`LinkedTo->CurrentTube = LinkedTo->CurrentTube
  + 1;`) anywhere, even in the other arm of the function, or one conditional call anywhere, even as the last statement, expands the constructor;
  a bare call statement, a conditional store and a named local for a temporary do not (the named local gives the same bytes at five places).
  Measure the edge with one assignment and one conditional call before reading any variant: on such a root every probe that adds weight reports
  the flip, not its own effect, and lane F88's "root weight" levers (two named locals, five probe locals, a leading guard) were all this.
- With the web short the top, the MOVE_TEMP arm and the MOVE_MOVING_BLOCK arm are the image's; the hunks left are the path dispatch (0x71E69E on)
  and the two sites. The next read is therefore not the web but what else keeps the constructor out of line on a root this heavy: an inline site
  the draft has written out, looked for from the dispatch to the second site.
- Not the cause, each measured: another expansion of operator!=, As_Cell or Is_In_Same_Zone on another Coord between the top and the MOVE_TEMP
  arm (the web is not ended by a callee's parameter being bound again); the archive's unnamed `Map[Adjacent_Cell(...)].IsUnderBridge` test (103
  lines) and its visual_cell / visual_coord locals (191, frame 0x3C); Center_Coord().Distance_To for Distance (same bytes).
- Frame slots do not follow declarations. In Split_Region five orders of `i`, `j` and `region` and two orders inside the spread loop give the same
  bytes; statement order does move them. The slots are packed by lifetime, several variables to a slot, so their pairing shows which variable the
  allocator took first: the image pairs i with spread_count (0x2C), the new_regions loop's region with nodes (0x3C) and the cells loop's region
  with target_count (0x40); the draft pairs both regions with spread_count (0x14) and i with nodes (0x3C). The image treats the two loops' regions
  as two values and takes the second ahead of i, which is also the loop top's difference (the region in eax, i reloaded). A region declared in a
  loop gives the two slots and one variable too many (frame 0xA8). Read sl.py's pairs before spending spellings on a loop top.
- Split_Region's root is on its edge as well: the Discardable test written on new_regions[i], ahead of the assignment or after it, turns the call
  list (61 calls). `if (!region->Discardable) { ... }` for the `continue` is the same code.
- A bank's residues are not the tree's. Set_Map_Dimensions' bank (`_robin`) ported whole has the image's top (the cellcount store ahead of the
  branch, `test esi, esi`) and no short copy at +0x12C, two of the tree's three residues, and brings the twin's own tie (list->X in dx for cx)
  with 9 bytes more; the tree's differences applied to it singly are equal or worse. Neither text dominates by parts, so the port stays in the
  dossier and the label keeps the tree's text.
- A single-use file-local helper is looked up in every reference before it is called coined: Delete_Forest_Search is ra2-decomp's (since
  2026-11-02, its Place_Forest matches through it) and mischa85's, so Place_Forest is `[reference-borne]`, with the helper in twin_helpers.csv.

## A budget window is measured with dead locals before any spelling is judged; trailing stores keep the order their statements were written in; a common value's uses are counted after sharing (found in the rebuild (lane F90, high))

Found in the rebuild (lane F90, high); no row landed and no draft changed. tactical Draw_Tiles(Cell) 0x6A8560 stays at 11 bytes by position (8
lines), queue Extract_Compressed_Events 0x6282D0 at 36 (two stores), walk Movement_AI 0x71E220 at 61 lines. About 1,700 measured variants. Lane
tools in build/r/f90 (removed at hand-back; copies in private/dossiers/fable/f90_tools): lane F89's set, ft1.py to ft20.py (tactical variant
tables for qrun.py: the elevation block as a product of four spellings, the two projection sites, weights), fq1.py to fq5.py (queue), wv.sh (walk).

- Measure the budget window first, with dead locals, and only then read a variant. Draw_Tiles(Cell) has the image's call list (the absolute
  projection called at the first site, expanded at the second with Rectangular_To_Isometric and Z_Lepton_To_Pixel called) over a window of at
  least seven units: the bank text sits on its lower edge (one `!draw` for `draw == false` puts the point constructor out of line, 11 calls),
  one to six dead `int probe = 0;` locals at the top change no byte, eight expand the absolute projection at the first site (12 calls).
  `draw == false` against `!draw` is one unit and `x = x + 1` for `x++` gives it back; neither moves a register. A probe ladder
  (-3 to +40) beside every structural variant separates a budget state from the variant's own code: lane F87's "800 and up" for the other
  forms of the projection sites were budget states.
- The first site calls and the second expands because of the pending sites (the /Ob2 rule's N_i), so the forms after the projection count.
  Forms that give the image's bytes at their own weight: first site `basecell->Draw_It(screen - Point2D(ISO_TILE_PIXEL_W / 2, 0), ...)`
  at +16 (not at +10), `Point2D pixel(screen.X - ..., screen.Y)` at +3 to +6, the same as a temporary argument at +6 to +10; second site
  with a named `Point2D left = pixel - Point2D(...)` at -1 to +3. TibSun's `pixel.X -= 30` at the second site has no pending site and
  expands everything at both sites. So the image's text is heavier than the bank's by its own forms, and the bank's member-wise first site
  and `draw == false` are one composition of that weight among several.
- The elevation block has two states. A (the image's but one compare): draw in al, height in edx, the cell pointer spilled, Elevation read
  from the cell three times. B: Elevation shared into a new frame slot (frame 0x48), the cell pointer in eax, Height read again at each
  use. A product of 3 x 5 x 5 x 9 spellings of the four tests (479 measured) and 240 of TibSun's `overlap` form says: A exactly when the
  height difference has three uses after sharing. A written `height - level < 0` shares with the named difference and counts (B); a written
  sum (`Elevation + height - level`, any association or operand order) is reordered to Elevation - level + height, does not share and does
  not count. Three texts reach A: the bank (difference in the second outer operand and both middle tests), the difference in both outer
  tests and the first middle test (38 bytes: the image's `test ecx, ecx`, the middle sum wrong) and the difference in the first outer and
  both middle tests (17 lines: `test ecx, ecx` right, the outer sum wrong). The image has four uses in state A, which no spelling of the
  block gives: not TibSun's `level - 1` reading of the same tests (its text maps onto the image's constants one for one), not the
  difference declared beside height, not Height read from the cell at each use, not one more use of height (mixed states, frame 0x48).
  TibSun's structure with `overlap` (the image's `mov al, [home]` reads as `draw = overlap`) holds Elevation in al and draw in cl at
  every weight in the window (best 295), so the bank's structure stays.
- The second residue is not text of the helper and not a count. The result pointer of Rectangular_To_Isometric goes to ecx (image edx,
  which lets the load of coord.Z into ecx float up) under 19 texts of Coord_To_Pixel_Absolute(Coord) (declare then assign, a reference
  or a copy of the result, the lift as a local before or after the divisions, one return expression, coord.Z read into a local right
  after the call), a fresh Coord or a temporary at the site, 1 to 32 new declared types ahead of the function and 1 to 6 dead locals. A
  local copy of coord.Z ahead of the call is folded to zero, so the image reads Z after the call. The tree's other helper
  (World_To_View_Pixel) at the site never gives the image's call list.
- queue Extract_Compressed_Events: the stores left at the end of the new-run block come out in the order their statements were written.
  Over 120 orders of the six statements the trailing stores of numunits, of the first four bytes of Whom, of units and of dest keep
  statement order wherever they are all deferred; the image's order (numunits, Whom, units, dest, the count table) is TibSun's statement
  order (count, numunits, then the copy), and the second loop of the image has the same order (count, numunits, Whom, its byte). The
  register evidence says the opposite about the loads: count is incremented in edx and numunits then takes dl with src already in eax, so
  the read of *src is ahead of both. A text with the read first and the four-byte store after the decrement is what is missing; every
  whole-statement order has one or the other. The frame decides the rest: only the bank's shape (the event assigned first, saved through
  `memcpy(dest++, &event...)`) keeps 0x9C; saving from the packet first loses eight bytes (0x94) and 220 lines in every order, with
  `dest++` as a statement or inside the copy. The count table's store anywhere but last: best 78. `--numunits`, `numunits -= 1`, a comma
  pair with count: the same bytes; a chained assignment or a nested memcpy: frame 0x98.
- walk Movement_AI, read only: the held address is one of two address temporaries. &HeadToCoord sits in ebx through the whole function in
  image and draft; &DestinationCoord is in the image a register only where an out-of-line call takes it (Is_In_Same_Zone at the top and
  in the MOVE_MOVING_BLOCK arm, each with its own lea) and the MOVE_TEMP arm reads the three members from ebp. With it gone edi is free
  and the image uses it as a fifth register at the second Adjacent_Cell site (Z) and in the MOVE_TEMP subtraction, so those hunks are
  effects. `LinkedTo->Get_Coord() + AdjacentPoint[dir & 7]` written at the first site gives the two leas with the constructor expanded
  (118 calls, 66 lines), the same coupled state as lane F89's; with lane F88's form at the second site only, one more assignment does
  not flip it. The tube block's `rep movsd` does not explain it (the draft's web already steps round it, liveness follows the paths).

## An address-taken parameter's loads join across paths that have no call or pointer store; a fill written as a loop sets its destination first; a draft's frame groups show the order its locals were taken in (found in the rebuild (lane F91, high))

Found in the rebuild (lane F91, high); no row landed and no draft changed. ownrdraw Control_Proc 0x5EE460 stays at 329 lines (6,160 by position,
measured without its stand-in specialization), Combo_Proc 0x5F4BA0 at 86 by position (37 lines). About 290 measured variants. Lane tools in
build/r/f91 (removed at hand-back; copies in private/dossiers/fable/f91_tools): lane F85's set, fa.py (a /FAs listing of one function: the
compiler's own name for every frame offset), sgroups.py (which locals share each frame slot, from that listing), sw.py (a slot's loads and stores
with the push depth removed), dq.sh / bq.sh (a variant measured with dict.h's early exit deleted as a diagnostic, or as it stands, with its slot
groups), dp.py / dpc.py (declaration-count ladders), st.sh (which of the two head states a compile is in), pm.py (lane F85's probe map), v1.py to
v17.py (variant tables for vv.py).

- Control_Proc's head exchange has a named cause. `window` is passed by reference to the two table lookups at the top, so it lives in memory and
  every later use loads it. Loads that can reach each other along a path with no call and no store through a pointer are treated as one value.
  The tail's first statement after the last removal, `GetWindowLongA(window, DWL_DLGPROC)`, loads `window`; the removal's `entries == 0` exit
  gives a path with no call from the head's loads (Get_Record's argument, the arm tests) to that load, and with them joined the head takes the
  draft's allocation (zero in ebx, the record in esi, the constant 1 from contains()).
- Measured, each as a single edit that leaves the rest of the function the image's (9 to 30 lines, all of them the edit and unbound statics;
  the volatile form 37):
  a call that takes no `window` argument ahead of that load (`GetFocus()`, `SetFocus(NULL)`, `IME_Cancel_Composition()`, in the block, after the
  removal or just before it), a store through the record ahead of it (`data->Reserved_2C = FALSE`), the argument read from another object
  (`(HWND)key.Window`: 7,252 B, one instruction off), or the load made volatile. Not turning it: a call that takes `window`
  (`SetFocus(window)`, `IME_Service_Message(window, ...)`: the load precedes the call), a store to a global, a read of a global with an exit, a
  copy (`HWND dialog = window`), a reference, `*(HWND *)&window`, a by-value inline helper for the test (with the removal still expanded it
  compiles to the draft's bytes), the two tests in the other order. This is what lane F85's diagnostic and ra2-decomp's "one extern call on the
  stretch" both measure; the call need not be extern or direct, it must only come before the load.
- The image has that load at 0x5EFD8C with nothing ahead of it, so its source differs in a way that leaves no code. Not found. Statements
  that leave no code do not cut the path either: an empty inline call (it counts as a site and puts the removal out of line), `memcpy` of
  length 0, a store of a member to itself, `|= 0`, a dead struct copy, a dead local array store, a store through a pointer to a local (folded
  before the paths are read). Declaration counts do not turn it: 1 to 65 `struct` lines ahead of the function and 1 to 66 dead locals give
  small reload-order changes (7,248 B at 8, 13, 19, 22, 24, 26 lines; the function has count-sensitive reload sites of its own) and, from 43
  locals up, other inline decisions, never the exchange. TibSun's forms (the `in_focus` local, `processing` ahead of the removal, a separate
  `topwindow`, `destroyed`), the wrapper returning char, the one-argument remove and a conditional on the wrapper's result compile to the
  draft's state.
- Next read for the exchange: a statement between the last removal and the first `GetWindowLongA` that is a call or a pointer store when
  the paths are read and is gone afterwards (Combo_Proc's fill below is one such case of text the listing does not show), or a second name
  for `window` at that one site that reads the parameter's own slot.
- With the exchange set right by any of those edits the low frame slots still differ, and the pairs say how. The image's groups are
  {result}, {call_proc, the set-top index, owner}, {the set-top found, the destroy arm's scan, the tip text, child}, {specific_proc, target};
  the draft's are {call_proc, found, child}, {index, scan, text, owner}, {specific_proc, target}. Under the frame model (most references
  first, the newest slot that fits) the image took them in descending reference order (owner 7, child 6, text 5, found 4, index and target 3,
  scan 2). The draft's groups come out only if they are taken in source order (found, target, index, scan, text, owner, child). So the
  draft's locals reach the frame pass with equal weight, or in another list, and a declaration or scope form is the likely difference;
  `owner` and `ownerdata` at function scope, as the archive has them, cost four bytes of frame and are not it.
- A /FAs listing names every frame offset (`_found$81673 = -860`); read slot groups from it, not from store patterns. Pass an absolute
  `/Fa` path: the compile runs in a temporary folder.
- Combo_Proc's fill is a loop. `for (int i = 0; i < 50; ++i) data->ItemColors[i] = -1;` (RobinDigitalPro/ra2-1001-decomp's text for the
  1.001 twin) is turned into `rep stosd` with the destination set first (`lea edi` ahead of `mov ecx, 0x32`), the image's order; `memset`
  sets the count first in every state and spelling (-1 for 0xFF, `&ItemColors[0]`, the statements exchanged). With the loop, the held line
  height and one record reference at case 0x4DD the whole subclassed case is the image's instruction for instruction, in a frame eight bytes
  short (the third state).
- The loop moves the draft's state, so it is not adopted alone: loop only is lane F85's third state (frame 0x2b78, 6,928 B, 305 lines);
  loop and hold is the exchanged state (6,912 B, 349 lines) for every loop shape (a block-scoped `int i`, `unsigned`, a counter in `wparam`
  or `lparam`, a pointer cursor, the statements exchanged) and every hold (the accessor, a local, the comma form, Robin's conditional).
- What the probe stores matters. On loop and hold a record store of zero (`data->Reserved_1D8[0] = 0`) gives the exchanged or the third
  state at all 24 case tops; a store of 1 gives the image's state at the tops of CB_GETCURSEL and WM_LBUTTONDBLCLK (51 and 53 lines: the
  store, the two sites below and the tables its bytes move) and nearly at WM_DESTROY (78), and the third state at 0x4DD, 0x4F1, 0x4E8 and
  most others. A zero store is also a use of the zero register (the result's edi at entry), so a probe of zero measures two counts at once;
  probe with a non-zero value. In that state the hold, the fill order and the subclassed case are the image's and two sites are left: the
  dropdown clamp (parent bottom in eax, `sub eax, ecx / mov esi, eax` for the image's `mov esi, ecx / sub esi, eax`) and the surface reload
  after the blend loop, one line early. The cases where the store works have no record reference of their own ahead of their first call
  (or, CB_GETCURSEL, one read), so the missing unit is a record reference early in a case, not a use anywhere; no natural one was found
  (the flag as a member or a reference, all three heights through the accessor, the redundant `result = 0` of the button-down case
  taken out: other states).
- The bank's cases 0x4DD, 0x4F1 and 0x4E8 are the draft's text word for word (banked-forms 41d009df; ra2-decomp's main has no body for the
  handler), and the image's code for them is the draft's, so no record reference is written differently there.
- Not moved in Combo_Proc: the dropdown clamp under eight spellings (named bottoms, the sum's operand order, `height = limit; height -=
  bottom`, the test turned round: the same bytes); the flag at +0x1C read as a member in place of the memcpy pair (the same bytes); the
  comparison with its operands exchanged (the call is still evaluated first); `LineHeight != SendMessage() - 6` (other code); 1 to 33
  `struct` lines ahead of the function (the same bytes each time: none of its four sites is count-sensitive).
- All four of Combo_Proc's sites touch edi: the hold borrows it from the result, the fill takes it, and the reload after the blend loop is
  the surface coming back to it. In the exchanged state the hold borrows the result's register as well (ebx there), so the hold always
  takes the result's register and the exchange is which of the record and the result is taken first.

## The memory-load lens does not reach an exchange between two register variables; an extra use of one parameter turns a pair only in some case arms; a zero register is not made by zero constants, zero-valued locals or a count (found in the rebuild (lane F92, high))

Found in the rebuild (lane F92, high); no row landed and no draft changed. netshare Net2DecodeGameopt 0x5C3FF0 stays at 309 lines (7,828 by
position), ldprgmgr LoadProgressManager::Draw 0x535BF0 at 134 lines (1,092), netdlg2 MPlayer_Host_Dialog_Proc 0x5BEFE0 at 61 B, tactical
Draw_Radial_Indicators 0x6AC420 at 59 lines (820), ownrdraw Control_Proc 0x5EE460 unchanged; walk Movement_AI 0x71E220 was read, not measured.
About 150 measured variants. Lane tools in build/r/f92 (removed at hand-back; copies in private/dossiers/fable/f92_tools): g.sh (one measure of
any unit's guarded function from UNIT, ENTRY, SYM, OPENF), fag.py (lane F91's /FAs listing for any unit), site.py (one variant per occurrence of
a text inside one function), multi.py (several occurrences at once), var.py (a variant from a Python list of replacements, which avoids shell
quoting), and the variant lists.

- Lane F91's lens (a memory value's late load joined to its early loads along a call-free path) was applied to each row first. It names a
  cause only where the exchanged value is one that lives in memory. In four of the five rows the exchanged values are register variables or
  constants, and the memory value the function has is a consequence, not the driver:
  - Net2DecodeGameopt: `string` is the memory value (`_string$` in the listing) and `token` its register copy. In the image every
    `free(string)` that sits at a join after an arm that reused the copy's register reads the slot into a scratch register (edx, ecx, eax)
    and the block is repeated per arm (three copies in the Z cases, two in the campaign case, 16 free calls); the draft reloads the slot into
    the copy's callee-saved register and shares one block (14 calls). That looks like the lens, but it is not the driver: `free(NULL)` at each
    of the 11 sites one at a time and in seven groups, a call on the Z default path, and one to six more `token` references leave the order.
    With lane F71's probe (the map-state case's sender replaced) the image's three copies come out of the draft's single statement, so the
    repeated blocks are the compiler's and follow the order.
  - MPlayer_Host_Dialog_Proc: message and lparam are both loaded at entry and held; nothing takes an address.
  - LoadProgressManager::Draw and Draw_Radial_Indicators: the exchanged value is the constant zero.
- netdlg2 MPlayer_Host_Dialog_Proc: the pair turns with lparam only, and only in some arms. One extra use of lparam placed first in each case
  arm in turn (a call, `Limit_Name_Text((HWND)lparam)`, or a store, `Seed = lparam`: the same map with both) gives the image's registers
  from WM_NCHITTEST, WM_PAINT, the top of WM_COMMAND, the set-up case (first or last statement), the scroll case after its lock test, 0x49B
  and 0x4E9, and leaves the draft's from WM_DRAWITEM, WM_DESTROY, every inner command case (IDCANCEL, 0x411, 0x540, 0x588, 0x6A1, 0x6A2,
  0x5AA, the inner default), the scroll case ahead of its lock test, the outer default, 0x4EC and WM_ERASEBKGND. The same probe with wparam,
  window or message turns nothing. So it is neither a count of lparam's uses (none and two in the set-up case both give the image, one does
  not) nor the kind of use. The import pointer of the scroll case (SendDlgItemMessageA, three calls) takes edi in both states: with the
  image's registers it shares edi with lparam, in the draft with message; the low word of wparam, pt.x and the 0x4E9 id always share
  message's register.
  The same bytes as the draft (copies fold before the registers are chosen): `request` written as a cast of lparam at every use, a copy
  of message for the switch, a copy of lparam for the coordinates, `POINT pt = { LOWORD(lparam), HIWORD(lparam) }`, `message` for the constant
  in the set-up call, the top test as a switch, a local for the low word of wparam (other code, 64 lines).
- A register order is read against a fixed preference before a use is counted. With window in esi and wparam in ebp in both states, the
  image gives lparam edi and message ebx. If esi and edi are taken before ebx, lparam chose ahead of message in the image and after it in
  the draft, the opposite of what the prologue's load order suggests.
- tactical Draw_Radial_Indicators: zero is not a register candidate at all in the draft's text. With the count out of the way (a constant
  loop bound) and the centre's Z a constant as well, ebx is free through the first half and still no zero register appears. It is not made
  by: two more calls with three `false` arguments each in the placement block; two more function statics with zeroing constructors; the colour
  default-constructed and then assigned; a zero-valued local (`bool` or `int`) passed as the last argument (it folds: the same bytes); the
  second loop's index initialised at the top of the function with no re-initialisation, with or without a separate index for the third loop
  (the index goes to memory, 68 lines, also with the count and Z out of the way); `if (count > 0)` or `if (count != 0)` around the first
  loop; the first loop as do-while or while (the same bytes). The image's web runs from the top to the last `false` pushed for the ring
  call, after which bx and bl are scratch for the colour copy and the second loop's index is zeroed again. ra2-decomp's text (cfebfc77,
  unchanged since 2026-11-19) differs from the draft in forms lane F53 measured.
- ldprgmgr LoadProgressManager::Draw: the image's zero web is {the surface test after `new`, the rectangle's two stores, the session type
  test, `country == 0`} and the campaign's two NULL stores get a second zero in edi because the picture name takes ebx there; the draft's
  web is {the test inside `new`, the surface test, the rectangle, the session type, the campaign stores} with two zeroings around the
  constructor, and `country == 0` is a test. That is lane F75's order of choice seen from the zero's side, not a second miss.
  RobinDigitalPro/ra2-1001-decomp has a 1.001 text for the function (src/ra2/LdPrgMgr.cpp, open there: a near miss of another build); its
  campaign body under `if (*image != '\0')` with one return compiles to the draft's bytes.
- ownrdraw Control_Proc, the reference check asked for: `(HWND)key.Window` at the tail load is in no reference. mischa85's tail reads
  `GetWindowLongA(window, 4)`, both of ra2-decomp's bank bodies (banked-forms banks/0x00610CA0.cpp and 0x00610CA0_odh.cpp) read
  `GetWindowLong(window, DWL_DLGPROC)` after `Remove_Entry(ctrlmessages, key)`, Robin's 1.001 text is a different draft (gotos, no key
  read), and the TibSun archive has no such function. No reference has a statement between the removal and that call.
  One reading to add to lane F91's: the image itself has a call-free path from a load of `window` to the tail load (the record lookup's
  copy at 0x5EE9E4, its `entries == 0` exit, the 0x4A0 case, the jump to 0x5EFC7D, the removal's `entries == 0` exit, 0x5EFD8C), so the
  rule "loads joined along any call-free path" cannot be the whole rule: in the image that path exists and the loads are not joined. The
  inline lookups bind `window` to a by-value parameter that is copied to its own slot (0x70, 0x24, 0x20 in the image), and the tail
  reads the parameter's slot itself.
- Measure a probe in both kinds before reading it: a call and a store gave the same map in netdlg2, which rules the call out as the cause.

## A call left inside an expanded predicate is the divided budget at work, and the image names the predicate's levels; a three-term sum's order turns with the symbol count in steps of 32 (found in the rebuild (lane F93, high))

- ownrdraw's family of three (Is_Tested_Control 0x5E0760, Enable_Animated_Control 0x5E4780, Adjust_Control_Position 0x5E9410): each has
  the same first test, 31 dialog kinds compared in place, then a call to Is_Listed_Kind 0x5E0DA0 (17 more kinds), then `id == 0x694`.
  Earlier lanes read the call as a function that would not expand (a pragma or a declared-only second name made it a call; both refused).
  The image says something else when every expansion of the two lists is located (search the image for `cmp reg, first; je; cmp reg,
  second` of each list): the 17 kinds are expanded in five functions (OwnerDraw_Control_Height, _Kind, _Flags, Is_Owner_Tested_Control
  and Adjust_Control_Position's second test, where they stand alone) and called in three, and in Adjust_Control_Position both happen in
  one function. One function, called in one test and expanded in the next, is the /Ob2 rule's divided budget: the first test is an inline
  predicate `Is_General_Kind(kind)` = `Is_Common_Kind(kind) || Is_Listed_Kind(kind)`, and what is inside an expanded callee is decided with
  (root budget less the callee's size) / (inline sites from this one to the end of the caller). Is_Common_Kind (about 177 units) fits and
  Is_Listed_Kind (about 95) does not when the quotient lies between 177 and 272. Alone at the root the same call sees the whole budget.
- The window is narrow and is set by the sites the function really has. Is_Tested_Control: exact with exactly three predicate sites after
  the first test out of {Is_Flag_Control_B, Is_Quick_Control_A, Is_Quick_Control_B, the 40-id list}; with two Is_Listed_Kind expands, with
  four Is_Common_Kind is refused (empty probe sites after the old text gave the same window, four to six). Enable_Animated_Control has
  more sites of its own (Kind_Test, Is_Plain_Control twice, Is_Owner_Tested_Control, Is_Default_Button, Set_Control_Disabled): exact with
  {0x468 list, flag}, {0x468 list, quick B}, {0x468 list, quick B, flag} or {0x71c list, flag} of sixteen arrangements, and never with the
  40-id list as a predicate. Adjust_Control_Position: the image's calls, frame and size with Is_Quick_Control_A and the 0x468 list as
  predicates (one byte left, a compare's operand order). The set that serves all three uses each predicate wherever its list stands.
- An inline predicate in an `if` behaves as a named bool: `bool c4 = <list>; if (c4)` and `if (Is_Extended_Option_Kind(kind))` are the
  same bytes, and both differ from the list written in the `if`. A draft that needs a named bool for a list is asking for a predicate.
- Referenced probe locals (`int p; p = 0;`) are not neutral for an inline question: they add to the caller's size, the root budget is
  twice that size, and three of them were enough to expand Is_Listed_Kind in Adjust_Control_Position. Unreferenced locals (`int p;`) add
  nothing to the budget and still count as declarations for the rows after the function.
- OwnerDraw::Trackbar_Proc 0x5FB270 reads the number of declarations ahead of it in the unit, locals of earlier functions included (two
  frame slots exchange, 8 B). Taking Enable_Animated_Control out of its guard turned it; one more inline function, one more prototype, two
  to five `struct P;` lines or two to four unreferenced locals in Enable_Animated_Control turned it back, and one fewer predicate turns it
  again (count_watch in units.json). A unit's guarded drafts are part of the count the rows after them see.
- techno Fire_At's flak sum (the image squares Z, X, Y; the draft X, Y, Z): every order VC6 gives a three-term sum of this kind is a
  rotation of the written one (X, Y, Z; Y, Z, X; Z, X, Y), here and in the rows that carry Length_YZX. With referenced locals at the top
  of Fire_At the order is X, Y, Z from +0 to +28, Y, Z, X from +32 to +60 and X, Y, Z again from +64: it follows the count in steps of
  32 and not inside a step, where lane F60 looked (1 to 64 for the image's order only). With four more float lengths ahead of the block
  the rotated site moves one length earlier per step of 32. Z, X, Y came out at no count from +4 to +260, and the rest of the function is
  the image's only at +0 to +8 of each 32 (period 32, lane F60), so the two conditions meet where the sum is Y, Z, X (+32 to +40) or
  X, Y, Z. The draft's radial angle divided two pi where the image divides pi (corrected in the draft).
- Count the other project's attempts before calling a row untried: XSurface::Draw_Ellipse has one line in this tree's logs and eleven
  sessions (1,432 compile checks) in ra2-decomp's data/attempts.csv for the identical twin; the attempt table (private/dossiers/fable/
  f93_attempt_counts.md) carries both counts.
- netshare Scenario_DlgProc, the same rule read as shares: three copies of one list helper come out differently in the image (constructor
  expanded and Clear called at the first and third, constructor called and Clear expanded at the middle one), which says Clear is charged
  and gives the order of the three shares. A helper body written in the start case in place of its call (Select_Scenario_Index or
  Enable_Random_Scenario) gives every call but the middle pair with no empty site; a nested helper around the middle copy overshoots.

## A cached constant is decided by the return structure; a list helper's share states can be read off with il_lab; a compare's evaluation order follows a call on the first arm's path (found in the rebuild (lane F94, high))

Found in the rebuild (lane F94, high); no row landed and no draft changed. ownrdraw Init_Control_Animation 0x5E8130 measured at 779 by position
with the image's call list (was 995 in lane F57's held form), Adjust_Control_Position 0x5E9410 stays at 1 B, netshare Scenario_DlgProc 0x5C69E0
has the image's whole call list under probes that say what the text lacks. About 450 measured variants. Lane tools in build/r/f94 (removed at
hand-back; copies in private/dossiers/fable/f94_tools): lane F93's set, calls.py (the call-list diff with full symbols, register calls
included), gen.py (Init_Control_Animation bodies from four structure axes), artm.py (a callee's text variants with il_lab size and its own
row's state), nsum.py (the inline decisions of the three list copies as one string), nsrun.sh, the variant tables.

- ownrdraw Control_Animation_Art 0x5E1820: lane F57 reached the auto-inline limit (174 units) only with unbraced ifs, a probe. The natural
  spelling `else if (kind == 0x103 && id == 0x72b)` in place of the nested `else if (kind == 0x103) { if (id == 0x72b)` is 174 units with
  the helper's lookup through Get_Record (182 before), keeps the function's own row exact (the compiler threads the second test) and gives
  Init_Control_Animation the image's 29 calls. Measured beside it: one result variable assigned in each arm 184, every arm nested 188, a
  switch 168 and the two chat kinds joined 154 (both turn the row). When a non-inline callee is a few units over the limit, try the
  conditions joined with && before any brace or statement form.
- Init_Control_Animation, the register state (lane F57's wall): the image keeps zero in ebp from the first lookup and the constant 1 only
  in eax for the two stores of the typed-text branch. The held form cached 1 in edi through that branch and had no zero register. Which
  constant is cached follows the return structure: `if (record == NULL) return TRUE;` at the top with the typed-text branch as the if of
  an if/else and one `return TRUE` at the end gives a zero register from the first lookup, 1 in eax and the image's two epilogues inside
  the expanded Control_Typing_Sound (779 by position, 222 lines). The same body under `if (record != NULL) { ... }` with one return, or
  with `return TRUE` inside the typed-text branch, compiles to the held form's bytes (995). Left: zero and the parent exchanged (ours zero
  in edi and the parent in ebp with a home slot stored at the top; the image the parent in edi, zero in ebp, the window given up to the
  helper's id at Is_Animated_Control and reloaded from its parameter slot). Not it, each measured: the declaration order of parent, record
  and animated; a named key; `!record`; the tail as `< 1`; the shape load shared by modes 3 and 4 after the else chain (the same bytes:
  the mode-3 test folds first); `animated = Is_Animated_Control(...)` (the parent goes to edi, but the false arms store 0, which the image
  does not have); content in the dead mode-3 branch as ra2-decomp's bank has for the twin 0x60A5B0 (the call list goes); probe uses of the
  parent (every one changes the import pointer caches too, nothing read from them). The image copies `animated = true; PictureMode = 4`
  into the three return-true arms of the expanded Is_Animated_Control, which says the shape test starts a block of its own; no text
  found for that. The header members lane F57 needed are still the obstacle to putting the form in the tree (patch:
  private/dossiers/fable/patches/f94_ownrdraw_init_control_animation_early_return.patch).
- ra2-decomp's attempts file is worth reading for a near twin even when the twin is unmatched: its bank for 0x60A5B0 (84.0 there) named
  the return structure and the dead mode-3 branch as the two things that move the twin; the first was the lever here, the second does
  not carry over (RA2's call list needs the branch empty).
- Adjust_Control_Position 0x5E9410, the one byte. Read as a reload order, not an operand order: the image is `cmp height, old_height` with
  the right operand loaded first (`mov ecx, [old]; mov eax, [new]; cmp eax, ecx`), ours loads the left operand first in every spelling,
  so `old_height != height` gets the loads and `height != old_height` the compare, never both. The order turns with one thing found: a
  call on the path of the first arm (`if (Is_Extended_Option_Kind(kind)) { if (!Session.Is_In_Game()) y += 1; }`). With that arm's call
  taken out as a diagnostic (the arm deleted, `y += 1` unconditional, or a test with no call) the natural spelling `height != old_height`
  gives the image's instruction, and with any call on that arm's path (before or after the store, Is_In_Game or another function) the
  left operand is loaded first again. Calls in the other arms (the second In_Game arm, `y += 2`, the 0x102, 0xBC and 0x103 arms) do not
  enter. The first arm is the first block in layout order that jumps to the closing test. The image has the call, so its text differs in
  a way that leaves the call and still reads as a call-free first path; not found.
  Not it, each 1 or 3 bytes (the spelling's two states) or a changed inline decision: const, unsigned, LONG and volatile old values; the
  24 declaration orders of the four old values; the 24 orders of the four closing tests (x, width, y, height is also 1); twenty spellings
  of the last compare (negated, subtraction, exclusive or, relational pairs, +0); nine structures of the closing test (moved and sized
  bools, nested ifs, an else arm, early returns); an inline compare helper in six forms; `++`, `--` and `v = v + 1` at each of the eight
  one-step sites; the In_Game arms inverted, joined with &&, under a named bool, as early returns, assigned from the old values; five
  more lists as predicates and three predicates written out; the lookup through Get_Dialog_Type or Get_Data.
  Kind_Of has this function as its only user; ra2-decomp's Get_Dialog_Type(parent), which Enable_Animated_Control already uses, gives the
  same bytes and the same inline decisions (the lookup written direct, a named key or Get_Record expand Is_Listed_Kind: 1,984 B).
- netshare Scenario_DlgProc 0x5C69E0, the gauge. il_lab on Populate_Scenario_List in the unit (160 units) gives the four states of one
  copy by the share its body gets: under 72 the constructor and Clear are both called, 72 to 75 the constructor is called and Clear
  expanded, 76 to 151 the constructor is expanded and Clear called, from 152 both are expanded (the vector's constructor is 80 units and
  Clear 76). The image's middle copy is the second state: its share lies in a window of four units, and the first and third copies are in
  the third state. Other sizes: Get_Selected_Game_Mode 64, Select_Scenario_By_Name 164, Save_Scenario_Name 104; Enable_Random_Scenario,
  Select_Scenario_Index and Select_List_Item_By_Data free at the lab's low end.
- Where the draft's three copies stand, from a spend ladder at the top of the function: the third copy turns first (84 units of budget in
  the tree's text, 36 with lane F93's start case), the middle at about 290 and the first at about 300; a spend or a free site between the
  first and middle copies turns the first before the middle. So the text has one site too many between the first and middle copies (or
  about 100 units of charge too few there) and four to five sites too few between the middle and third.
  Measured as probes on the tree's text, none in the tree: the preview surface read without its accessor (one site fewer between the
  first two copies), five empty inline sites in the 0x4EC case and two to six out-of-line call statements at the top give the image's
  whole call list (constructor, Add and Clear at each copy, Select_List_Item_By_Data called in the random-map case and expanded in the
  start case); with four sites all three copies expand the constructor, with five and no size added the middle copy is one state low.
  Not it: each of Enable_Random_Scenario (either site), Select_Scenario_Index (either site) and Select_Scenario_By_Name written out, in
  all 31 combinations; the population written out in the mode case (everything expands at the root's own budget).
  Next read: which statements between the mode list's population and the start case's are inline sites in the original (the warning
  flag, the list reset, the tool-tip lookup and the current mode are plain statements in the draft), and a reference for the preview test.

## A draft's view struct belongs under its guard; a short block is copied into its jumps only while live code lies between it and its successor; a compare's operand registers follow a call on the first arm's path (found in the rebuild (lane F95, high))

Found in the rebuild (lane F95, high); one draft replaced (ownrdraw Init_Control_Animation 0x5E8130, 1,049 to 778 by position, no header
change), no row landed. About 110 measured variants. Lane tools in build/r/f95 (removed at hand-back; copies in
private/dossiers/fable/f95_tools): lane F94's set, inc.py (every unit whose include closure holds a header, checked before and after a
header edit), v.py (Init_Control_Animation bodies over a file-local view), a.py and pat.sh (Adjust_Control_Position variants with the
closing test's loads printed), n.py and nc.py (Scenario_DlgProc edit sets with the three list copies' inline decisions as one string).

- ownrdraw Init_Control_Animation 0x5E8130, the header cost measured. Lane F94's form with the animation fields as WinData members
  (fifteen declarations in place of two in include/ownrdraw.h) turns six exact rows in five other units, every one of them count-
  sensitive by a few bytes: queue Print_CRCs 0x62A360 (4 B differ; 11,223 B body), sidebar SelectClass::Action 0x6809F0 (4) and
  Reposition_Sidebar 0x6819A0 (2; 4,397 B together), srfcache CachePCX 0x68C600 (9; 1,046 B), startup WinMain 0x68E280 (826 by
  position; 10,076 B) and wonline Draw_Player_List 0x73FEE0 (9; 5,132 B): 31,874 B of exact bodies for a draft. countsens reports the
  three watched rows among them (queue, both sidebar rows) as flipped; map 0x54EBD0 and Trackbar_Proc hold. Run the includer check before
  reading any gain from a header edit: 42 units include ownrdraw.h.
- The members are not needed. One local pointer to a file-local view struct, taken once after the null test
  (`ControlAnimationState * animation = (ControlAnimationState *)record->Animation;`), compiles to the member form's code (778 by
  position against 779, the image's 29 calls) with no header change. The per-use accessor is what cost sites (lane F57); a cast written at
  each use is a third state (971 by position at the image's size, one call differs). The draft in the tree is now this form.
- A struct and helpers that only a guarded draft uses are part of the declaration count the rows after the guard read. With the view
  struct left outside the guard and the two accessors gone, Trackbar_Proc 0x5FB270 turned (8 B) with the guard closed and was exact with
  it open; with the struct inside the guard it is exact both ways. Put what only the draft uses under the draft's guard, and check a
  count_watch row in both states.
- The mode-4 store pair in the return-true arms, the mechanism. VC6 replaces `jmp B` by a copy of B and a jump to B's successor when B
  is a short block that ends in a jump, and B ends in a jump only while live code lies between B and its successor C in layout (ra2-
  decomp's reading for the twin 0x60A5B0, reproduced here: an else arm with one store, falling into the shape test, gives the copy in the
  0x94 arm with the image's call list). Measured as not giving it: the shape test after the chain under `animated &&` (the same bytes as
  the nested form: the test is threaded before layout), the image-mode arm joined into the shape test, the dead mode-3 arm placed after
  the animated arm (it folds first), the tail written inside the else arm with a backward goto, a reset flag in three forms, a named
  result for Is_Animated_Control, the shape load as an inline helper, the image-mode arm placed after the animated arm. An else arm that
  ends in `goto done` and holds live code is not moved between: VC6 copies the tail (the timer test, the SetTimer call and an epilogue)
  into it. The image's false arms jump straight to the timer test, so whatever lay between B and C left no instruction; no text found.
- The copies and the register exchange are separate questions: `else { animated = false; }` (a probe; it also runs the reset for a
  plain control) gives the copies with the image's 29 calls, and the parent is still in ebp with zero in edi (779 by position).
- ownrdraw Adjust_Control_Position 0x5E9410, the byte read once more. Both loads of the last compare always go ecx first and eax second;
  what turns is which operand gets which register. With the Is_In_Game call on the first arm the left operand takes ecx and the right
  eax (`cmp ecx, eax` in either spelling); with no call on that arm the right operand is loaded first into ecx and the left second into
  eax (`cmp eax, ecx`, the image, for `height != old_height`; the mirror for `old_height != height`). With the two arms exchanged
  (`if (!Is_Extended_Option_Kind(kind))` first, 86 bytes of layout away from the image) or the first arm deleted, the new height is loaded
  first in both spellings. So the state follows the first arm that reaches the closing test, not the spelling.
  Not it, each the tree's state or a changed function: `== false`, `== 0`, `!= true`, an empty if with the store in its else, an
  unsigned char result, `y = old_y + 1`, `y += !Session.Is_In_Game()`, one In_Game test around both arms, a named bool for the extended
  kinds, conditional operators for the two steps. Probes that leave the state: a second store on the first arm (x, width or height), the
  call made unconditional.
  Kind_Of measured: taking it out for ra2-decomp's Get_Dialog_Type(parent) leaves the draft at 1 B and turns Trackbar_Proc (8 B) with
  the guard closed; with the guard open Trackbar_Proc is exact either way. Kind_Of stays.
- netshare Scenario_DlgProc 0x5C69E0, the sites between the copies. Read against RA2's own text: Accept_Map_Selection 0x5C71F0 (exact,
  not in TibSun) writes the selected-mode lookup out where the twin's text has a helper. Written out in the mode list's case, the lookup
  is one inline site fewer between the first and middle copies, and Select_List_Item_By_Data expands in the start case as in the image
  (1,124 by position from 1,212; the third copy then expands Clear as well). Swept with it: the lookup written out in the random-map
  case, the tool-tip block as an inline function (one site more between the middle and third copies), Enable_Random_Scenario and
  Select_Scenario_Index written out at either site, 64 combinations. None gives the middle copy's pair (constructor called, Clear
  expanded) with the first and third copies right; the best is lane F93's state again (1,088 by position at the image's 1,920 B, every
  call but the middle pair) with the start case's index written out, with or without the lookup. The tool-tip helper lowers the third
  copy before the middle one (constructor called there). The plain statements between the copies compile to the image's instructions
  as they stand (the warning flag, the list reset, the tool-tip block, the current mode): the 49 differing places are the middle pair,
  the expanded list search and the zero register that follows them. Draft unchanged.

## Loop and update spellings are one code shape; a struct slot shared by two uses is read from the image, not from the frame size; slot-exact line counts do not see a store order (found in the rebuild (lane F96, high))

Found in the rebuild (lane F96, high); no row landed and no draft changed (two guard labels extended). xsurface Draw_Ellipse 0x7746C0 stays at
1,254 by position, isotype Draw_Tile 0x52C230 at 6,330. About 650 compiles, nearly all scripted. Lane tools in build/r/f96 (removed at
hand-back; copies in private/dossiers/fable/f96_tools): gp.py, d2.py, d4.py (lanes F87 and F93), sbs.py (image and draft side by side, aligned
register-blind, with the draft's relocation names), egen.py and erun.py (Draw_Ellipse bodies from eight axes, one CSV line each), erun2.py
(loop form by update spelling), dup.py, igreedy.py (adjacent independent assignments swapped one pair at a time), the CSVs.

- Standing reference pull: ra2-decomp ac45ee9e and mischa85 8f715e2, both as lane F88 found them; banked-forms 41d009df. No pool row has
  reference text newer than its last lane. reference_hits.py lists nine functions (2,656 B), none usable: Create_Urban_Area 0x586B40 is
  this tree's count-sensitive row, the rest are small TibSun-reconstruction functions and one emitted copy.
- Wall time is not the limit on these rows. A compile and compare is three to six seconds, so a 384-variant matrix is about twenty
  minutes. Write the generator first and read the matrix by two or three yes/no indicators taken from the image (here: `mov ebp,
  [esp + 0x5c]` in the entry block, `sar ebp, 2` for the decision), not by the byte count.
- Draw_Ellipse, read by slot. The image has two Point2D-sized slots. The upper (0x40/0x44) holds the right and left end pixels passed to
  Put_Pixel and, in the flat loop, the first clip test's row: stored to 0x44 and read back twice, where the other three rows stay in
  registers. The lower (0x38/0x3C) holds the top and bottom end pixels (Y stored first) and afterwards y (0x3C) and the never-read radx
  (0x38). The draft has the named point in the upper slot and the temporaries in the lower, the reverse. The end pixels' x are stored to
  0x24 and 0x20 ahead of their clip tests and the steep arcs load them from there; the draft recomputes them. y is reloaded from its slot
  at every clip test while cliprect.X is reloaded only where its register was reused, so y's storage is address-exposed and cliprect is
  not, which is the bank's reading (y is a member of a point passed to Put_Pixel).
- Draw_Ellipse, the one fact that carries the rest: cliprect.X is in ebp from the entry block through both end tests. With ebp taken, top
  stays in memory beside bottom, and decision, born after the tests and before Lock, takes ebp through the flat loop. In the draft ebp is
  free at top's birth, top takes it across Lock and decision goes to a slot, which is also why the draft's squares slot shares the
  temporaries' slot. ra2-decomp's log has the same contest (decision against top); this lane adds that the first holder is cliprect.X.
- What does not move it (each compiled): the 384 combinations of {end pixels through temporaries, through pt with Y first, through
  pt = Point2D(..)} x {side pixels through pt, temporaries, a second named point} x {int x, explicit xleft and xright} x {ends recomputed
  or carried} x {squares recomputed or not} x {one or two decision variables} x {first row in a local or in the second point} x
  {Is_Point_Within or the four comparisons}: neither indicator in any; frames 0x34 to 0x44; best 380 slot-exact lines (draft 406) at
  1,472 B, so nothing replaces the draft. bottom and top as expressions (lazy, worse). Declaration orders of top, bottom and decision.
- Loop spelling is not a lever. while (true) with a break, for (;;), do .. while (true), do { step; if (more) { plots } } while (more),
  the else-break form, a goto loop, a redundant bottom test and a done flag, each with seven spellings of the decision update (operand
  order, two statements, the assignment inside the test, a negated test): 56 texts, one object code. A loop entered in the middle is
  different code and worse. The step written once ahead of a while loop and again at the end of its body is not merged (1,584 B), so
  the image's shape is not a rotated while loop.
- Draw_Tile is nearer than its 6,330 says: with registers, slots and relocated operands blind 154 of 1,807 instructions differ, in 92
  hunks, and the image is 13 instructions and 71 bytes longer. Read from the image: the row clip stores SpanHeight ahead of ClipTop; the
  clamp before the table offset works on clip_top itself (edx clamped, stored and multiplied in place; the draft's copy is one mov too
  many); the table pointers are computed start-column first but the draft's statement order already gives that. Three registers decide
  most of the rest. ebx: the image keeps cliprect.Height in it across the variation loop (written back after the loop), then x up to
  the left clip, and work_x lives in a frame slot of its own (0x10) loaded at each use; the draft keeps work_x in ebx. esi and edi:
  work_y and the tile set, swapped in the draft once clip_top is used directly. ebx again in the extra image: the image keeps the record
  there and reloads SpanHeight, the draft keeps SpanHeight. Texts that compile to the draft's bytes exactly: the operand order of the
  depth product, the width kept in the spanw local through the extra clip, SpanHeight += in the row clip, the order of the two table
  stores' statements when written start-column first (the mirror order).
- A measure note. Swapping two adjacent stores changes one line pair inside a hunk that exists either way, so the LCS counts (with or
  without slots) and the byte position stay the same: a store order is settled by reading the pair, not by the score. The greedy swap
  pass over 106 independent adjacent assignments in Draw_Tile kept one swap, and that one contradicts the image's order (a one-line
  gain from a register change elsewhere). Do not trust a one-line gain from a swap.
- Extract_Compressed_Events 0x6282D0 was read only (36 B, the store of numunits ahead of Whom's first four bytes): the image stores
  Whom's fifth byte in place and defers its first four bytes behind numunits, with the destination's two stores between them. Nothing
  compiled beyond the baseline; lanes F87 and F90 hold the tried orders.

## A count-sensitive row is sensitive at one class definition, and the unit's include order decides the count there; trailing stores follow the order of the definitions (found in the rebuild (lane F97, high))

Found in the rebuild (lane F97, high); one row back (mapgen Create_Urban_Area 0x586B40, 1,913 B, parked count-sensitive since lane O8) and
no draft changed (two guard labels extended). queue Extract_Compressed_Events 0x6282D0 stays at 36 by position, techno Fire_At 0x6CA890 at
6. About 480 compiles, nearly all scripted. Lane tools in build/r/f97 (removed at hand-back; copies in private/dossiers/fable/f97_tools):
lane F96's set, blk.py (one block as a labelled sequence of loads and stores), qrun.py and frun.py (variant sets with an indicator),
cuh.sh, cuh2.sh and cuw.sh (probe declarations at the end of a header or ahead of one of its lines, the header restored after), cu2.py
(probes ahead of a line of the unit), cu3.py (include-order variants), incs.py (a unit's include list against ra2-decomp's and
mischa85's), incsweep.py (the unit's includes in a reference's order, every row compared), topsweep.py (a shift of every declaration
count in the unit).

- Find where a count-sensitive row counts before looking for a text. Create_Urban_Area's window had been probed at the end of abstract.h
  only. Probes ahead of the function, anywhere in mapgen.cpp after its includes, do nothing, in any kind (struct, prototype, extern,
  typedef, enum); probes ahead of the first include do. Bisecting the include closure with twelve probes (ahead of each include line, then
  inside the header that turned) took seven steps: mapgen.h, loaddlg.h, session.h, house.h, base.h, and there the lines ahead of and after
  class BaseClass. The row's residue (one reload of a stack value moved, three hunks) follows the declaration count at BaseClass's
  definition, whose DynamicVectorClass<Cell> members are the first use of the class the function returns (the reason is a hypothesis; the
  place is measured). Today's window there: +12 to +53 exact, 42 wide.
- The count at a header class depends on what the unit includes ahead of the header that brings it in, so the include order is the
  lever, and a reference's include list is evidence for it. The tree's units list their includes in mischa85's order, the unit's own
  header second; ra2-decomp's files differ in 22 of the 24 units that hold parked rows. Its mapgen.cpp (the matched Yuri's Revenge twin
  unit) lists mapgen.h after stringtable.h and _keyboar.h, _theater.h and keyboard.h alphabetically; with those four moved (geometry.h
  kept second, the initializer table's order) the unchanged text of Create_Urban_Area is exact and every other row of the unit stays
  exact, the function-static initializers renamed by xcu. On the new order the row sits at +0 to +28 of its window.
- Tried on the other near rows and flat: ra2-decomp's include order (Fire_At, Search_For_Tiberium_Weighted, Do_Chrono_Reinforcements,
  StripClass::Draw_It; dsurface moves eleven initializer rows and leaves Draw_Depth_Antialiased_Line at 69), and 1 to 64 struct
  declarations ahead of the unit's first include (those four, Draw_Depth_Antialiased_Line, Tactical::Draw_Tiles,
  MPlayer_Host_Dialog_Proc, Plot_Line, Extract_Compressed_Events: the same bytes at every count). None of these residues is a
  declaration count of the unit.
- Trailing stores follow the order of the definitions; a load order is not evidence of a statement order. In Extract_Compressed_Events'
  new-run block the stores VC6 leaves for the end of the block (numunits, Whom's first four bytes, units, dest) come out in the order
  the variables were defined, in all 24 orders of the four statements; the loads are scheduled apart from that (the units load sits
  ahead of count's increment in the image under any order), and a short-lived value's register (count: edx in the image) follows what is
  live around it in the scheduled order, six different registers over the 24 orders. So the image says numunits, Whom, units by
  definition and count in edx, and with Whom assigned from *src no order gives both: the two orders with the right end sequence store
  numunits or Whom at once. The archive's own line, memcpy(&Whom, src, datasize), does keep both stores at the end in the image's order
  (why the two copies differ was not established), with other registers through the whole run (958 and up). 234 variants,
  best unchanged.
- Fire_At's flak sum, what the count is. File-scope declarations and the include order do not move it; unreferenced locals, repeated
  stores to one local or to a parameter do not; each referenced local of the function does, of any type, wherever it is declared, after
  the block as much as ahead of it. The turned window is +31 to +62 exactly. It is not a count alone: with either of two early blocks
  taken out (diagnostic) no count to +296 turns the sum at all, so "24 to 32 fewer locals" is not shown to be the image's state.
- A probe set that walks a header must restore it: the scripts copy the header aside, trap the exit and check git status after.

## A count-sensitive row counts in one of two ways, and only one of them answers to the include order; no parked draft is count-sensitive at file scope (found in the rebuild (lane F98, high))

Found in the rebuild (lane F98, high); no row changed. About 3,300 compiles, all scripted (three whole-tree runs of 444 units among them). Lane
tools in build/r/f98 (removed at hand-back; copies in private/dossiers/fable/f98_tools): lib.py (one compile, any guard open, every row
compared), plist.py (each guard opened alone and what it adds), sw.py (struct, inline-function or class probes ahead of the unit's first
include, every parked draft), rs.py (the same probes, every exact row of the unit), inc.py (the unit's includes in a reference's
order: ra2-decomp, mischa85, the TibSun archive, Robin's 1.001), bis.py (the place where a row's count is taken, by bisection over the
unit's file-scope lines and then inside the header found, headers restored), allrows.py (all 444 units compiled side by side, the rows
that changed state between two runs: a whole-tree includer check in five minutes).

- The manifests hold no `count_sensitive` entry (mapgen's was the last). Every parked row with a draft (33 rows in 24 units, one guard
  open at a time) was measured with 1 to 64 struct declarations and with 1 to 64 inline functions ahead of the unit's first include:
  the same bytes at every count, List_Proc excepted (2 of 13,822 bytes at one count). Every reference include order for those units:
  no draft moves a byte (Projectile_Motion alone, 51 to 59 under mischa85's order). So the parked tail is not waiting on a declaration
  count or an include order; what remains of it is text.
- An exact row that is count-sensitive counts in one of two ways, and bis.py tells them apart in about ten compiles. (1) The unit's
  total ahead of the function: a declaration placed just ahead of the function's own line still moves the row. queue Print_CRCs, map
  Zone_Reset and Build_Reachable_Subzones, sidebar Reposition_Sidebar, house AI_Build_Defense, ownrdraw Trackbar_Proc and Slide_Dialog,
  wonline OnChannelJoin. An include order does not change a total, and the row has the same windows under any order (Print_CRCs
  under ra2-decomp's queue.cpp order: identical at all seventeen counts tried). (2) A count taken at one declaration inside the include
  closure, after which nothing moves the row, as mapgen Create_Urban_Area at class BaseClass: sidebar SelectClass::Action at
  geometry.h's `const Cell CELL_NONE(0, 0);`, wonline Draw_Player_List at wonline.h's `extern Wstring g_NickName;`, wonline Pick_Lobby
  at class GenericList in listnode.h (through ini.h), techno Draw_Post_Render at _rect.h's `extern Rect TacticalRect;` (through
  shapeset.h), ownrdraw Owner_Button_Proc in globals.h between ScenarioCRC and `extern Cell CurrentCell;`. Each place is the first
  object or member of a class the function works with (Cell, Wstring, Rect), which fits lane F97's reading of BaseClass. Only rows of
  the second kind can answer to an include order.
- An include order moves more than counts. house AI_Build_Defense (flagged, a named second count) is exact at +0 to +12 struct
  declarations of 64 on the tree's order and at none of nine counts over the period under ra2-decomp's house.cpp order; its natural
  form (the references' reused `count`) is off under both orders at every count. So a row lost under a reference order is not
  shown to have a window there, and a probe sweep on one order says nothing about the other.
- The two held rows that are held on count flips do not come back by include order (owner's conditions: ra2-decomp's twin unit order
  only, whole). TechnoTypeClass's constructor under ra2-decomp's `UnusedField Unused2`: exact, and five rows flip in the tree (house
  AI_Build_Defense, map Zone_Reset, queue Print_CRCs, sidebar Reposition_Sidebar, startup WinMain; 27,523 B); the reference order in
  house, queue, sidebar and startup restores none, and map.cpp is in that order already. Projectile_Motion under the twin's Magnitude
  and Turn's named difference: exact, and three rows flip (ownrdraw Trackbar_Proc, queue Print_CRCs, wonline OnChannelJoin; 20,492 B);
  the reference order in queue and wonline restores neither, and ownrdraw.cpp does not compile in ra2-decomp's order (its geoconst2.h
  comes ahead of the header that declares Cell). Six of the seven distinct rows count totals (WinMain was not bisected); the reason is the paragraph above.
- map Close_Object's twin form (As_Techno with cast.h, the dead cell gone) leaves Zone_Reset off at +0 to +10 and exact at +12 to +52.
  The twin's multiplayer.h added beside cast.h puts it in the window, the twin's smudtype.h takes it out again, and the twin's whole
  list is out. One include of five that does no work in this unit, kept because it lands in a window, is a subset chosen by count: not
  landed.
- Probe kinds do not weigh alike and do not act at the same places: with cast.h in, twelve struct declarations turn Zone_Reset only
  ahead of map.h, while on the tree's text four turn it anywhere ahead of its own line. Read a window with the probe kind and the
  place it was measured at, and do not carry it to another header state.

## A local that loses its register is read again from its field when the base pointer has one, and takes a slot when it has not; a reference helper is measured on each of its users and against the count-watch rows behind it (found in the rebuild (lane F99, high))

Found in the rebuild (lane F99, high); no row gained. Two exact rows had unused lookups replaced by ra2-decomp's file-local helpers (map
Mark_Fill_Area 0x567710, mapgen Generate_Vegetation 0x5852C0). Drafts unchanged: netshare Net2DecodeGameopt 0x5C3FF0 (7,828 by position),
tactical Draw_Tiles(Cell) 0x6A8560 (11), ownrdraw Combo_Proc 0x5F4BA0 (86), walk Movement_AI 0x71E220 (2,999 by position, 61 lines).
About 190 compiles. Lane tools in build/r/f99 (removed at hand-back; copies in private/dossiers/fable/f99_tools): lane F98's set, nbs.py
(every simple if-condition of one function held in a named bool, one at a time or the first k together), zc.py (zero uses per dispatch
case, by register), ind.sh and ts.sh (a variant with a state indicator), nd.sh (a diff with stack offsets and jump targets removed).

- Reference helpers are measured per user. dk8827's Fixup_Vegetation_LAT (1eb222e4) serves two functions in Yuri's Revenge; here
  Generate_Vegetation is exact with it and Generate_Arctic_Vegetation 0x585A60 is 378 B off, exact only with the loop written out. The
  helper landed with one user. Carry a helper over one call site at a time.
- A helper defined ahead of a count-watch row is a declaration count change for that row. Is_Severely_Damaged_Bridge_Middle (e6883fef)
  makes Repair_All_High_Bridges 0x54C7A0 exact without its unused `bool valid`, and turns Zone_Reset 0x54EBD0 (4 B), which stands after it
  in map.cpp; Init_Fill_Cells stands after Zone_Reset and turns nothing. Not landed. Check where a new file-scope definition falls
  against the unit's count_watch rows before measuring the row it is for.
- An implicit destructor that has a row is its caller's child. `OwnerDraw::CellData::~CellData` 0x601410 is called from two places in
  the whole image, both inside List_Proc 0x5F6690, which expands it elsewhere; ra2-decomp lists it as synthetic, with no text. A
  definition written to emit it would turn every expanded site into a call. Search the image for the callers of a small missing row
  before treating it as a row of its own.
- Draw_Tiles(Cell): the elevation block has no call in it, so its values compete for eax, ecx and edx only. With the image's sign test
  (`diff < 0`) the cell pointer takes eax, and the height, which has lost, is not given a slot: it is read again from the cell at each
  use (three loads of +0x11B from one source statement), because its only definition is a field read and its base is in a register.
  Elevation, read three times in the source, is then loaded once and kept in a byte slot. So the number of loads of a field in the image
  does not give the number of reads in the source, in either direction. One more use of the height after sharing, or one use of the
  cell pointer fewer (both as probes), gives the image's registers (draw in al, the height in edx, the pointer in memory) together with
  its `test ecx, ecx`; Elevation is then still loaded once into cl where the image reads it three times, and the image loads the level
  into eax ahead of the subtraction although nothing reads it afterwards (the draft's `height < level` is what keeps it live). No
  written form found has both: an elevation local (int, char, signed char, three places), the sign test as a named bool, seven forms with no
  difference variable (the difference written out at each use) all give the sign-test state or worse.
- Net2DecodeGameopt, read web by web: the image gives the token copy ebx and lends that register to the slot pointer inside the first
  NAT case's loop (the token is read from the string's slot twice per pass there), keeps the sender in ebp and holds zero in edi from
  entry through the start-reminder case, not in the map-state or ping cases. The draft gives the sender ebx, the slot pointer ebp and the
  token edi with reloads after each string instruction, caches 4 in ebp and has no zero register. Extra references to the token or to
  the options text (1 to 4, in the start-reminder case) and zero stores at the top or after the lock test (1 to 8) do not turn it; four
  sender references do (lane F71's table). Same bytes: the dispatch as separate ifs, eight spellings of the NAT loop, two of the port
  case. netdlg2 MPlayer_Host_Dialog_Proc has the same signature (lane F92: none and two uses of the parameter in one case give the
  image, one does not), so the two rows are one question.
- Named bools, measured where lane O98 had not: Combo_Proc, 50 simple conditions one at a time: 46 the draft's bytes, 4 other code (the
  `style & WS_DISABLED` tests), none nearer; walk Movement_AI, 38 conditions: one at a time the draft's bytes (one other code), the
  first k together the draft's bytes to 3, from 4 the state with the first Adjacent_Cell constructor expanded (66 lines, ra2-decomp's
  mech_inline state), from 28 worse. Neither row has a named-bool window.

## A cached zero is made by double-word stores and does not serve byte tests; a three-term order can follow the count in one evaluation place only; a unit's parked functions and its count rows are one set (found in the rebuild (lane F100, high))

Found in the rebuild (lane F100, high); no row gained, no draft changed (three guard labels extended). tactical Draw_Radial_Indicators 0x6AC420 stays at
820 by position, reinf Do_Chrono_Reinforcements 0x63A880 at 84, sidebar StripClass::Draw_It 0x67F800 at 6 with an exact form held. About 310
compiles, nearly all scripted. Lane tools in build/r/f100 (removed at hand-back; copies in private/dossiers/fable/f100_tools): lane F99's set, vr.sh (one
variant of a unit through its measure script), zi.sh (the same with a zero-register indicator), pk.py and ks.sh (k referenced probes at the top of a
function, with the channel order of both pixels printed), og.py (any set of guards opened, probes in one function, every row of the unit compared),
nb2.py (pairs of named conditions against the whole unit), both.py, act.py.

- What makes a cached zero, measured in Draw_Radial_Indicators with probes of each kind at each block. Double-word zero stores to memory make one: two
  in a straight line or one inside a loop. Nothing else did: byte stores (six inside the loop), compares of memory with zero (VC6 loads and tests),
  pushed zeros, an index initialised at any place, dead stores to a struct local that is kept in registers, a chained byte assignment. A zero made
  by stores takes whatever register is free and does not displace a variable (it went ahead of the loop's count only with eight stores inside the
  loop); it then serves `cmp reg, zero` for register values and never a byte test of memory, which stays `mov cl, [mem]; test cl, cl` with the zero
  live in ebx. The image's zero in that function serves two byte compares with memory and three byte stores as well as register compares and a
  push, and the function has no double-word zero store at all. So "find the missing zero stores" is not the reading for that row; a zero that
  serves byte tests has another source, not found.
- A whole-function register exchange is weighed, not guessed. In Do_Chrono_Reinforcements one more test of the cell pointer gives the image's
  registers, one more of each (cell pointer and object) the draft's, two and one the image's, one and two the draft's: the two values are exactly
  one reference apart, loop depth does not weigh, and a third value live beside them (the team type) does not count. Aliases, initialisers,
  separate declarations and named bools fold before the count is taken, so no spelling that leaves the instructions alone was found to move it.
  A test of a pointer the loop already knows to be non-null is deleted before the count: use a compare against another variable as the probe.
- A three-term sum's order can depend on the count in one evaluation place and be fixed in another. Draw_It's outline pixel, written into a named
  local or passed beside a named Rect, keeps one cycle of orders at every count of the function's locals from 0 to 72; written as the call's
  argument beside the Rect temporary it steps through the other cycle, the image's order at one count in sixteen. Survey the orders of every
  such site over the count for each place the expression can stand before reading a miss as "no count gives it" (lanes O98 and F68 had swept the
  named-local form only).
- The count there is the function's own referenced locals, and locals do not weigh alike: a named TextPrintType initialised from a constant is
  two units, a reference local one, a named copy that replaces a temporary none.
- A function's locals move the count rows behind it in the unit. Draw_It's exact form (the argument, ra2-decomp's four named print styles, two
  named conditions) turns Reposition_Sidebar 0x6819A0, whose six named ints were chosen in a tree where Draw_It is not compiled; with Activate's
  draft compiled ahead all rows are exact again. Activate (58 B), Draw_It, Recalc and the unit's two count rows (SelectClass::Action,
  Reposition_Sidebar) are one set: a form for one of them is to be measured with the others' drafts compiled, and a compiler-local row behind a
  parked function was calibrated against that function's absence. Check every row of the unit, not the function alone, before calling a
  count form exact (og.py does it in one line per variant).

## A named local can be an induction variable, not a count unit; one member text with two operand orders marks a count site; a count row behind parked functions is measured with all their drafts compiled (found in the rebuild (lane F101, high))

Found in the rebuild (lane F101, high); no row gained, no source changed. The sidebar unit was taken as one set: StripClass::Draw_It 0x67F800 in lane
F100's exact form, SidebarClass::Reposition_Sidebar 0x6819A0, SelectClass::Action 0x6809F0, SidebarClass::Activate 0x67E210 and StripClass::Recalc
0x6802D0. No text from the references makes the first three exact together while the last two stay parked, so Draw_It stays held. About 290 compiles,
scripted. Lane tools in build/r/f101 (removed at hand-back; copies in private/dossiers/fable/f101_tools): mm.py (one compile of a unit text with any
guards opened and probes in any functions; every row compared and the parked functions scored against their image bounds, one line per variant),
mkv.py (named text forms of Reposition_Sidebar), forms.py (every combination of them), the result tables and three patches.

- Measure a count row with every parked function of its unit compiled, not only the one being landed. With Draw_It compiled alone
  Reposition_Sidebar is 6 B off; with Activate (7 to 10 probes, its exact window), Recalc's draft and Draw_It all compiled, every row of the unit is
  exact with the tree's text unchanged, Activate included. Reposition_Sidebar's six named ints fit the full unit. With Recalc closed,
  SelectClass::Action is 4 B off at each of Activate's counts once Draw_It is compiled. A draft that is far from exact (Recalc, 1,660 B) still
  carries most of its symbols, but its real text will move the count again: such a result is a reading, not a landing form.
- Before counting a named local as a unit, look at what it is in the code. Reposition_Sidebar's `tab_id` and `cameo_id` (lane F61 counted them
  as two of six units) are the induction variables of the two tooltip loops: with them the loop ends `inc edi; add esi, N` as the image does,
  without them `add esi, N; inc edi`. ra2-decomp's `ToolTips->Remove(tip.ID)` gives the image's order with no named id. Probes at the top of the
  function do not stand in for such locals: the twin text with six probes is 14 B where the six named ints are 6 B.
- One member text with two operand orders is a count site. Reposition_Sidebar's head is Recalc_Horizontal_Layout 0x67BA60 expanded (the twin
  calls its layout member there). The member's own row reads TacticalRect.X and then Width; its expansion in Reposition_Sidebar reads Width and
  then X. The same text cannot spell both, so that sum is ordered by the count and no spelling is to be searched for it. The function's second
  TacticalRect sum is a count site as well; the row sum's order (the side's extra subtracted before StripTop) changes once, at three more locals.
- Probe counts in two functions of one unit add. With Draw_It compiled and the twin text in Reposition_Sidebar, a probes in Activate and k in
  Reposition_Sidebar are exact at a + k = 16 or 17 for a = 7 to 10 (k = 16 at a = 0; k = 14 to 16 with Activate closed). With Recalc's draft
  compiled as well the twin text is 3 B at every k from 3 to 18.
- An inline member called with a local as its argument adds no unit: the twin's Cameos_Width(col) and Cameos_Height(row) in Draw_It give the
  same code as the written-out products and leave the function two units short as before.
- Enumerate evidenced forms, not counts. Reposition_Sidebar has four independent evidenced choices (head called or written out, the tooltip ids
  named or read back from the tip, the cameo loop on a slot index or a walking pointer, each of four named ints kept or dropped): 72 texts,
  2 to 58 B with Draw_It compiled, none exact. That closes the question for this tree state without picking a count from a sweep.

## A forced inline is free in the compiler's own routine; a member's row is a budget to be solved before its forms are tried; a twin's image can show that a register exchange is not in the twin text (found in the rebuild (lane F102, high))

Found in the rebuild (lane F102, high): xsurface XSurface::Plot_Line 0x773F00 exact on ra2-decomp's newly matched twin (511 B, first compile),
sidebar Recalc_Horizontal_Layout 0x67BA60 in the twin's form (0 B), StripClass::Recalc 0x6802D0 unchanged at 1,660. About 190 compiles, scripted.
Lane tools in build/r/f102 (removed at hand-back; copies in private/dossiers/fable/f102_tools): mm.py (lane F101's, with `--diff SYMBOL=ENTRY`: the
call list against the image's and the instruction hunks, for a row or an image bound), lib.py (whole-function replacement in a scratch text),
sz.py (the IL size of a member's text through il_lab), v.py and vx.py (named forms of one block), yr.py and c2.py (listings of the local Yuri's
Revenge image and of the compiler's DLLs).

- The /Ob2 routine read in VC6 SP3's own C2.DLL (8447; the notes' addresses are the RTM build's). Root at 0x1071994F: budget = 2 * S, raised
  to 1000, capped at 35000. Site loop at 0x107199FA: a callee is refused when the budget is under its size and the size is over 40; an accepted
  callee over 40 is charged, its body is decided with budget / N and the spend comes off. A callee flagged 0x2000 (`__forceinline`) skips the
  budget test, is not charged, and its nested spend is not charged. The candidate predicate (0x10716F04) only reads a flag the front end set
  (0x40): for a caller optimised for speed C2 holds no size test of its own, so the limit for a function not declared inline is the front end's,
  and it follows the IL size exactly (sidebar: a member of 172 units expands, 176 does not). The test at 0x107940C1 (size under 16 << n, n from
  the backend option `-vol`, default 3) runs only for a caller not optimised for speed.
- Solve a member's own row as a budget before trying its forms. SidebarClass::Update_Column_Availability 0x67CA50 (floor budget 1000): the image
  expands Update_Build_Buttons twice with the doubled count and Max_Visible inside, then Select_Tab with Remove_Buttons expanded (its doubled
  count called), Add_Buttons called and Update_Build_Buttons expanded (Max_Visible called). With the sizes il_lab reads (170, 42, 64, 148, 86,
  114) those decisions hold only when 298 to 313 units are left on entry to Select_Tab's body; the tree's text leaves 300. That one window
  explains every earlier result on the row: a charged First_Used_Column (70) or a charged shutter helper (52) leaves 230 or 248 and the row turns
  by the same 858 bytes. The twin's text of the member (it calls First_Used_Column) would need Update_Build_Buttons at 147 units or less.
  When il_lab prints "(none)" at the low end for a statement that ends the root, the call is a tail jump: add a statement after it.
- The member by parts (sz.py): 164 units without its shutter block, the test 12, the two stores 6 and 16, the search loop 48; no spelling of the
  loop that keeps the row is under 192, and a free helper (40 or less) holds the two stores but not the test. With the block in a member declared
  `__forceinline` in the class the member is 172, its own row is exact, every row of the unit is exact and Recalc has the image's calls: a
  diagnostic, no reference has such a member here.
- A forced inline declared only at the definition is not forced (the class declaration decides); declare it in the class for the probe.
- When a matched twin's text leaves a register exchange, read the twin's image at the same place. Recalc's old-position search counts in ecx in
  RA2 (pointer in eax, the count copied to eax ahead of the second search) and in eax in Yuri's Revenge, which is what the twin text gives in
  both trees: the exchange is RA2's own and no spelling of the twin's block is to be expected to give it (about 50 forms left it). It follows
  the count's use in `(oldpos - newpos) / 2`: without that use the image's registers appear in the first search.

## A missing inline site can be a member's type: read the members declared after the decision before the body; a member type is a declaration count for every includer (found in the rebuild (lane F103, high))

Found in the rebuild (lane F103, high); no row landed, no draft changed (two guard labels extended, one variation row). scenario ScenarioClass(NoInitClass)
0x65B780 is exact under a member-type hypothesis that is held; ldprgmgr LoadProgressManager::Draw 0x535BF0 stays at 1,092 by position, foot
Search_For_Tiberium_Weighted 0x4CBB40 at 2 B, netdlg2 MPlayer_Host_Dialog_Proc 0x5BEFE0 at 61 B. About 60 compiles and three whole-tree runs of 444
units. Lane tools in build/r/f103 (removed at hand-back; copies in private/dossiers/fable/f103_tools): gm.py (lane F102's mm.py for any unit: `gm.py
UNIT NAME --open FN --tgt SUB=ENTRY --diff SUB=ENTRY --sub 'old=>new'`; a guard is also opened by `~text` it contains, for constructors), allrows.py
and lib99.py (lane F98's whole-tree check), hv.sh (a header variant against the count rows), ld.py, ft.py, hd.py, hr.py (variant lists).

- The rule read in C2.DLL (lane F102) says where to look for a missing site. A nested site is decided with the budget left divided by the sites from
  there to the end of the root, so "one site short" at a member's constructor means one more inline site after that member: in the members declared
  after it, then in the body. Eleven lanes had looked in the body and at the members ahead of the lists. ScenarioClass's NoInit constructor calls the
  vector constructor for all three type lists in the image and expands the second in the draft; the members after the lists are ints and character
  arrays, and four of the ints are two x, y pairs (the loading screen's briefing positions). A Point2D has an empty inline constructor that leaves no
  instruction, so a pair declared as a point is a site with no code: with either pair or both as Point2D the twin text is exact.
- A class-typed member can be told from a flat one only by such a site, and the other constructor is the control: a member class whose default
  constructor stores (TStringID's first byte) would show in ScenarioClass's default constructor, whose row is exact with plain arrays.
- A member's type is a declaration count for every includer. Two points in place of four ints (two declarations fewer) turn three count rows in
  other units (sidebar SelectClass::Action 0x6809F0, startup WinMain 0x68E280, wonline 0x744090); one point and two ints (one fewer) turn none of
  the 444 units; an unnamed struct for the second pair turns three others. So the natural form is refused by its flips and the form that lands is a
  choice by count: held, with both patches. Run the whole-tree check on a header hypothesis before reading it as found.
- The hypothesis is not the only one that fits. An empty inline constructor on the nested flag struct (its two arrays stand ahead of the lists: a
  charged spend, lane F41's other reading) makes the same text exact as well, with no reference either. The image fixes the budget, not the member:
  a second, independent trace of the member's type is needed before either form is evidence.
- A hypothesis about a member is tested on its other users, and a null result is recorded as that: LoadProgressManager::Draw reads the positions as
  two member-wise sums, and no point arithmetic on them (eight spellings) comes nearer than the sums on .X and .Y, which give the draft's bytes.
- The same lens on a function's locals (foot Search_For_Tiberium_Weighted: a Cell declared after the loops as both the site and the symbol lane F75
  asked for) gives the vector constructor's call back and nothing else: 856 by position with the image's calls, the Cell sums and the tail register
  still the draft's. A site and a symbol supplied by one declaration are not the two units the row lacks.
- A second project's text of another build is a flow-shape control. Robin's 1.001 text of the host lobby procedure has every case as a positive
  test that returns, a named command id and `message` in the set-up call; ported whole it compiles to the draft's bytes, so the exchange of message
  and lparam does not sit in the flow shape, the id's name or the set-up call's argument.

## A held header form is a plain declaration count, and one forward declaration already turns three count rows; gate held forms together and read each lost row's window under the joint state (found in the rebuild (lane F104, high))

Found in the rebuild (lane F104, high); no row landed, no source changed (the eight count_watch entries carry their full windows now). The three
held header forms were measured alone and together on main 2f2a663769: scenario.h's lighting members grouped into ra2-decomp's `LightingStruct` (A), techtype.h's `UnusedField Unused2` (B), and the two
forms Projectile_Motion needs, velocity.h `Magnitude` and face.h Turn's named difference (C). About 5,200 compiles, scripted (four whole-tree
runs of 444 units, five window sweeps of 520). Lane tools in build/r/f104 (removed at hand-back; copies in private/dossiers/fable/f104_tools): lane F103's set, v.sh and
st.sh (a set of patches applied, the units compiled, the tree restored), hx.py (text substitutions in headers, the rows that change state),
wsweep.py, ws.sh and wsum.py (0 to 64 struct declarations ahead of each unit's first include under a patched tree, one line of states per row,
the counts common to all units), ruler.py (a declaration's weight read on one row's window), incw.py (a unit under the twin's include list),
sc.sh and pg.sh (gm.py under patches). Patches: private/dossiers/fable/patches/f104_*.patch.

- A structural adoption is a count change even when no instruction of its users moves. A is reference text and every row of its eight user
  units (scenario, cell, ion, mapgen, lightcon, aircraft, infantry, unit) stays exact, and five count rows of other units turn (all 444 units
  compiled): ownrdraw Trackbar_Proc 0x5FB270, queue Print_CRCs 0x62A360, sidebar Reposition_Sidebar 0x6819A0, startup WinMain 0x68E280,
  wonline OnChannelJoin 0x75F530 (31,882 B). By ra2-decomp's weights (docs/AGENTS.md: 1 per member or forward declaration, 3 per inline
  definition, 8 plus its members per class) the grouping is a net +1, and that is what the sweep shows: under it the windows of map, queue,
  unit and wonline stand one count lower, row for row (house at its upper edge). Not landed. A struct with no constructor is no inline site:
  ScenarioClass's NoInit constructor 0x65B780 is 103 by position with A as without it, and exact with either Point2D patch of lane F103 on top.
- B is a plain count, not an inline candidate or a budget. The struct alone and unused, with a declared constructor, with the inline
  constructor, and with the member typed turn the same five rows (house AI_Build_Defense 0x4F1190, map Zone_Reset 0x54EBD0, Print_CRCs,
  Reposition_Sidebar, WinMain); 6, 8, 10 or 12 `struct P;` lines at the same place turn the same five. One `struct P;` ahead of
  TechnoTypeClass already turns Print_CRCs, Reposition_Sidebar and WinMain. Of the twelve counts tried from +1 to +16 there, Print_CRCs is
  exact at none, Reposition_Sidebar at +13 and +14, WinMain at +2, +3 and +11, Zone_Reset to +2, AI_Build_Defense to +4 (measured on house,
  map, queue, sidebar, startup, ownrdraw, wonline and unit). So techtype.h cannot gain one declaration today, whatever its evidence: the
  count rows gate a header adoption, not the form being adopted.
- What the image adds for B: the tree's NoInit constructor of TechnoTypeClass writes `Unused2(0)`, a store a NoInit constructor has no
  reason to make; under the twin's struct (no NoInit constructor of its own) it is the member's default constructor and the line goes.
  techtype.h has no other difference from the twin's header outside the Yuri's Revenge members, so no second evidenced change there offsets it.
- C by parts, in Projectile_Motion 0x593870: with `Magnitude` and the plain Turn the function is 128 by position and expands DirType's
  operator+ 0x5940B0, which the image calls; with Turn's named difference and `Speed()` it is 38 (one `sub esp, 8` scheduled early); with
  both exact. Turn's named difference is the budget form (the image's out-of-line operators appear with it) and it turns Trackbar_Proc,
  Print_CRCs, WinMain and OnChannelJoin alone; `Magnitude` alone turns Print_CRCs and WinMain (the same eight units and missile).
- Gate held forms together; a clash and a cure both happen. Rows lost on thirteen units (the count units, the forms' own units, mapgen and
  techno): A+B six, A+C five, B+C eight (unit Draw_It 0x700E70 among them); A+B+C five of the whole tree (house
  AI_Build_Defense, map Zone_Reset, ownrdraw Trackbar_Proc, queue Print_CRCs, wonline OnChannelJoin; 25,402 B) for 5,600 B gained (the
  TechnoTypeClass constructor, Projectile_Motion and six missile rows); Reposition_Sidebar and WinMain, lost under each form alone, are exact
  under all three. No subset of the three keeps every row.
- A flagged row's natural form is tried in every header state before the state is priced. AI_Build_Defense with the references' reused
  `count` and OnChannelJoin in the twin's text without its 41 named conditions are off in all eight states.
- Under the joint state each lost row has a window of its own, read with 0 to 64 struct declarations ahead of the unit's first include:
  AI_Build_Defense +23 to +27; Zone_Reset +11 to +52 (0x565EB0 off at +10 and +34); ownrdraw +4 to +7, +9, +21 and +59 to +62
  (Trackbar_Proc with Owner_Button_Proc and 0x5E5150 kept); Print_CRCs +2, +3, +6, +15, +16, +19, +23, +30, +31, +33 to +37, +44, +46,
  +50; wonline +2 to +4, +36 to +38, +42 to +46, +48, +49 and +62 (OnChannelJoin with 0x73CCB0, 0x73FEE0 and 0x744090 kept). Rows that
  turn inside 64 and are not on count_watch: map 0x565EB0, ownrdraw 0x5E5150, sidebar 0x67BAD0, unit 0x700E70, wonline 0x73CCB0, 0x73FEE0
  and 0x744090. The twin's include lists do not reach them: map with the twin's smudtype.h, multiplayer.h and cast.h leaves Zone_Reset
  off, queue with the twin's list (voc.h and win.h added, the five headers it compiles without dropped) leaves Print_CRCs off and loses
  0x623180, house.cpp needs each of its four own headers and the twin's one is not in the tree, sidebar's list loses two rows.
- The count is a number that can be measured, and it wraps at 64. On main 2f2a663769, with struct declarations ahead of the unit's first
  include, the eight count units (house, map, ownrdraw, queue, sidebar, startup, unit, wonline) are all exact together at +0 and +64 only;
  +64 to +80 repeats +0 to +16 row for row and +128 is exact in all eight. Read on AI_Build_Defense (exact at +0 to +14): a forward
  declaration, an extern variable or a typedef weighs 1, an enum of one name 2, a prototype 2 with no parameter and 3 with two, an inline
  function 3, a struct of one member 9, of five members 13, a struct of one member with an inline constructor 12 (the reference's table,
  confirmed here; ruler.py). So a header change leaves a row of this kind alone exactly when its net weight is 0 modulo 64 ahead of the row.
  Rows that count at one place in the include closure (sidebar's two) do not follow the unit's total and are read apart.
- No state has a count common to all eight units: B, C, A and the three together each leave the units wanting different counts (under B house
  wants +24 to +28 and sidebar +53 to +57), so no single addition to a shared header restores any of them. The forms' own headers offer no
  offset: face.h and velocity.h differ from the twin's in the two held forms only; scenario.h's other differences from the twin (an unnamed
  pad byte after IsInputLocked, the End_Game and Select_House prototypes, Hold_Scenario and Release_Scenario declared at their users) come to
  +2 with the grouping by these weights (not compiled), and picking among them for a zero sum is a subset chosen by count.
- A zero sum found is not evidence for its parts. The grouping (+1) with lane F103's single Point2D pair (-1) leaves all 444 units as they
  are and makes the NoInit constructor exact; with both pairs Print_CRCs turns; the single pair alone turns Print_CRCs today (lane F103
  measured none on its base). The pair is still a member type no reference has, now chosen by count twice over: held as before.
- Dead text held as ballast does not free itself either: timer.h's unused ProgressTimerClass::Has_Completed2 (lane O94) taken out turns
  Trackbar_Proc, three sidebar rows and two wonline rows, and with the grouping on top (with or without the Projectile_Motion forms) sidebar and
  wonline stay lost.
- Every one of these flips is a tie, not a decision: one load scheduled one instruction earlier (Print_CRCs, AI_Build_Defense,
  OnChannelJoin) or two stack slots exchanged (Zone_Reset, Trackbar_Proc), 4 or 8 bytes. The inline budget read in C2.DLL does not enter;
  ra2-decomp calls the same rows heap-sensitive and holds them by keeping a change's net weight at zero or by removing declarations and
  includes nothing uses, which this tree's rulings treat as a subset chosen by count.

## A count anchor is found by compiling sets in rule order, not by adding weights; a row that counts its unit's total also counts at a second place; definitions with initializers cannot move (found in the rebuild (lane F105, high))

Found in the rebuild (lane F105, high); Projectile_Motion 0x593870 and its six header copies landed (2,452 B) with five moved declarations in three
units, under the `[count-anchor]` rule (AGENTS.md, user 2026-11-27). About 1,900 compiles, scripted (three whole-tree runs of 444 units). Lane tools in
build/r/f105 (removed at hand-back; copies in private/dossiers/fable/f105_tools): lane F104's set, fs.py (a unit's file-scope items), cand.py (each
declaration's first user), mv.py (the rule: candidates, every set of one, two or three moves compiled in file order, the first set with every row of
the unit exact), psweep.py (0 to 64 probes ahead of any line of a unit).

- The rule as applied (owner's rulings of 2026-11-27). A candidate is a file-scope declaration of the unit ahead of the row whose first user (the
  first later file-scope item naming it) comes after the row. Not candidates: a prototype whose first later mention is its own definition (directly
  ahead of its own body it does no work); a declaration whose place the TibSun archive's unit of the same name shows (reference order wins, and such
  an anchor would be due for replacement the day it landed); a static member's definition. The declaration moves, with nothing added, to directly
  ahead of its first user's comment block; a comment that heads a group of declarations stays with the group.
- A forward-struct window read at the first include does not predict the moves. Under the three held forms together queue wants +2 or +3 there, yet
  the same probes placed directly ahead of Print_CRCs are exact at +15, +16, +19, ... and a prototype probe at +8, +11, +13: the row counts the unit's
  total ahead of its own line and something else at a place inside the include closure (bis.py with the window's own count stops inside _map.h for
  Print_CRCs, bsurface.h for Trackbar_Proc and map.h for Zone_Reset, because a probe behind that place moves only the first count). So "counts the
  unit's total" is tested by the F98 criterion itself, a probe directly ahead of the row's own line, and the set is found by compiling.
- Read at the row's own line the moves are a plain count again: Print_CRCs' pattern over 0 to 64 stands exactly 5 higher after its three moves (an
  int definition 1, a prototype with no parameter 2 each) and Trackbar_Proc's exactly 1 higher after its prototype (`bool f();` weighs 1 there). The
  bool definition moved in wonline is not a plain shift (the window edges move by 1 to 4).
- A definition with an initializer function cannot move: each WDT sound list or account string of wonline.cpp moved ahead of its first user renumbers
  the unit's `_$E` rows and loses 20 to 40 of them. The image's initializer order fixes those definitions; the compile refuses them without a rule.
- One move can cure the row and cost others: SyncStates ahead of Fill_Sync_State restores Print_CRCs and turns four rows of queue; DialogInitParam
  ahead of Begin_Dialog turns ownrdraw 0x5E5150. Every set is judged on all rows of the unit, then on all 444 units.
- Subsets of the three forms (rows lost; the eight count units, the joint and the landed state over all 444): the grouping alone five (Trackbar_Proc,
  Print_CRCs, Reposition_Sidebar, WinMain, OnChannelJoin); UnusedField alone five (AI_Build_Defense, Zone_Reset, Print_CRCs, Reposition_Sidebar,
  WinMain); the Projectile_Motion forms alone three (Trackbar_Proc, Print_CRCs, OnChannelJoin: lane F104's WinMain flips belong to each half, not to
  the two together); grouping + Projectile_Motion five; grouping + UnusedField six; UnusedField + Projectile_Motion eight; all three five.
- Two units have no set. house.cpp has two candidates (the prototypes Sidebar_Which_Tab_By_Category and Quarry_To_Threat), and AI_Build_Defense, lost
  in every state holding `UnusedField Unused2`, stays off with each and with both. startup.cpp has none: WinMain is the last user of every file-scope
  declaration ahead of it, and it is lost in every state holding the lighting grouping without UnusedField. So the Projectile_Motion forms close alone
  and the other two wait (owner: an exact row is not parked for a header form). Recorded alternative: all three forms close everywhere but house
  (map: the bridge enum and Bridge_Start_Cell, the one pair of 78; ownrdraw: the Cancel_Dialog_Proc prototype; wonline: the Update_Buddy_Profile
  prototype; queue: two moves only with an archive-placed prototype), +5,600 B against AI_Build_Defense's 3,264 B.
- timer.h's Has_Completed2 (lane O94's ballast) is the archive's: TibSun timer.h declares and defines it and its drive.cpp calls it; mischa85's header
  has it too. It stays as reference text.

## A count tie is read at all eight residues with weight-free levers; two ties that share a residue are separated by a statement between their sites, not by the count (found in the rebuild (lane F113, high))

Found in the rebuild (lane F113, high): walk WalkLocomotionClass::Movement_AI 0x71E220 exact (4,967 B, new row; 2,999 by position and 61 lines
before). About 500 compiles, scripted. Lane tools in build/r/f113 (removed at hand-back; copies in private/dossiers/fable/f113_tools): v3.py (named
spelling toggles on the draft, one state line per variant: calls, web, the schedule site, the second site, the rest), scan.py (one structure at the
eight counts), fs.py (file-scope declarations), tg.py (the toggle table).

- Read the twin project's attempt rows, not only its banks. ra2-decomp's data/attempts.csv of 2026-11-27 named the three forms that take the draft
  from 61 lines to 8 (the MOVE_TEMP distance and the turn after Mark_Head_To without named locals, `Coord(tube_ptr->Get_Exit(), 0)`); the bank with
  that text was never published. A named `int` holding a Distance result blocks the web split here as there.
- Build weight-free count levers before reading any tie. A dead probe local adds IL weight and on a root at its inline edge reports only the
  expansion (lane F89). Spellings that change the count and nothing else: a once-used named local written inside its call (-1), a free function
  for the object's own inline member (`::Direction(obj->Center_Coord(), c)` against `obj->Direction(c)`: -1 for the member; `Distance(...)`
  against `obj->Distance(c)`: +1 for the member), `Cell(coord)` for `coord.As_Cell()` (+1 ahead of the sites, nothing after them). Four of -1 and
  four of +1 reach every residue; +8 gives the same tie again, so the period is 8 in this tree too.
- A scan of one structure at the eight residues shows each tie's own residue. In the twin text the &DestinationCoord web splits at residue 0, the
  argument schedule at the first Adjacent_Cell's constructor call turns at residue 0 as well, and the tube block's table address is taken early
  at +1. Most spellings move all three together (they are counts). The ones that do not sit between the sites: As_Coord() or `tube_ptr->Count` in
  the tube block's height statement move the schedule tie by three or four against the web (with their own code change), and
  `Cell cell = coord.As_Cell();`, the statement between the two Adjacent_Cell sites, moves the schedule tie two away with no code of its own.
  That is the text the image wants: web split, schedule as at every other residue.
- At the wanted residue the same statement can turn an inline decision. With `coord.As_Cell()` alone the point constructor at 0x71E929 is
  expanded there; with one more pair of -1 and +1 levers it stays called. Named locals (`int dist`, `DirStruct face`) expand it in every
  combination. So the last step is a choice among equal counts: ten pairs were exact, and the one taken is the pair whose forms are sibling
  idioms in exact rows (drive's `LinkedTo->Distance(DestinationCoord)`, hover's `DirType d = LinkedTo->Direction(HeadToCoord)`).
- File-scope declarations ahead of the function (externs, classes, prototypes, a typedef, a static; one to four) do not move any of the three
  ties: this count is the function's own.

## A diagnostic that fixes a row with one coined inline is split into its parts, and each part is looked for in real text on its own; a nested accessor can carry a call's result where a root copy would be coined (found in the rebuild (lane F116, high))

- foot Search_For_Tiberium_Weighted 0x4CBB40 (1,467 B, 2 B -> exact). Lane F75's identity inline around `celldist.Sample()` did two things at once.
  Probed apart: (1) a root inline site after the loops that makes no Cell temporary (an empty inline, a `Cell const &` read) gives 856 alone;
  (2) a pointer that only carries Sample's result into the named one (`picked = Sample(); cellptr = picked;`) gives exact with (1). The carried
  pointer counts only while it is used once: tested or read as well, the state is 856 again. A bool, a predicate's parameter or a Cell local in
  its place overshoot (1,045).
- Part (2) has a source inside the inlined callee: Sample reading its entry through two accessors on DistributionObject (`Get_Weight()` in the sum,
  `Get_Object()` at the return) gives the same state from the plain `CellClass *cellptr = celldist.Sample();`. One accessor alone does not. The
  other users of the header decide between candidate callee forms: a single-exit Sample with a result local is exact in foot as well, but house
  AI_Build_Defense 0x4F1190 stops being exact (its image keeps two NULL returns and the choice in a register), so the accessor form is the one
  that holds in all three includers (foot, house, teamtype). Check every includer with each callee form before reading it as found.
- Part (1) was already in the twin's text and had been read as a miss: `int divisor = max(1, share)` (the template max is a root inline site, inside
  the loops but counted) gave 856 with the member read under the old header (lanes F68, F70), which is state (1) without (2). A reference form
  that reaches a known intermediate state is half of the answer, not a failed form.
- Close and wrong, as a control: a root guard `if (celldist.Get_Total_Weight() >= 1)` folded into Sample's own test leaves 11 B, the place of
  `cumulative = 0` (the image zeroes it ahead of the weight test, so the first test is Sample's own and no root guard stands ahead of it).

## A draft can sit in the image's register state by two errors that cancel; a counting store loop becomes rep stos with its own operand order; an inner test that repeats the outer assignment keeps both operands live (found in the rebuild (lane F130, high))

Found in the rebuild (lane F130, high); one row landed (ownrdraw OwnerDraw::Combo_Proc 0x5F4BA0 on its image-derived
bound, 6,895 B, parked at 53 B after seven lanes). Lane tools in private/dossiers/fable/f130_tools.
- The draft had the image's frame and registers with two things wrong in one case (a memset for a loop, a read after a
  call for a read held across it). Each correction alone moved the whole function to another allocation state, so each
  had been read as a miss and answered with probes. When a function has several small residues and every single
  correction costs hundreds of lines, apply the corrections together before measuring any of them.
- `for (i = 0; i < N; ++i) a[i] = -1;` with a constant N compiles to `or eax, -1 / lea edi / mov ecx, N / rep stosd`;
  `memset(a, 0xFF, sizeof(a))` loads the count ahead of `lea edi`. The operand order tells the two apart. A loop
  counting down stays a loop.
- A clamp `if (a + h > b) { h = b - a; }` builds the difference in the register of `b` (sub eax, ecx / mov esi, eax).
  With the archive's inner test kept under it, `if (h < step) { h = b - a; }`, the inner assignment repeats the outer
  one and no instruction is emitted, but `a` and `b` are live past the first assignment: they load into eax and ecx in
  source order and the difference is built in the variable's register (mov esi, ecx / sub esi, eax). Self-assignments,
  empty tests and dead stores written directly are removed before allocation and do not do this. When a snippet shows
  that a residue needs two values read again with no code, read the ancestor's text for a second statement the later
  version made redundant.
- A lookup through a file-local helper (`proc = Find(window)`) and the same lookup written as the archive's two
  statements differ in the reload order of two spilled values after a later loop, and in nothing else.
- A value read ahead of a call inside the second operand of `||` and held across the call is an inline accessor on
  the right of the compare. A named local reads it ahead of the first test; a named bool is materialised.

## A held count form is re-measured whenever the unit's header state moves; a set that needed three drafts can come apart on its own (found in the rebuild (lane F131, high))

Found in the rebuild (lane F131, high): sidebar SidebarClass::StripClass::Draw_It 0x67F800 exact (2,760 B) in lane F100's held form, first
compile, on main d76739d16c. About 45 compiles, scripted (lane tools in build/r/f131, removed at hand-back; copies in
private/dossiers/fable/f131_tools: v.py, one compile of a unit text with referenced probes in any function and every row compared; cand.py, the
form's three parts as separate edits).

- Lanes F100, F101 and F117 held the form because it turned Reposition_Sidebar 0x6819A0 (6 B) unless Activate's and Recalc's drafts were
  compiled as well. The tree has moved since (67e877ac10 to d76739d16c; which landing moved the unit's count was not traced): with the
  form, every sidebar row is exact with Reposition_Sidebar's text unchanged, and SelectClass::Action 0x6809F0 stays exact. A row held for a
  count-coupled neighbour is a reading of one tree state: re-measure the held patch first, before any new form, each time the unit's headers
  or the functions ahead of the neighbour have changed.
- The function's own window did not move: two more units over the twin's four styles (0 or 1 more: 36 B; 3 or 4 more: 33 B), and the
  twin's `production = .. == -1` in place of a named bool shifts it by one as a unit fewer.
- The edge is close. Without the two named conditions Reposition_Sidebar is 4 B off as well, and with the draft unchanged two or three
  referenced probes in First_Used_Column turn it: a later landing in this unit is to be checked against Reposition_Sidebar and Action first.

## A user copy assignment is a cheaper inline site than the implicit one; a header member moves every unit's count, so a header form is measured over the whole tree before any anchor search (found in the rebuild (lane F135, high))

Found in the rebuild (lane F135, high): mapgen MapGeneratorClass::Read_RMG_INI 0x579960 (1,897 B) is exact with Renegade's
`DynamicVectorClass<T> & operator =(DynamicVectorClass<T> const & rvalue)` in vector.h (CnC_Renegade Code/wwlib/vector.h, its text and place) and
the three scalar reads assigned directly. Not landed: the member turns three count rows in other places. About 110 single compiles and three
whole-tree runs, scripted (lane tools in build/r/f135, removed at hand-back; copies in private/dossiers/fable/f135_tools: hv2.sh, one header
variant over chosen units; all.sh, every unit's rows in seven streams, about five minutes; the two patches).

- Lane F121's residue (the temporary's VectorClass<int>::Clear expanded at lists 9 and 11 where the draft has 9 and 10) is not in the function's
  text. Under the implicit operator the root-size line goes from (9,10) straight to "operator= called at lists 1 and 2". With a user operator of
  the same body the assignment at list 2 stays expanded at a lower root size and the line passes through (9,11) there: zero scalar locals exact,
  one (9,10), two or three (8,10). When a template member's inline pattern is off by one site and the root-size line has no such state, try the
  compiler-made members of the classes involved (copy assignment, copy constructor, destructor) written out by the user; read the later
  Westwood headers (Renegade's wwlib) for which ones the authors did write.
- A second project's note can carry the lever: RobinDigitalPro/ra2-1001-decomp matched its 1.001 twin the same day with a per-unit switch for this
  operator (docs/REMATCH.md, gp8). This tree has no per-unit views, so the form was measured tree-wide.
- The member's weight is not its text: one line or five, at either place in the class, `inline`, the typedef in its body, either const order
  give the same rows. Parameter names and using-declarations weigh nothing. Defining it after the class is another weight; dropping the class's
  BASECLASS typedef is another; a `const &` or `void` return changes code.
- Over 444 units the operator with the typedef kept loses mapgen Generate_Urban_Buildings 0x587CF0, wonline OnChannelJoin 0x75F530 and startup
  WinMain 0x68E280 and nothing else; with the typedef dropped (Renegade's and Robin's state) it loses sidebar Init_IO 0x67BAD0, queue Print_CRCs
  0x62A360, map Zone_Reset 0x54EBD0, OnChannelJoin and ownrdraw Slide_Dialog 0x5E5150 instead. Forward-struct probes after the class (0 to 7)
  never keep mapgen, wonline and startup together.
- Anchors by the rule: wonline has a one-move set under the kept typedef; mapgen's only candidates are placed by the archive's mapgen.cpp (not
  candidates) and startup has none, so the form waits on Generate_Urban_Buildings and WinMain. An explicit specialization of the implicit
  operator in the unit is refused by the compiler (C2084, already has a body).

## An arm ended by `continue` changes who is carried round a loop though the final code is the same; a loop variable shared by name shares the slot; a draft's ties can read the unit's include list (found in the rebuild (lane F134, high))

Found in the rebuild (lane F134, high): mapgen MapRegionClass::Split_Region 0x56EF20 exact (4,012 B, new row on its image-derived bound; parked at
17 instruction lines after lanes F87, F88, F89 and F114). About 900 compiles, scripted (lane tools in build/r/f134, removed at hand-back; copies in
private/dossiers/fable/f134_tools: w.py and par.sh, named toggles of the draft compiled five at a time with one signature line each; sig.py, the
signature: strict and slot-blind line counts, which variable shares which frame slot, the loop top and the two tie sites; sm2.py, the draft's frame
slots against the image's over the matched instructions; rs.py, random combinations of toggles; psw.py and inc.py, forward-struct probes ahead of any
line or ahead of each include; gw.py, the count window of another row under a variant; full.py, a variant with every row of the unit compared).

- The loop-top residue was the end of the loop, not its top. The image did not carry `i` and `this` over the edge that skips a discardable
  region: it loads the region into eax, reloads `i` at the latch and at the top, and reloads `this` after the loop. Every spelling of the top
  kept the draft's state (lanes F88, F114). Written with the large-region arm ended by `continue` and the merge arm as a plain `if` after it
  (in place of `if (..) { .. } else { if (merge_target != NULL) { .. } }`), the top, the reload after the loop and three frame pairs are the image's
  at once (17 lines to 4). `else { if (merge_target == NULL) continue; .. }`, both continues, and the skip as a nested test give the same bytes.
  The final code of the two spellings differs nowhere else: each `continue` inside the scope of `heights` gets its own copy of the vector's
  destructor, and the copies are merged after registers are given out (lane F133's finding, read here as the latch having more predecessors
  that hold nothing in registers; the mechanism is a reading, the effect is measured). When a residue says two values are not carried round a
  loop, look at how the long path reaches the latch before looking at the top.
- Read the frame pairs first (lane F89's advice, with sm2.py). The image kept the spread loop's facing counter, the cells loop's facing counter
  and the merge loop's counter in one slot: the spread loop counts on `j`, not on its own `FacingType dir` (one name, one slot; a second symbol
  joined another slot and the frame order moved). It kept the two loops' regions in two slots: the cells loop's region is its own block local.
  With these two and the `continue` the function stood at 6 B, every slot the image's.
- The last 6 B were two ties (the operand registers of `cell_index + AStarFacingToOffset[j]`; the order of the `this` and counter reloads at the
  cells loop's bottom), and neither is a statement. Each turned with things that add or remove one declaration of the function (which counter a
  flat loop uses, a dead initialiser, a once-used local written out or reused) and with the place of one include of the unit; unreferenced
  probe locals and forward structs turn neither. They were closed by search over natural spellings (random combinations, then the four loop
  counters over i, j and k exhaustively, 108 forms), not by reading. Under the tree's include order the exact forms kept the bank's dead
  `int i = 0;` and needed a third counter; with findmake.h at its alphabetical place the exact forms have no dead initialiser, and one of them
  no third counter (flat loops on j, `node` reused for the drained queue, the height index written in the call).
- A newly compiled function moves the unit's count rows. Generate_Urban_Buildings 0x587CF0 went 540 B off with any exact form of Split_Region.
  It counts in two ways: forward structs directly ahead of its own line restore it at +19 to +22 and +49 to +52 only, while ahead of any include
  up to mapgen.h it is exact from +4 to at least +40 (the place is inside mapgen.h or its closure; not bisected further). One local fewer in
  Split_Region shifts the first window by one, so the function's own declarations count there; eight fewer gave +27 to +30 and not 0, so the
  windows do not continue downward. The count-anchor rule has no set here (three candidates, all at places the archive shows, and no subset
  restores the row). The unit's own include findmake.h (not in any reference's list for this unit) moved from the end of the list to its
  alphabetical place puts the row in the wide window; the twin's extra includes index.h and preview.h change nothing (already in the closure).
- The same include move turned Split_Region's two ties, which is how the plainer forms were found: after a change to the unit's include list,
  re-run the form search on the candidate, not only the row check.
- Initializer rows after the function are renamed by xcu (the function advances the compiler's `_$E` counter by one), and the image-derived
  row is added to units.json by hand before the catalog run; `rebuild.py check` does not report a function that has no row.
- Landed by lane O113 under the review ruling of 2026-11-28 (an include in an appended tail moves to its alphabetical place): rcptr.h, the
  tail's other include, was measured at its alphabetical place (after queue.h) with findmake.h moved and gives the same rows (every mapgen row
  exact, Generate_Urban_Buildings included), so both moved and the tail is gone.

## A count tie can read the count at a helper the row expands, not at the row; the twins' function order is evidence for the helper's place (found in the rebuild (lane O113, high))

Found in the rebuild (lane O113, high): mapgen MapGeneratorClass::Read_RMG_INI 0x579960 landed under Renegade's DynamicVectorClass copy assignment
(lane F135's form) with the two count rows it turns answered in the same landing. About 40 single compiles and three whole-tree runs.

- Re-measure a held header form over the whole tree after any change to the units it hurt: with findmake.h moved (Split_Region's landing),
  Generate_Urban_Buildings no longer turned under the operator, and only OnChannelJoin and WinMain were left.
- WinMain's tie (the config file pointer's reload placed on both arms of the depth buffer's `new`, or at the join) reads the declaration count
  at Init_Keys, the static helper WinMain expands: one probe anywhere ahead of Init_Keys turns it, none after it does. A probe sweep by place
  (after each include, then ahead of each file-scope item) finds the place in a dozen compiles.
- Init_Keys had been put after RegisterClasses when it moved from init.cpp; both twin units (ra2-decomp's YR startup.cpp and
  RobinDigitalPro/ra2-1001-decomp's 1.001 startup.cpp) place it directly ahead of RegisterClasses. At that place WinMain is exact and every
  startup row stays exact: function order taken from a twin unit is ordinary structure, as an include order is.
- wonline's anchor is recomputed by the rule from the unanchored file for the new header state: F126's single (Update_Buddy_Profile) goes back and
  a different single (Save_Nickname) is the rule's set; the set read from the already anchored file (Send_Pending_Ping_Report) is not the rule's.

## A struct copy and its field-wise copy from a named const copy schedule differently: the field stores can straddle other statements (found in the rebuild (lane O114, high))

Found in the rebuild (lane O114, high): queue Extract_Compressed_Events 0x6282D0 had stood 6 B off for five lanes (F87, F97, F110, F128 and
the O107 prep): the image reads the packed unit (5 bytes, int ID and an RTTI byte) once, ahead of count++, and stores its byte and its dword
on either side of the two counters. Every whole-struct spelling (`Whom = *src`, memcpy, chained copies) keeps the two stores together.

- ra2-decomp's text for the Yuri's Revenge twin (0x64BDD0, 1c2ab08f) reads the unit into a local `xTargetClass const next = *src;` and
  assigns `Whom.RTTI = next.RTTI;`, then count++ and numunits--, then `Whom.ID = next.ID;`. Taken unchanged: exact at the first compile.
- The fields must be reachable: xTargetClass's protected section opened as ra2-decomp's target.h has it. An access change moves no member
  and changes no mangled name of a member function under it; all 444 units compiled with it and the not-exact set was unchanged.
- When a twin is newly matched, try its text before any further search: the residue here had been read as a definition-order tie
  of the whole-struct assignment, which no spelling of that assignment could turn.

## A callee that expands where the image calls it may simply be too small: the same bytes from a larger body; a nested inline wall is first a question about the callee's own IL (found in the rebuild (lane F138, high))

Found in the rebuild (lane F138, high): fly FlyLocomotionClass::Nearing_Target 0x4BE720 exact (1,633 B) with DirType::operator>= 0x4BFB30
(36 B), after five lanes at 547 B. The image calls operator>= inside the expanded Is_Complete_Turn and, two sites later, expands
DirType::Direction inside the second direction helper. Lane F119 had shown that no root text gives both: as the root budget grows, the
operator expands before the direction does, and only probe sites between the two made the image's pair.
- The lever was the operator, not the root. Refusal at a nested site is `s > budget // N`; a callee kept out of line by the image, with a
  larger callee accepted later at the same depth, is larger in the original than in our text. The out-of-line copy fixes its bytes, not
  its IL: `return abs(DirType::As_Int()) >= abs(rvalue.DirType::As_Int());` (both calls written with the class name) compiles to the
  same 36 bytes as the unqualified return (xor ecx / setge cl / mov al, cl) and is refused where the image refuses it. `if (...)
  return(true); return(false);` is refused too but its own copy is `setge al` (19 B off): check the out-of-line row with every body.
- Two named magnitudes (`int magnitude = abs(As_Int()); int other = ...`) are large enough as well and keep the 36 bytes, but a local in
  a header inline is two more declarations in every includer: four count rows turned (queue 0x62A360, map 0x54EBD0, startup 0x68E280,
  ownrdraw 0x5FB270). A header body that must grow should grow without declarations (a qualified call is a larger call node).
- With the operator right the window is ordinary root size: the twin's text needed four to eight probe statements; each cheaper inline
  charge ahead of the site (a helper body that builds no Point2D temporaries) and each reference form with more root IL (the archive's
  `bool turn` structure, the twin's turret and dropship lines) moved it one step, and a grid over reference-form combinations found
  the text with no probe. One more inline site after the second direction (the twin's Facing_Dir) closes it again.
- Probe statements are a ruler here: count how many the window needs, then pay them with reference forms; never keep one.
- A header inline's body changes every includer: all 444 units compiled with the form before the gates.
## Two arms that the compiler joins late count twice when registers are given out: a whole-function register exchange can be one loop's condition written as two arms (found in the rebuild (lane F137, high))

Found in the rebuild (lane F137, high): ldprgmgr LoadProgressManager::Draw 0x535BF0 exact (3,978 B, new row on its image-derived bound;
DSurface::Deconstruct_Hicolor_Pixel 0x536ED0, held on it, emitted and exact with it). It had stood at 966 B by position through eight lanes:
every instruction the image's, with ebx and ebp exchanged through the whole function (zero, the country, its name, the text colour, the
campaign's point). About 1,000 compiles; tools in private/dossiers/fable/f137_tools.

- The answer is in the unit name's capitals loop, a helper expanded once, far from every differing instruction:
  `if (*text >= 'a' && *text <= 'z') { *text -= 0x20; } else if (*text >= 0xe0 && *text <= 0xfe) { *text -= 0x20; }`.
  ra2-decomp's matched Yuri's Revenge text (and Robin's 1.001 text) join the two ranges in one test with one subtraction. The final code
  is the same either way: the compiler joins the two equal arms, but after it has given out the registers, and until then the loop is a
  few instructions longer. `if (..) { ..; continue; } if (..) { .. }` and a while loop with a copied character are exact as well.
- How it was found. Lane F120's two probes (a third read of the country's name, or the colour read at two of its three sites) are one
  rule: over twenty single probes that keep the image's calls, the image's registers and stack slots appear exactly when the name's
  weight is at least the colour's, where the name weighs its assignments plus twice its reads (eleven arms and two reads: 15) and the
  colour ten plus twice its reads (16). The colour's stretch is the other side: two more arms in the unit-name helper or in the
  briefing helper, after the name's last read, also give the image; one more does not; one more whose test is two instructions longer
  does. So the draft was about two instructions' worth short under the colour's stretch, in something the back end later removes.
  A probe arm that differed from its neighbour only in the line number shared its tail with it in the output while counting in full:
  arms that join late were the construct to look for, and the stretch holds one loop.
- Why the twin matches Yuri's Revenge with the joined test: its Country_Name has a twelfth assignment for real (Yuri's country),
  12 + 4 against 16, a tie, and a tie goes to the name. With Red Alert 2's nine countries the same text is one short. A twin's text
  that is exact in its own build can miss here by content the twin has and this build lacks; count arms and reads on both sides
  before reading the residue as a spelling of the differing lines.
- Not the cause, each measured with the image's calls kept: the count of referenced locals, the count of static locations named,
  reads added in the other branch, a value kept across a call, the types of the three values and of the helpers' parameter,
  declaration order, one declaration for both branches, the value handed back through a reference parameter, the helpers' local
  names, blocks of their own, value-returning rectangle helpers (they move only the inline budget).
- Probe hygiene: one added statement in the multiplayer half moves the root's budget enough to expand Get_Briefing_Area or the unit
  name's Deconstruct_Hicolor_Pixel, and either expansion turns the registers by itself. A probe counts only when the call list is the
  image's. Listings named by a form's key collide on a file system that folds case.
- When every instruction matches but two callee-saved registers are exchanged everywhere, the cause need not be near any differing
  line: list the loops and the arm chains inside the longer-lived value's stretch and write each joined condition as its arms.

## A state between two equal sites is a window as wide as their helper; a declaration apart from its assignment is one pending site; a header member worth the right count can still be the wrong header (found in the rebuild (lane F139, high))

Found in the rebuild (lane F139, high): unit UnitClass::Unit_Draw_Voxel 0x6FF690 (3,861 B, new row on its image-derived bound). Lane tools
in build/r/f139 (copies in private/dossiers/fable/f139_tools): v.py with tg.py (named toggles over src/unit.cpp, one score line with the
call pattern of the cached tests), all.py (every unit under a header variant), yr.py (the twin's call list from the installed gamemd.exe).

- The whole miss (2,461 B by position, 122 lines) was one decision. Two sites of the same helper (`Is_Cached`, each expanding
  `IndexClass::operator[]`) decide `Is_Present` differently in the image: expanded in the first, called in the second. With the first
  site's share R // N and the second's (R - spent) // (N - 1), that state exists only while the helper's own charge separates them: a
  window as wide as the helper (about 44 units here) on a ladder where one pending site is 108. Below it the order flips (first called,
  second expanded), then both are called. Print the call pattern of the two sites for every variant; the byte score cannot tell the four
  states apart from far away.
- Two rulers, used together: k trailing empty inline sites and j out-of-line statements (`GetFocus();`, 8 units each). One site was 13.5
  statements; the image's state 5 to 6 statements wide. A form is then read as "k sites and j statements from exact", and forms add.
- The sister image decides what the twin text is evidence for. Yuri's Revenge's function expands both sites, so its matched text
  (ra2-decomp) carries no budget for RA2; what it gives is the code (the Is_Barrel_Ahead helper puts a temporary in the image's frame
  slot, the flat TibSun test does not).
- A twin's goto is a helper's footprint. The twin writes the track, wheel and balloon test with two gotos and a label at its first
  place and with `||` at its second; flat `||` at the first place is other code. One inline predicate gives the image's branches at both
  places, and was worth three sites (two sites and the root text it takes out).
- `Type x; x = value;` for a class type is one more pending site than `Type x = value;` (the default constructor) and the same code.
  The twins write it in places (`Matrix3D barrel_matrix; barrel_matrix = matrix;` in building, `Coord aim; aim = coord;` in fly). Each of
  the five class-type locals after the cached tests was exactly one site; all five with the predicate are exact. Three more ahead of the
  tests add root text only, and all three together pass the window again. Landed flagged [helper] and [spelling]; the image does not say
  which five sites the original had.
- A header member can be worth exactly the missing count and still be wrong. The TibSun archive's `Matrix3D & operator=(Matrix3D const &)`
  (memcpy; the tree follows ra2-decomp's header, which has none) makes the five matrix assignments after the tests five sites: Robin's
  1.001 text is then exact as it stands, and helper, predicate and the archive's `flags` local are exact with nothing else. Over 444
  units it turns voxel Init_Voxel_Matrices (a count tie), drive and ship Draw_Matrix (two more sites inside Get_Slope_Matrix) and techno
  Techno_Render_Voxel_Object, where the archive's own statement `mtx = mtx2 * mtx3` with the archive's operator is not the image's code
  and is exact without it. Read the rows a header form turns as evidence about the header before pricing anchors for them.
- A parked draft's stand-in specializations (Is_Present and Is_Archive_Same at the end of unit.cpp) did not move the measurement here,
  with them or without; they come out with the guard, and the rows they held stay exact from the template.
- `rebuild.py catalog` reads each unit's last check. After a header trial, check every unit again on the final tree first, or the
  catalog leaves out the units the trial turned ("unguarded drafts").

## A switch's block layout does not follow the source order of its cases, the inline decisions do; a ruler of empty sites prices each real form one for one (found in the rebuild (lane F140, high))

Found in the rebuild (lane F140, high): netshare Scenario_DlgProc 0x5C69E0 exact (1,920 B, the row on its image-derived bound) after ten
lanes at 1,212 B by position (113 lines, ours 1,824 B). About 1,000 compiles; tools in
private/dossiers/fable/f140_tools (v.py with tg.py, tg2.py and order.py: named toggles over the unit, rulers, case orders, one score line
with the three list copies' decisions as a string).

- The function is exact under a ruler: the mode list's lookup in place, six empty inline sites (`inline void NopSite(void) {}`, scratch
  only) anywhere between the middle list and the start's list, one after the start's list. 5 + 2 is exact as well; 7 + 1 and 5 + 1 are
  not. A ruler that reaches 0 B says the statements are right and counts what the text lacks; then each real form is measured by how
  many ruler sites it replaces. Three did, one each: the lookup in place (Accept_Map_Selection's own form), `mode->Get_ID()` for the
  index passed to Fill_Game_Mode_List (the accessor the header already has), the start's index test in place of its helper. The last
  five were the tool tip case: its five field reads through accessors are five sites, and mapping all 32 subsets (with and without
  Get_ID) leaves one exact text: item and text through two unit-local accessors (four sites), the window read direct (an accessor
  there is other code, 9 B), Get_ID the fifth. Landed flagged [helper] and [spelling]; the image gives the count and refuses the
  other subsets, it does not say the original's sites were these accessors.
- When a ruler says "k code-free sites in this stretch", list the stretch's field reads and member calls first: a block that reads
  one struct k times is the first candidate, and the subsets are few enough to map whole.
- What a site is, measured there. The share at a site is over the sites still to come in source order: sites ahead of it change nothing,
  sites inside helpers (two to six in each of four helpers) change nothing for the root's copies, an out-of-line statement raises the
  budget (five to six undo one site), a refused site counts like a free one for the next copy but starves the copies after it (their
  helper is then called out of line), and root text moved into a helper lowers the last copy first. So a count of missing sites is a
  count of accepted, code-free calls at the root: accessors and empty inlines, nothing else found.
- The case order is a free variable of the text. Moving the paint, draw item, destroy and tool tip cases anywhere, or the mode list's
  case ahead of the random map's, gives the same bytes when the inline decisions are the same: VC6 lays the blocks out its own way.
  Moving the start case ahead of WM_COMMAND keeps the layout and changes the decisions (the middle copy richer, the start poorer).
  Lane F29's reading ("an image block order that differs from the draft's case order is the source order") was the budget, not the
  layout. A draft's case order therefore carries no evidence from the image beyond the decisions; search it like any other toggle,
  after finding which blocks hold sites (here two of seven: put a block after the site under test and read the ruler again).
- With the mode case ahead of the random map case the pair appears on the random map copy with no ruler at all (434 B): the mode case's
  three expanded helpers stand between the two copies, and what they spend is about five sites. Spends ahead of a site lower it, a
  five-statement spend less than its own site costs the copy ahead of it.
- A helper around one copy is a knife edge (the copy is poorer by more than a state, or the inner helper is not expanded at all), and
  the helper written out at the root expands everything in it (Add and Clear too): the depth of a list helper is read from which of
  its callees the image calls, before any count.

## A register exchange that hangs on one reference: look for a value the head of the function could have held under another name; search the references before the next probe (found in the rebuild (lane F141, high))

Found in the rebuild (lane F141, high): reinf Do_Chrono_Reinforcements 0x63A880 exact (1,567 B, the row on its image-derived bound) after
ten lanes at 84 B by position (esi and edi exchanged through the whole function). About 35 compiles in this lane; tools in
`private/dossiers/fable/f141_tools`.
- The form: `FootClass * group = _Create_Group(teamtype);` with the team flag and the null test on `group`, then
  `FootClass * object = group;` ahead of the first loop. It is RobinDigitalPro/ra2-1001-decomp's matched 1.001 text (also in their
  ra2-decomp-help update_2 snippets, received 2026-11-25); landed flagged [reference-borne]. The copy costs no instruction: the two
  values share a register, and the head's three references (call result, team flag, null test) are counted on `group`.
- Earlier lanes measured "one object reference fewer gives the image's registers" at seven sites and looked for a reference to remove
  inside the loops. The same count moves when a stretch of the value's life belongs to another name: a list head against its walk
  cursor, a created object against the one being configured, a parameter against its working copy. Check those natural pairs first.
- The second loop was never exchanged (object in esi, placed in edi in both builds): each loop's pair is settled on its own (read from
  the listings, not from the compiler). Only values that overlap the first loop's object turned with it.
- Process: the reference folder held this exact function's matched text for three days while two lanes probed the allocator.
  `grep -rl NAME private/reference` over every reference tree (not only ra2-decomp and mischa85) is the first command of a lane.
- Measured on the way, not the image: `tries++` in both arms of the inner test (image registers; the zero kept in eax over the loop
  is lost, 10 hunks), `object->Ammo--` in both arms of the unit test (image registers; 8 hunks, the merged tail is its own block
  and is scheduled apart from the cell lookup's argument), a second cell pointer copied back at the loop's end (other code, with or
  without `tries++` in the arms), the spot through a pointer or a conditional expression (the copy stays in the join, 488
  instructions). Same bytes as the draft: coord, dest, origin and nearcell declared then assigned, constructor-style initialisers,
  the reversed operands of the loop's compare (3 B more).

## A register exchange can be decided in a case that shows none of it: read every parameter's register, map the blocks with graded probes, then split the statements where the variable is last read (found in the rebuild (lane F142, high))

Found in the rebuild (lane F142, high): netdlg2 MPlayer_Host_Dialog_Proc 0x5BEFE0 exact (2,507 B, the row on its image-derived bound) after
four lanes at 61 B by position (message and lparam in each other's registers). About 480 compiles in this lane, four seconds each; tools in
`private/dossiers/fable/f142_tools` (v.py substitutions on the guarded draft, sig.sh, probes*.sh, acc.py, arms.py, apply.py).
- The form: in the combo box tool tip case (message 0x4E9) each call result that is passed on to a second call is held in a named
  local: `int color = Color_Combo_Data(..); wchar_t const * name = Color_Name(color); request->Text = name;` and the same for the
  side and the slot's entry. The code of that case is the same either way; what changes is which of message and lparam is given
  a register first. Landed flagged [compiler-local] under DECISIONS rule (b): three or four of the colour and entry arms' four
  values give the image's registers, two or fewer the draft's, and the side arm's name, a named control, a named item ahead of the
  test and the slot / player lookups held in ints count for nothing. No reference text has the names.
- Earlier lanes read the exchange as a tie inside the mouse tool tip block, because that is where the copy (`mov ebx, edi`) shows.
  The request case is the only other place that reads lparam more than once, and its arms hold lparam's last reads. When a
  parameter pair is exchanged, list every case that reads either one and vary the statements at each one's last read (a value
  named ahead of the call that takes it, a call's result named ahead of the next call) before spelling the block where it shows.
- Read the whole signature, not one line. The registers the four parameters are loaded into in the prologue name the outcome:
  the draft is message edi, lparam ebx, wparam ebp; the image lparam edi, message ebx; an extra wparam test at the top gives
  message edi, wparam ebx, lparam ebp, and an extra call at the top lparam edi, wparam ebx, message ebp. A check of "is message
  in ebx" called the last one unturned and cost a dozen compiles of wrong reading (sig.sh prints all four).
- A graded probe map is cheap and says how far the draft is. One `Seed = lparam;` turns the pair in the mouse tool tip block, the
  0x49B case, the set-up case, the request case's first block, the paint case's first block, the scroll body, the first block of
  WM_COMMAND and at the top; two are needed in the destroy case, the scroll case's test block, the 0x588 and 0x540 cases, 0x4EC
  and the paint case's first arm; three in the draw item case and the paint case's later blocks; none of up to three in the cancel
  case's test block. A push argument or a dereference counts like the store; position inside a block does not matter.
- The map is not additive, so do not build a weight model on it. In the draw item case one or two stores of lparam do not turn
  the pair and three do, yet one store of lparam beside any unrelated statement (a constant store, a store of wparam, a second
  call) turns it; the unrelated statement alone does not. Removing seven calls lparam lives across changes nothing; a longer life for the x half changes nothing;
  1 to 32 referenced int probes at the top change nothing; moving message's own references does not turn the pair (lane F132's
  reading that the x half, not message, is the competitor holds). About 150 compiles went into models before this was accepted.
- What led to the form: lane F140's accessor lens. Item reads through a value-returning accessor in all three arms turned the pair
  with the item held in edi (8 B); reference-returning accessors and every subset of the other seven field reads did nothing; a
  named `int item` in the arms was the same 8 B; naming the calls' results instead (the item still read in place) kept each arm's
  code and turned the pair once three were named. A form that turns a pair with a residue points at the place; try the
  neighbouring splits of the same statements there.
- Same bytes as the draft, measured here: a working copy of message for the switch or the test, the set-up call with `message`,
  the request's text through one assignment or a reference, the slot-names helper with its locals declared first, exits as
  break or return in five cases (each also with a two-probe sensitizer in the draw item case, one third of a turn short).
  Other code: a named WideWstring for the name edit's text (frame 0x1e0), the text initialiser anywhere else in the mouse block.

## A register order on a knife edge has a width: meter each same-bytes form beside a half-weight probe and combine two forms that each move it half way (found in the rebuild (lane F143, high))

Found in the rebuild (lane F143, high): netshare Net2DecodeGameopt 0x5C3FF0 exact (8,191 B, the row on its image-derived bound) after
four lanes at 7,828 B by position (one register order from the top: the image keeps zero in edi, the string's copy in ebx and the sender
in ebp; the draft had the copy in edi, the sender in ebx and 4 cached in ebp). About 470 compiles in 40 minutes, under two seconds each;
tools in `private/dossiers/fable/f143_tools` (v.py substitutions on the guarded draft with a signature of the head's registers, b.py batch
runner, h.py whitespace-blind substitution, b7.py the probe map, meter.py, forms1.py, apply.py, row.py, prov.py, recheck.py).
- The form: the map-state case as ra2-decomp's twin writes it (a call in each arm of the switch; the draft had folded them into one call
  with a `state` local because the image shows one call), and the slot's narrow name held in a named local ahead of `_stricmp` at the
  function's two slot name comparisons ([compiler-local], DECISIONS rule (a): two named values; the one in the connection state case is
  the one the window needs). Each form alone compiles to the draft's bytes. Together they are exact.
- Why earlier lanes missed both: a form that gives the same bytes was recorded as "same code, not the cause" and dropped. Lane F71 had
  measured the twin's three calls (same bytes) and lane F99 the named slot name (same bytes). Neither was ever compiled with the other.
- The state is a knife edge with a width, not a count and not chaos. One diagnosis probe (`Seed = (int)name;`, a store of the sender)
  gives the image's order when placed at the top, ahead of the NAT switch, at the top of the accept case, inside the map-state test,
  in the default arm of its switch, and at the tops of the L, P and options bodies ("full" blocks). In every other block one store does
  nothing and any two stores do ("half" blocks: the join after the lock test, the tops of the O, C, G and K cases, NAT case 3, the
  locked return, one arm of the accept pair, a `case` arm of the map-state switch, a block that already reads the sender). Two fulls
  stay turned; a full with one real reference taken away (the port case's, both accept arms') is the draft again; without the
  map-state reference the order is the image's whatever else is added. So the draft sat less than one full unit from the image's
  order in either direction, and anything worth half a unit, twice, lands it.
- Repeated stores to one global are one store (the earlier ones are dead and removed): `Seed = (int)name;` twelve times measured the
  same as once. A multi-probe needs a different global per store.
- The meter: the draft with one half probe is still the draft's order, and so is the draft with half taken away (one accept arm's
  sender replaced). A form that leaves the bytes alone but turns the order beside the +half probe has a hidden half of its own; beside
  the -half probe it shows a shift the other way. meter.py runs each form three times (plain, +half, -half). Of 18 same-bytes forms two
  had a +half (the three calls, the named narrow name) and two a shift the other way (a named dialog in the map-state test, the port
  passed in the call: with -half they give a third order, sender ebp, copy edi). The other 14 moved nothing: the lock test as nested
  ifs or a bool, `token != NULL` in the campaign case or at every braced site, separate ifs for the dispatch, `token[0]`, the string
  for the token in the NAT test, the pointer-walk loop, the state passed in the call, `!= NULL` on the map-state test's two calls.
- When a pair of registers is exchanged and one reference turns it, do not ask only "which form turns it". Ask which same-bytes forms
  move it part of the way, and try them in pairs. The cost is three compiles a form.
- The twin's own text was the first half. A draft that departs from matched twin text because the image "shows" something else (one
  call where the twin has three; the compiler merges equal tails) should be put back to the twin's text before any search: the three
  calls and the one call are the same bytes here and still not the same input to the register order.
- Measured on the way. One `HWND dialog` for all five cases, at the top or in the dispatch block, in every pairing: the draft's bytes
  (the allocator works on separate lifetimes, a shared variable is not one candidate). `if (token != NULL)` at all 28 one-line sites:
  8,176 B, the list node's constructor expands again (an inline budget edge; the 11 sites of the campaign case or the 17 of the
  options body alone change nothing). A two-call statement with no sender in it turns the order at the top, ahead of the NAT switch and
  at the top of the L case; at the join after the lock test it gives a third order, elsewhere nothing. A second name for the sender, more token or options references, and extra slot
  references in the NAT loop turn nothing.
- Window with the three calls in place: exact with the narrow name named in the connection state case alone or at both comparisons,
  with the slot's node named alone, the slot's wide name alone, or node and wide name; the draft's bytes with the name named only in
  the options body's loop, a named compare result, `!_stricmp`, the state or the port passed in the call, the copy and the state
  exchanged; other code (8,272 B, the copy in ecx) with the narrow name and the node or the wide name both named.
- Gate: a fresh worktree's `build/r/last` copied from the main checkout points at objects in worktrees that no longer exist
  (`rebuild.py catalog` stops with FileNotFoundError on the first one). Recheck every unit in the lane's worktree before the catalog
  (recheck.py, one `rebuild.py check` a unit).

## Inline decisions that disagree at two sites of one function: read them as a window in the caller's own size and its site count, map both with a ruler, then fill it from reference helpers and the spelling of a charged helper (found in the rebuild (lane F144, high))

Run_Online_Menu 0x759370 (wonline, 2,687 B): the draft (ra2-decomp's matched Yuri's Revenge twin in this tree's names) stood at
2,594 B by position, 113 B too long, with every difference an inline decision: the first statement's Request_Chat_Channel_List
expanded Queue_Channel_List_Request (the image calls 0x73DB20 there and expands it at the second lookup, Reset_Wait_Events inside
it included), and the second Dictionary lookup expanded getPointer (the image calls 0x767BB0).

- Count calls, not bytes. sig.py prints the difference of the direct-call profile (target: ours minus image); "CALLS EQUAL" was
  exact in every case but one (a return in place of a break: 26 B of frame slots). A position score says nothing while a body is
  shifted.
- The first nested decision of a function depends on two numbers only: the caller's own IL size S (root budget 2S, nothing charged
  yet) and the number of inline-candidate sites from that statement to the end, N. Queue_Channel_List_Request is refused when
  2S / N is under its size. Empty inline sites (a ruler) at three places: the end of the function, ahead of the join case's game
  lookup, in the dialog loop. Five more sites anywhere refuse it, four do not; with four, the caller a few units smaller does.
- The decision that fights it: Close_Wait_Window inside the expanded Leave_Current_Channel (the next statement, N - 1 sites) is
  refused from four extra sites on while the first request is still charged, and from five on when it is not. So at the caller's
  size the two cannot both be right with empty sites alone (96 combinations of the three places: none equal, the largest class
  differs by that one helper). The window is two-sided in S at N + 4: measured with code-free braces around one statement on top of
  the two helpers: exact with 12 and 16 pairs, not with 10 or 20 (with out-of-line call statements: 6 and 8, not 5 or 10).
- The size of a charged helper is the other side of the same inequality: (2S - L) / N3 against Close_Wait_Window's size C. One
  unit of C is worth N3 units of the caller (about 57 here). Dropping the braces of its last one-statement `if`, which is how the
  earlier tree's exact text writes that statement, moves it by the 1.5 units Scout626 measured and no other row of the unit turns.
- Sites must be real. The twin's own text has one (Set_Lobby_Number in the lobby case, which the draft had written out); the
  reference helper Reset_Wait_Event_At, which Robin's 1.001 text of this function calls at its three ResetEvent statements, gives
  three with the right spread (two ahead of the lookups, one after the game list request). Those four and the helper spelling
  are exact at the first compile; any two of the three pieces leave the draft's decisions.
- Dead ends, measured. The reset loop written in place in Queue_Channel_List_Request (TibSun writes it in place) makes that
  helper large enough and the function exact with two more sites, but Start_Quick_Match's image calls 0x752930 inside its
  expanded copy: the helper calls Reset_Wait_Events. Any growth of that helper turns other rows (two pairs of braces turn
  Start_Match, eight Start_Quick_Match). The join case ahead of the host case: the right calls, another block layout. The state
  switch's case 5 ahead of case 4: same bytes, moves three sites behind the game list request. Set_Lobby_Number at Pick_Lobby's
  two sites, where the twin also has it: Pick_Lobby stops being exact (its declaration count), so the helper is used here only.
- Explicit comparisons carry IL too (`x == false` for `!x`): with the two helpers the function is exact with any 9 to 12 of its
  16 truth tests spelled out and not with 7 or 14. That is a count with no rule behind it and was not used.
- A literal line number is evidence against a helper: the two disconnect blocks load their text at lines 25585 and 25593, so
  they were written out twice in the original (main's coined Report_Disconnected cannot have been its form).

## A fastcall callee's parameter order is not in its own bytes: it is in every caller's evaluation order, and a caller's "missing zero register" can be the callee's declaration (found in the rebuild (lane F145, high))

Found in the rebuild (lane F145, high): tactical Tactical::Draw_Radial_Indicators 0x6AC420 exact (893 B, new row on its image-derived
bound; its atexit thunk 0x6AC7A0 emitted and exact with it) after nine lanes at 819 or 820 B by position. About 330 compiles in 24
minutes, four seconds each, eight at a time; tools in `private/dossiers/fable/f145_tools`.

- The form is one declaration: `void Draw_Radial_Ellipse(Coord center, RGBClass color, unsigned radius, bool sweep, bool faded, bool
  in_pixels)` (0x451BF0), the parameter order of ra2-decomp's matched Yuri's Revenge twin (`DrawRadialIndicator(Coord center, RGBClass
  color, float radius, bool draw_line, bool adjust_color, bool in_pixels, bool whole)`). The tree had mischa85's order, the two register
  parameters first (`unsigned radius, bool sweep, Coord center, ...`). Under __fastcall both orders are one ABI (radius in ecx, sweep in
  dl, the structures and the last two flags on the stack), and the callee's own 1,136 B and BuildingClass::Draw_Radial_Indicator's three
  calls are exact under either. Only this caller tells them apart.
- Why it shows as a zero register. Arguments are evaluated right to left in declaration order. With the register parameters first they
  are loaded last, so ecx and edx are free while the colour and the centre are copied to the stack. With them after the structures the
  radius is in ecx before the copies start, the copies need other registers (bx for the colour, esi for the centre's Z), the centre's Z
  loses its register over the whole block, ebx is free from the top to the first push, and the zero constant takes it: `cmp byte ptr
  [..], bl` twice, the static's three byte stores, three register compares, `push ebx`. Every earlier lane read the zero as the cause
  and looked for its weight.
- How it was found. A ruler of zero stores (never kept) gives the image's state with one double-word store in the first loop and eight
  byte stores after the pulse test, and none with twelve anywhere ahead of that test: the weight is wanted in one straight block, the
  one that builds the call. In that block the image copies the colour through bx and the Z through esi and loads ecx ahead of `push 1`;
  ours used cl, ax and eax and loaded ecx last. Scratch copies through callee-saved registers while ecx is already loaded is an
  evaluation order, not a weight.
- Checks to run first on any caller whose difference starts at a call's argument set-up: the order in which the register arguments
  are loaded relative to the stack arguments, against the reference twin's declaration of the callee. A callee that matches says
  nothing about its parameter order when the convention puts the first two integer parameters in registers.
- Measured on the way, in scratch copies (Process_Task_Force 0x6C0180 as the comparison): there the zero register appears with
  three byte stores of zero and not with two, whatever the tests beside them; with byte uses only it is `xor bl, bl`, with a
  double-word use `xor ebx, ebx`; a constant 1 with more stores takes ebx and the zero gets none (the byte forms need ebx itself).
  In this function, with the old declaration, no number of byte stores or compares of memory made one while the centre's Z held ebx
  ahead of the call, and a zero made by double-word stores in the first loop served `cmp reg, reg` but not the byte tests. Same
  bytes beside every meter: explicit comparisons, nested ifs for the early return, the static's default constructor, index
  declarations, bool-returning inline helpers for the three tests, single-pass loop wrappers.
- The generated names follow the text: the static's guard is `$S298` and its atexit thunk `_$E299` (the tail list had predicted
  `_$E298` before the function was ever emitted); the row at 0x6AC7A0 carries the emitted name.

## One value kept live through a clip block changes which locals get registers at all; VC6 flattens spellings, so only webs, loop forms and statement places are levers; a line count that falls is still read before it is kept (found in the rebuild (lane F146, high))

Found in the rebuild (lane F146, high): isotype IsometricTileTypeClass::Draw_Tile 0x52C230 (6,967 B) is not exact; its parked draft moved
from 6,354 to 5,709 bytes by position, 594 to 537 instruction lines, 201 to 188 hunks, and from 182 to 130 lines with registers and
frame slots blind. About 4,500 compiles in the 3 h 30 min box (five seconds each, four to six at a time), nearly all scripted; tools in
`private/dossiers/fable/f146_tools`. No reference tree has a matched text (ra2-decomp's Yuri's Revenge twin 0x547CF0 is open there,
mischa85's body is inferred only, Robin's 1.001 text is NEAR_EQUAL at 3,422 and is this tree's text recombined).

- The lever that moved it. With `int right_clip = ISO_DRAW_WIDTH-1;` declared ahead of the left clip (beside `spanw`) one more value is
  live through the left and row clips, and the function-level allocation becomes the image's in six places at once: cliprect.Height is in
  ebx across the variation loop and written back after it, x is in ebx to the left clip and is reloaded from its own parameter slot
  after the table builder, work.X is a frame slot loaded at the right clip, the record is stored at its fetch and cached (edi for the
  set-up, ebx for the extra image), cliprect.Y is loaded on both ways into the extra-image clip, and the zero register of the record
  test is gone. Beside `spanw` it holds under every order tried of the three declarations there; ahead of the left clip or between the
  two clips it holds or not by where clip_top is declared; at the right clip, where the image loads the 59, it holds only when the spans
  are declared ahead of the record fetch (next point). So the place is a [compiler-local] choice, kept in a parked draft and named in
  its guard, and the real cause in the original is still open:
  something else is live through those clips there (the image has y in edi through the row clip and leaves ebx unused after x's last
  read). With clip_right computed ahead of the clips as well, the record + 1 local below can sit at the SrcPixel store and the regime
  holds (123 lines with registers blind, 534 lines, 6,072 by position): a second value live through the clips buys what the first did.
  The image computes clip_right at the right clip, so that text is banked beside the tools and not in the draft.
- A second arrangement is right where the first is wrong. With `spanw`, TibSun's `spanh` and clip_top declared ahead of the record
  fetch (TibSun's order) and right_clip at the right clip, the extra-image clip is the image's but for 6 lines (cliprect.Y in ecx from
  both entries, SpanHeight reloaded three times), 526 lines in all, and the main clip is further off (the span constant is loaded ahead
  of the fetch, 142 lines with registers blind for 130). The two arrangements differ in which of clip_top and the cliprect.Y value is
  coloured first: where clip_top takes edx, as in the image, cliprect.Y takes ecx at the bottom clip and is carried into the extra clip.
  One text with both was not found (search3.log, search4.log: 500 combinations of declaration places and neutral forms).
- What VC6 flattens (each compiled, byte-identical to its neighbour): chained assignments and the four spellings of a zero-initialised
  local stored to a field; 24 operand orders of the extra image's two source-pointer statements; TibSun's span computed from the field
  against the local; an accessor against the member it returns; local names; the place of an uninitialised declaration; a copy of a
  local (`lock_x`); twelve `int run` and twelve `int start` declarations against one each; the signedness of a field that only
  receives constants. None of these is a lever in a function of this size, and a sweep over them is wasted compiles.
- What does change code: where an initialised local starts (its web's first definition); a loop's form (`while (run > 0)` gives the
  image's copy of the count after its test at 0x52CA34 and 0x52D2C2 and compiles as the do-while form in the other ten run loops, so it
  is one rule for all twelve); a named value that survives (below); which of `this` and its copy the variation loop reads.
- The record + 1 value the image keeps in slot 0x60 has three behaviours by where it is defined. From `IsoDrawData.ImageBase` after that
  store: a scratch register and a slot, the image's shape, 3 lines better, stored 25 instructions later than the image. From
  `IsoDrawData.SrcPixel` at the SrcPixel store, where the image stores it: the record takes ebx for the whole function and the regime
  above is lost (606 lines). From `record + 1` ahead of the SrcPixel store: the local itself takes a callee-saved register and every
  blit loop shifts (781 lines). The same value, three allocations: for a spilled named value try each field it could be read back from.
- Dead initialised locals as a ruler (never kept): in the old text five of them changed every blit loop and ten gave a third
  allocation. Scanned from 1 to 31 on the new text the ruler is periodic: 32 of them compile as none do, and the cycle has five states
  (0 to 3 and 26 to 31 the draft's; 4 to 8; 9 to 12; 13 to 22; 23 to 25), the same five whether the locals are declared at the top of
  the function, ahead of the table builder, ahead of the tile set or ahead of the clip locals; ahead of the blit locals there are two
  states, and inside the extra-image block none. So what the allocation reads is a local's number modulo 32, for the locals declared
  from the clip block on, and a text that is one local short or long ahead of them is in a different state for that reason alone.
  The draft's state is the best of the five (130 lines with registers blind for 134, 219, 215, 134), so the image's differences that
  are left are not a uniform shift of numbers at any of those places (nor at two at once: the five top states against 1 to 31 ahead
  of the blit locals give six states, none better). A ruler that seems to do nothing should be run through a whole
  cycle of 32 before it is called flat.
- Frame slots follow from one spill. In the image the Z normal-draw inner loop keeps AlphaPtr in edx and spills run to 0x60; by the
  dead-parameter pool rule (earliest last reference first) that puts row at 0x58, clip_right at 0x54 and clip_bottom at 0x34, which is
  what the image has. The draft keeps run in edx there, so its three slots are one too low. The slots are not a separate problem.
- A count that falls is read before it is kept. A `pixel` local in the last two extra-image loops gave 502 lines for 537, and reading it
  showed the byte spilled to a frame slot the image never writes: rejected. Declaring the spans TibSun's way ahead of the record fetch
  gave 5,988 by position with a row clip further from the image than before: by-position rewards alignment, not structure. The measure
  used to choose was the diff with registers and slots blind (`rb.py`), then lines, then position.
- Open, in the order they would be worked: clip_top is in ecx for the image's edx and the ClipLeft zero comes from a register (the
  image stores an immediate and stores ClipTop from clip_top's own `xor`; the draft gives exactly that shape only when the two are not
  both zeros, diagnosed with ClipLeft = 1 or clip_top = 5 and never kept, so in the original the two zeros are not pooled: ten orders
  of the stores and the declaration, and the chained spellings, all pool them); in the row clip the image keeps y in edi and loads cliprect.Y twice, the draft keeps cliprect.Y in ebx
  and loads y twice (both follow from the same missing value live through the clips); the builder's cell_offset and span_count
  registers; AlphaPtr against run in the Z normal-draw inner loop; esi and edi exchanged through the four extra-image loops (in the
  image the wrapped pointers are coloured ahead of SrcPixel and the buffer object, in the draft behind them; its reload sequence after
  the pixel store is the draft's in reverse order); the head stores `this` from esi after the copy, the draft from ecx before it.

## The auto-inline limit is 174 IL units for every construct (lane O134, 2026-11-29)

Measured in a front-end lab with VC6 SP3 C2, /O2: a function not declared inline expands at a call site when its IL size is 174 units or less, and not at 176. This held for every construct tried (loops; out-of-line, object and virtual calls; inline and plain callees; if/else; locals; field tests), for callees defined after their caller, members, a root with 120 calls, a callee called twice, and the options /G6, /Ox, /Zi, /Oi-, /Op and /GX. An inline callee's own body does not count toward its caller's size (a 180-unit inline callee costs 4). Braces on a one-statement block cost 2 units each. So when a function the image expands is over 174, look for a smaller real spelling first; its callees' sizes do not help.

## A refused nested site at a function's first lookup can be one more inline call in a helper around the lookup; a switch lays its default out first; a site after a knife-edge helper starves it (found in the rebuild (lane O135))

Found in the rebuild (lane O135, Opus): wonline CChatEventSink::OnFind 0x762F70 (2,867 B) is exact, and all 436 wonline rows
with it, when the first lookup `g_BuddyStatus.getValue(g_BuddyFindName, status)` sits in an inline helper whose body makes one
more inline call after getValue and is over the 40-unit free size. Held, not landed: the second call is a test whose result OnFind,
the helper's only caller, discards (tail_state, patch private/dossiers/o135/onfind_o135_held.patch). About 120 compiles; tools in
private/dossiers/o135/tools (h.py and run.sh: an edit script over the unit with the guard open, score and call difference).

- The window, measured. The root budget at the top is between 430 and 460 constant stores of spend (about 2,600 to 2,770 units),
  so S is about 1,350. A bare wrapper (RobinDigitalPro's 1.001 Lookup_Buddy_Status, static, `__forceinline`, a member, the
  dictionary as a parameter) changes nothing (`__forceinline` also expands shrinkVector); padding the wrapper with 1 to 20 stores changes nothing; one empty inline call after
  getValue in it refuses keyHash 0x767CD0 and the 48 units it gives back expand shrinkVector 0x767B20; that call plus one store (the
  wrapper now charged) is the image's call list. Ten real bodies reach it (`if (!getValue(..)) return(false); return(Is_X(status));`,
  `found && Is_X(status)`, `getValue(..); if (Is_X(status)) return(true); return(false);` and seven more); `return(Is_X(..))` and
  `return(getValue(..) && Is_X(..))` are too small. Robin's notes on 1.001's OnFind 0x350070 say the same: their draft, with the wrapper, is one inline site short.
- The getValue level is part of the window: the twin's own lookup (getPointer, then `if (previous) status = *previous;`) moved
  into the helper, with the test written plain or through an inline predicate (a second site whose result is used), leaves
  keyHash expanded. The second call has to follow getValue, where OnFind has nothing left to use it for.
- Where the helper is defined matters for the unit's count rows: defined ahead of the sink class, Pick_Lobby 0x744090 (a
  declaration-count row) is 4 B off; with only a prototype ahead of the class and the definitions with the buddy functions (ahead of
  Can_Join_Selected_Buddy) every row is exact. VC6 inlines a helper whose body comes after the caller, as long as it is declared first.
- A real second caller was looked for: Selected_Buddy_Unavailable 0x756140 computes the same test, but any inline call after its
  lookup (the helper, or the test as a function) moves its `push esi` past the early return (4 B), in about thirty forms; so its
  original had none.
- The buddy part has no slack after the queue: one empty inline call anywhere in the own-find part (after Service_Buddy_Find_Queue in
  source order) halves the queue's share and its removeHead chain goes out of line (0x7667C0, 0x7667E0). So no own-find helper called
  at the end can work, plain or `__forceinline` (the call is a pending site, and the own-find text, about 640 units, leaves the root:
  measured starved), and neither can a buddy helper called first (the root budget halves).
- Text order against layout. The LoadString lines put the own-find text (7003-7018) ahead of the buddy text (7086-7106), and the
  71 lines from TXT_FINDFAILED to OnNetStatus's TXT_WOL_CONNLOST are 1.001's count exactly (6040 to 6111). `if (len == 0) {own}`
  with or without else lays the own-find out first (441 lines); `switch (g_BuddyFindName.length()) { case 0: {own} default: {buddy} }`
  lays the default out first, the image's order, with the own-find text first, but the frame grows 4 B (0x1D0): the image shares the
  own-find's WideWstring slot with status, which needs the own-find's IL after status's last use. The line evidence is strong for
  the file's order and the compiler leaves it unexplained; the exact form keeps the if / else.

## A blit state that only one function uses is a file static: internal linkage lets VC6 keep its fields in registers across calls; #pragma pack(1) on a struct of aligned fields reverses the order of its cached fields (found in the rebuild (lane O133, high))

Found in the rebuild (lane O133, high): isotype IsometricTileTypeClass::Draw_Tile 0x52C230 (6,967 B) is not exact; its parked draft moved
from 5,709 to 3,876 bytes by position, 537 to 221 instruction lines, 188 to 100 hunks, and from 130 to 57 lines with registers and frame
slots blind. About 1,680 compiles in the box (13:20 to 15:32Z); tools in `private/dossiers/fable/o133_tools`. No reference tree has a matched text (the reference
grep over ra2-decomp with its attempts log to 2026-11-27, mischa85, both Robin trees and the TibSun archive found none; all of them declare
the struct packed and the variable global).

- Two declarations, not statements, held most of the difference. Both are outside the function and neither changes the layout:
  1. `static IsoBlitState IsoDrawData;` (file scope; a function-local static compiles the same). The image's .text refers to the block only
     from Draw_Tile (a scan of every 32-bit operand for 0xA52F08 to 0xA52F72: no other function; the assembly blitter gets a pointer). With
     external linkage VC6 must assume any call (Lock, Get_Buffer_Offset, the Surface virtuals) can change the fields, so it reloads them;
     with internal linkage it keeps them in registers across those calls, as the image does. Alone: 537 to 261 lines; with item 2: 221. All
     four extra-image loops became the image's, the Z normal-draw inner loop now keeps AlphaPtr in edx and spills run to 0x60 (lane F146's
     open item), and every parameter slot from 0x30 to 0x70 has the image's reference count (the frame slots below 0x30 are still in another
     order). The other unit-only globals of the function (the three span tables and the two flags) compile the same static or not.
  2. No `#pragma pack(push, 1)` around the struct (every field is 4-byte aligned, so the layout is the same; only sizeof changes, 0x6A to
     0x6C, and the image leaves 0xA52F72 to 0xA52F77 unreferenced). After a store through a pixel pointer VC6 reloads every cached field of
     the struct, and the order of those reloads is the order of the fields' first appearance in the function (measured: a dead local reading
     one field at the top moves that field to the front of every reload sequence; constant dead locals do not; a reference in another
     function of the unit does not). The image's order is the reverse of the draft's in all four loops where it shows (SrcDepth, SrcPixel,
     AlphaPtr, DepthPtr, DestPtr for DestPtr ... SrcDepth; AlphaPtr, DepthPtr, SpanHeight for SpanHeight, DepthPtr, AlphaPtr), and removing
     the pragma gives exactly the image's order everywhere (537 to 525 lines alone). So a packed struct's fields are listed one way and an
     unpacked one's the other way: a reversed reload order of a global struct's fields is read as its packing, not as its statement order.
- Read this way, the reload sequences at a pointer store are a census of the first-appearance order of the cached globals: compare them
  before searching statement orders. A dead local initialised from one field (diagnosis only, never kept) shows which order a change gives.
- What is left (221 lines): clip_top is coloured ahead of the scratch temporaries of the clip block and takes ecx where the image has edx,
  so the cliprect.Y value carried from the bottom clip into the extra-image clip takes edx for the image's ecx (72 lines there; the reverse
  arrangement below has them right); the extra-image entry loads the record ahead of cliprect.Y and needs a jump where the image shares the
  record load (a cliprect.Y reference anywhere ahead of the left clip gives the image's order, one placed after it does not; diagnosis only);
  the ClipLeft zero pooled with ClipTop's (types, orders and declaration places of the three clip locals all flatten); y and cliprect.Y the
  other way round in the row clip; the builder keeps cell_offset in edx through the scan where the image builds the mask in cell_offset's
  register and reloads it; the head's store of `this`. The early right_clip declaration is still needed (at the right clip, TibSun's and the
  image's place for the constant, the regime is lost, 288 lines; declared early and assigned late it compiles as late; a 31-step dead-local
  ruler on that text never restores it), so it stays a [compiler-local] choice.
- A second arrangement is right where the first is wrong: spanw and clip_top declared ahead of the record fetch with right_clip at the right
  clip (TibSun's order) gives 190 lines and 55 with registers blind, the extra-image clip 3 lines off, but the head, the builder and the
  main clip further off and 6,618 by position (the 60 is then loaded ahead of the fetch, where the image loads it after the record test).
  With `next = this` it is 191 lines and 49 with registers blind. No text with both was found: 19 single toggles and 36 pairs from each
  arrangement (declaration places of the five clip locals, TibSun's row clip, `next = this`, the members read directly, the count used
  directly, work as two ints, clipped_out and skip_extra moved, clip_right and clip_bottom early, lock_x, the record + 1 local at the SrcPixel
  store, TibSun's drawer reuse, tileptr->Get_Image_Data()), and six builder declaration orders (one line at best). Flattened here as well:
  SrcPixel and SrcDepth as `unsigned char *`, the ClipLeft and ClipTop field types, isotype.h without its pack(4), the combined extra-image
  condition, `surface.Lock(work)`, work reused for the extra origin, a TibSun `drawtest` copy, tileptr declared then assigned.
- Three evidenced forms each lose the regime on their own: right_clip at the right clip (above); TibSun's `tileptr->Get_Image_Data()`
  (the image stores the variation pointer's slot from esi after the copy, which is that form's head; alone 342 lines, the record takes
  ebx; no ruler state restores it); and the record + 1 value defined at the SrcPixel store, where the image stores its slot (TibSun's
  `drawer = (LightConvertClass *)IsoDrawData.SrcPixel;` or a new local; alone 271). The last one keeps the regime only when clip_right is
  also computed ahead of the clips (a second early web through the clip block): 211 lines, 82 hunks, 55 with registers blind, the fog
  loops' ImageBase caching right (830 to 1100 exact), but clip_right computed and spilled where the image has nothing, 6,992 B and 6,517 by
  position; with tileptr->Get_Image_Data() too it is exactly 6,967 B and 2,508 by position but 280 lines. Applied together with right_clip
  late, the three evidenced forms give 488 lines. So the early webs stand in for something else the original has, not for these forms;
  the held texts are beside the tools. The closest by structure found (200 combinations over the evidenced forms, ev.log):
  tileptr->Get_Image_Data() with the drawer reuse, clip_right early and NumTileTypesInSet read through `this` (the image reads it
  through tileptr's esi), 46 lines with registers blind, 217 lines, 93 hunks, but 6,688 by position.
- The static block opens a lever class of its own: a read of a field where the draft reads the local it was just stored from keeps a
  cached-field web alive through the clip block, as the early right_clip does. With right_clip at its evidenced place and clip_top
  declared ahead of the fetch, `if (work.X + IsoDrawData.SpanWidth > clip_right)` gives 158 lines, 81 hunks, 48 with registers blind
  (the extra-image clip 3 lines off, 830 to 1100 exact), but the read compiles to a load the image does not have and the tile set is
  spilled, 6,368 by position. Field reads in the left and row clips' tests and in the overhang move the regime as well (p53/p54); none
  is the image's code, so they point at the kind of web the original has, not at its text.
- The one choice that carries the rest (diagnosis only, never kept): any read of clip_top after the table offset is formed (a second
  `IsoDrawData.ClipTop = clip_top;` just after `table_off`, or after the three row-table stores) keeps clip_top alive beside table_off,
  and then clip_top takes edx as in the image, cliprect.Y takes ecx from the bottom clip into the extra-image clip, and the regime holds:
  152 lines with the store just after table_off (the extra-image clip 72 to 3 lines, the main clip 37 to 13), 186 after the row-table
  stores. The image has no such store (five ClipTop stores, as the draft) and forms table_off in clip_top's own register, so the original
  reaches the same colouring another way. Spellings that do not: the offset written out in each index (clip_top takes edx but the regime
  goes, 277), clip_top reused as the offset, clip_x += the row offset, the clamps swapped, ClipLeft clamped on the field, the field read
  back for the clamp (TibSun's clip_y), clip_top declared at the function's top (274).
- Calibration used: no for the two declarations (evidenced by the image: the cross-reference scan and the reload orders); F146's early
  right_clip stays flagged in the guard.

## Draw_Ellipse: decision loses ebp to top in every natural text; no count window, order, per-half variable or helper form moves it, and lab probes size the gap (found in the rebuild (lane O142, max))

Found in the rebuild (lane O142, Opus max standing in for the Fable lane): xsurface XSurface::Draw_Ellipse 0x7746C0 (1,478 B) stays at
1,254 bytes by position, 396 instruction lines, 70 hunks; no draft change and no label change. About 525 compiles in the box (15:35
to 16:20Z); scripts in `private/dossiers/fable/o142_tools` (v.py substitutions on the guarded draft, b.py batches, d.py diff, p1..p16 the
variant sets). Reference grep over every tree in private/reference (Draw_Ellipse, 7746c0, 7bb350): no matched text. ra2-decomp's YR twin
0x7BB350 is unmatched (39.6 in its log), Robin's 1.001 renderer (int x, y signature) is the near miss, TibSun and mischa85 carry the renderer
unmatched, Renegade's wwlib xsurface has no ellipse. codex2's packet (best 1,159 by position at 1,456 B and 451 lines) is a different size
from the image, so not a better draft.

- Read with lane F96's two indicators from the image (cliprect.X loaded into ebp in the entry block; `sar ebp, 2` for decision). Neither
  appears in any natural form measured here.
- Flat, one object code each: the declaration order of every local (12 orders, decision first to last); 63 declaration-count windows
  (k unrelated `struct` declarations ahead of the function, k = 1 to 63), so the contest is not a mod-64 symbol tie and no [count-anchor]
  reaches it; one or two decision variables; fresh part-2 variables for xterm, yterm, product and the squares; ypos at function scope or
  written into each test; top and bottom written as expressions (VC6 value-numbers them into the same webs as the named locals); named
  call results (Stride, Lock, Unlock) and Lock(Point2D(0, 0)) written out; explicit xleft and xright counters with each pointer started
  from its own counter (copy propagation folds them; frame 0x3C).
- Bytes move, registers do not: the pointer setup's statement order (1,246 to 1,254 by position, 396 to 443 lines), the end pixels
  through the Point2D operators (point + Point2D(0, rady): 1,354 to 1,410), xterm derived from the counter (2 * rady_squared * x: 1,253 to
  1,296 at 1,488 B), the clip and pixel-point forms in 63 combinations and 296 random combinations with the orders (best by position
  1,216 at 1,488 B and 414 lines; best on both measures 1,251 by position and 383 lines at 1,472 B with 81 hunks, a mixed clip spelling for 3 B and the image's
  size lost, so not kept).
- Lab probes (diagnosis only, none kept) size the gap. With top's read after Lock removed, cliprect.X takes ebp at the entry (this text does
  carry the clip X value across the first Put_Pixel, so at the entry it is top against that value alone), but radx_squared then takes ebp
  from decision; two decision probes on top of that give `sar ebp, 2`. With top present, eight probes in the decision test do not. With
  loop 1's plots removed pitch beats decision, with part 2 removed a loop counter does: decision is weak in this loop-1 text itself, not
  because of the plots or part 2. The original's loop 1 therefore gives decision about two more weighted references than any spelling
  here, and top less weight than this text gives it, with no instruction of its own.
- Calibration used: no.

## Draw_Ellipse: with part 1's row offsets written into the pointers the ebp contest is decision against pitch, and one pitch reference decides it (found in the rebuild (lane O144, max))

Found in the rebuild (lane O144, Opus max standing in for the Fable lane): xsurface XSurface::Draw_Ellipse 0x7746C0 (1,478 B) stays at
1,254 bytes by position, 396 instruction lines, 70 hunks; no draft change and no label change. About 270 compiles in the box (16:28 to
17:13Z); scripts in `private/dossiers/fable/o144_tools` (v.py and b.py as O142's on this worktree, a1..a17 the variant sets, hy.py and
rb.py the Robin-form bodies). Read by the same two indicators (cliprect.X in ebp at the entry, `sar ebp, 2`).

- Flat (the draft's bytes): twelve spellings of the flat step (the update inside the test, `decision = decision + ...`, operand orders,
  `> -1`, `!(< 0)`, `0 <=`, the y-term step as `-=`, `=` or nested in the decision update, `* 2` or a doubled add); the initial decision
  in two or three statements; the offsets as `top * pitch` or in the other order; a dead early definition of decision (removed before
  allocation, so the conditional blocks ahead of decision's definition are not reached that way). VC6 flattens all of them.
- The lever (lab reading). With part 1's two row offsets written into the four pointer expressions (`&buffer[pitch * top - x + point.X]`,
  no named bottom_offset or top_offset in part 1), top's web drops below the others: top_offset alone inline gives bottom ebp, both
  inline give pitch ebp for the whole function. The contest is then decision against pitch, and it sits on one pitch reference: every
  form with part 2's two multiplications of pitch by point.Y (8 imuls) gives pitch ebp, every form where they are one (7 imuls: both
  offsets `pitch * point.Y`, which CSE joins, or TibSun's left_offset and center_offset) gives decision ebp with `sar ebp, 2` and the
  image's entry block (cliprect.X in ebp, top and bottom stored, the first plot's row spilled as the image's): best 1,051 by position,
  338 lines, 52 hunks, but at 1,472 B and frame 0x3C, so not kept (the image multiplies twice, from memory). With the multiplications kept,
  three decision probes do the same (1,155 by position, 297 lines, 49 hunks at 1,504 B, frame 0x3C; two do not).
- So the original has both multiplications and still a pitch about one reference weaker than decision (or decision about three probe
  weights stronger) in a text whose part 1 offsets are probably not named. Part 2 is the place to read next: this text's loop 2 hoists
  `2 * pitch` into eax and holds the constant 2 in esi, while the image recomputes `2 * pitch` from memory each turn and holds
  steep_decision in eax, cliprect.X in ebx and cliprect.Y in edi there (cliprect.X is one long web split into pieces: ebp at the entry,
  ebx in loop 2, memory elsewhere).
- Robin's 1.001 text under this signature: 1,246 by position at 1,440 B (53 hunks, 480 lines). Its entry block is the image's (cliprect.X
  in ebp, top and bottom stored) and decision takes ebx, because its part 2 (one centerRow product, pointers from the counters) leaves
  radx weak; with the image's part-2 shape radx takes ebx and decision loses its register (four forms, 1,300 to 1,392). Robin's part 1
  with this draft's part 2 (32 combinations of written-out or helper clip tests, a named product or not, `int y` or pt.Y, ypos named or
  not): 1,340 to 1,388, no register.
- Bytes, not registers: written-out clip tests mixed with the helper (60 combinations; the first spelling decides every site, 1,259 at
  1,472 B or 1,401 to 1,431); part 2 without the squares' recomputation (1,245 at 1,472 B, 417 lines); explicit xleft and xright counters
  with inline offsets (frames 0x38 to 0x40); part 2 without the counters' second assignments (1,251 to 1,429 at 1,472 B or more);
  cliprect.X probes in the end tests (top keeps ebp).
- Also flat, on the draft and on the inline-offset text: either loop as `do { .. if (more) { plots } } while (more);` or as
  `if (more) { plots; continue; } break;` (VC6 threads both to the same loop), and an unused address of pitch (dropped).
- Calibration used: no.

## Init_Control_Animation: only Is_Animated_Control's reads move the window/parent exchange, and no natural join gives the mode-4 stores their own block (found in the rebuild (lane O145, max))

Found in the rebuild (lane O145, Opus max standing in for the Fable lane): ownrdraw OwnerDraw::Init_Control_Animation 0x5E8130
(1,110 B) stays at 778 bytes by position, 223 instruction lines, 49 hunks; no draft change and no label change. About 85 compiles in
the box (17:14 to 17:49Z); scripts in `private/dossiers/fable/o145_tools` (v.py as O139's on this worktree, g1..g11 and hv.py the
variant sets, dd.py the normalized diff). Read by O139's indicators (parent's and zero's registers at the entry, the parent home at
[esp+0x14], the count of mode-4 store copies).

- The image's allocation, read off its listing: window in ebx until Is_Animated_Control's GetDlgCtrlID, then from its parameter slot
  (Art, Shape, Loops and SetTimer all reload it); parent in edi for the whole function with no home store; zero in ebp, given to
  Is_Animated_Control's kind and re-made in ebx after the true test (`xor ebx, ebx`, hence `mov byte ptr [esp+0x1b], bl` for
  allocated). The draft gives up parent instead (home at [esp+0x14], ebp reused), keeps window in ebx and so puts animated in
  window's parameter slot, and with a register free there CSEs GetDlgCtrlID's import into edi across the mode-3 and animated blocks;
  the image cannot (all four registers live), so the import is called through memory both times.
- Lab map, one read replaced by a constant (probes, not kept): of the window and parent reads only Is_Animated_Control's move the
  registers. Its parent read as 0 gives the image's entry registers (parent edi, zero ebp; 1,035 by position but 151 lines; the home
  stays); its window read as 0 gives 166 lines; Control_Animation_Art's window read as 0 gives 146 lines. The Shape, Loops and
  SetTimer reads, Get_Record's and the tested arm's reads change nothing on their own. No read removal, single or paired (Is_Animated's
  parent with Art's window: 767, 145 lines), removes parent's home at [esp+0x14]: the home is not a reference count.
- The mode-4 copies: the image's three `animated = 1; PictureMode = 4` copies sit wherever the draft has a `jmp` to the then-block
  (after the 0x6eb and 0x103 tests), so they are tail copies of a two-store block that ends in a jump to the shape test; the draft
  schedules the animated store after the shape load inside one block. Every natural way to give the shape test a second predecessor
  compiles to the draft's bytes: mode 3 sharing the shape load (both store orders), Is_Animated_Control as its own `if` after the dead
  mode-3 arm, an `animated &&` test after the mode join (VC6 drops the dead arm and threads the flag before blocks are formed).
  `if (animated) { if (shape == NULL) ... }` and per-arm animation pointers fall to the 1,028 attractor (zero in esi, one copy).
  A `record->PictureMode == 4` test in place of the flag after the mode join is not folded (VC6 forwards no store across the join):
  it keeps a `cmp dword ptr [edi+0x70], 4` the image does not have (865 by position at 1,110 B, zero ebp, no home, record in edi);
  inside the non-image arm it falls to the 1,028 attractor.
- Flat or worse: a typed `unsigned int key` copy of parent for the else arm (copy-propagated, the draft's bytes; a self-initialised
  copy in a first generator gave 773 and was discarded), HWND copies of parent or of window (1,028), animated declared at the top
  (872, 892) or as an int (931), no early return (993), Get_Record against `getPointer(key, &record)` in each helper (flat; Art's moves
  the inline budget, 944 B), the shape load as an inline helper (912 B: Art and Shape are no longer expanded).
- Next: the construct that gives the two mode-4 stores their own block before registers are given out; with it the block count of the
  animated region changes, which is where the window/parent decision is made.
- Calibration used: no.

## Draw_Ellipse: VC6 hoists loop 2's `2 * pitch`, which ends pitch's web before the loop; any text that keeps pitch read inside loop 2 gives decision the image's ebp (found in the rebuild (lane O146, max))

Found in the rebuild (lane O146, Opus max standing in for the Fable lane): xsurface XSurface::Draw_Ellipse 0x7746C0 (1,478 B) stays at
1,254 bytes by position, 396 instruction lines, 70 hunks; no draft change and no label change. About 155 compiles in the box (17:50 to
18:25Z); scripts in `private/dossiers/fable/o146_tools` (v.py, b.py and d.py as O144's on this worktree, ind.py the register
indicators, s0..s13 the variant sets, xsurface_*.cpp the measured bodies). Base: O144's inline-offset text (part 1's row offsets
written into the four pointers, both part-2 `pitch * (point.Y +/- pt.Y)` products kept, 8 imuls). Read by the two indicators.

- The mechanism. In every compiled form so far VC6 hoists the loop-invariant `2 * pitch` out of loop 2 (into pitch's own register,
  `add ebp, ebp` ahead of the loop, or into edx when pitch is in memory), so pitch's web ends at the part-2 set-up. The image reads
  pitch inside loop 2 on every pass (`mov ecx, [esp+0x2c]; add ecx, ecx`), so its pitch is live through loop 2 and pays that loop's
  live-through penalty (the Scout1212 priority model). Lab probes that only keep the loop-2 read in the loop (a volatile read of pitch,
  a pitch-plus-volatile-global step, or pitch's address stored to a global), with both products kept, give the image's entry block
  (cliprect.X in ebp), `sar ebp, 2` for decision and the image's loop-2 registers: 1,105 by position, 182 lines (mostly frame
  offsets) at 1,472 B and frame 0x3C. So O144's "one pitch reference" is pitch's loop-2 reference surviving the hoist.
- A natural text with that effect (not kept): the steep loop's pointer steps written per arm, the decision arm stepping diagonally
  (`bottom_right += pitch - 1; top_left -= pitch - 1; top_right -= pitch + 1; bottom_left += pitch + 1;`) and an else arm stepping
  straight (`+= pitch` / `-= pitch`), `yterm` and `pt.Y` after the join. VC6 reads pitch in each arm (nothing to hoist), and decision
  takes ebp with both products: 1,083 by position, 198 lines, 63 hunks at 1,488 B; with part 2's repeated xleft/xright assignments
  dropped 1,060, 208 lines at 1,472 B; with that and loop 1's clip tests written out 1,098, 186 lines at 1,472 B (frame 0x3C in all).
  Not kept: the image's own loop 2 has the draft's shape (the one-pixel steps in the arm with immediates, the row step after the join),
  which VC6 folds differently (`lea r, [r + 2p - 2]` per arm here), and the image's size and frame are lost. Writing the row steps in
  both arms after separate one-pixel steps folds to the same code; the whole tail in both arms is not merged (1,536 B, frame 0x40).
  The per-arm form in loop 1 as well, or on the named-offset draft, or with xleft/xright counters in loop 1, loses the register again.
- Flat for the hoist (pitch keeps ebp in every one; the plain spellings are byte-identical, 1,417 at 1,504 B): `2 * pitch`, `pitch + pitch`, `pitch << 1` and `pitch * sizeof(short)` on
  char-cast pointers; the loop-2 statement orders (pt.Y, yterm, counters ahead of the pointers); part 2's offsets inline or in the other
  order; the loop as a goto loop (VC6 finds it); one decision variable for both loops; written-out clip tests in either or both loops;
  pitch as `register`, `const`, `unsigned`, `long`, a `const &` to the shifted value, or declared then assigned; `unsigned short`
  pointers; an unused pointer to pitch (dropped); 63 declaration-count windows (k unrelated struct declarations, all 1,417).
- Not the mechanism: one row-step use instead of four is still hoisted (so it is not a CSE threshold), and plots as indexed stores
  (`buffer[bottom_offset + xright]` with stepped row offsets, or `buffer[pitch * (point.Y + pt.Y) + xright]`) are not strength-reduced
  into the image's four stepped pointers (1,392 and 1,328 B, pitch keeps its register).
- Next: the loop-2 text with the image's shape (one-pixel steps in the decision arm, the row step after the join) whose row step VC6
  does not hoist or whose hoisted value loses to the loop's webs; the per-arm and probe forms above are the targets to compare with.
## A frame read slot by slot names a struct local's fields as separate scalars; a constructed Point2D ahead of a multiply fixes its operand order; two numbering ties that never come right together under a ruler can come right together under one real statement (found in the rebuild (lane O143, max))

Found in the rebuild (lane O143, Opus max standing in for the Fable lane): isotype IsometricTileTypeClass::Draw_Tile 0x52C230 (6,967 B)
is not exact; its parked draft is unchanged (3,876 bytes by position, 221 lines, 100 hunks, 57 with registers and slots blind). About
1,000 compiles in the box (16:27 to 18:19Z); tools, labs, logs and held texts in `private/dossiers/fable/o143_tools`. Reference grep
over every tree: no matched text.

- Read the frame before the registers. The image's seven local dwords, by reference census (size first, then references, then the
  earlier last reference, the layout rule of Scout972): the clipped lock X (5 references), lut (4), the tile pointer (3), rowcount (3),
  loop_pos (3), the clipped lock Y (2), aremap (2). The lock X and Y are two separate 4-byte variables; the draft's `Point2D work`
  is one 8-byte object, which the layout sorts after every dword. Measures with frame slots blind cannot see this; compare "slots in
  view" with "slots blind" (sv.py) on every candidate.
- Two texts give that frame exactly: two ints (`int work_x = x; int work_y = y;`), or the unclipped point kept as `Point2D work(x,
  y)` with `int lock_x = work.X; int lock_y = work.Y;` clipped in its place and the extra image's origin from work.X/work.Y; in both
  the tile pointer's slot needs `next = this` and `next != this` to sort after lut.
- Two ints flip the operand order of `height * set->Height` (load height, imul by the set field; the image loads the field and
  multiplies by height) in every ruler state and every placement; BaseDepth's spellings compile the same. A constructed Point2D
  ahead of the multiply restores it (a dead `Point2D probe(1, 2)` ahead of the use_z block does, one after it does not; diagnosis
  only): the original constructs a Point2D from two arguments before that point, which the unclipped-point text does. An inline
  construction changes a later commutative operand order that no spelling of the operation itself reaches.
- The extra-image entry order (cliprect.X, cliprect.Y, then one record load shared by both entries) and the operand order of
  `&RowAlpha[AlphaWidth]` in a loop-exit reload group are both numbering ties (they move with a dead-local ruler of period 32), and
  under a uniform ruler they are never right together: in all 31 states of either frame text one of them is wrong. A real statement
  that changes which variable is numbered where (`next = this`) puts both right at once. A pair of ties that a ruler cannot satisfy
  together is a sign that the original's numbering differs between the two places, not by a uniform shift.
- Named live copies (a `num` for NumTileTypesInSet, removing `startcol` or the run temporary) compile the same and do not move the
  ruler state; dead initialised locals do. The ruler counts definitions that survive to numbering, not declarations.
- The static-field cache, read in a lab: VC6 keeps each unaliased static field read later in its own register across joins and
  stores its zero from that register (no pooling between two cached fields); a field that cannot keep a register is stored as an
  immediate and reloaded. The image's ClipLeft (immediate, reloaded at its clamp) and ClipTop (stored from edx, compared from edx)
  are that pattern. In the function the cached ClipTop never got a register in any form tried, so the draft's local clip_top stays.
- Costs left on the frame texts: with `next = this` the tile pointer's NumTileTypesInSet read takes ecx, the halfbright mask moves
  from cx to dx and the scratch rotation before the table builder shifts by one (17 lines). With O133's diagnostic second ClipTop store
  on top, the frame text is 156 lines and its extra-image region one line from the image: the frame forms and clip_top's colouring add.
- clip_top's register follows its web's extent: declared just ahead of the record test (its zero then materialized ahead of the test and
  used for the test), clip_top takes edx as in the image, but the record test and the allocation from the head on move (256 lines);
  kept alive past the table offset (O133's diagnostic store) it takes edx with the regime kept. The original's clip_top web is longer
  or lighter than the draft's at one end; no natural statement found for either end.
- Calibration used: no.

## The record + 1 local at its evidenced place loses the regime alone and keeps it beside a second early clip value; a copy-initialized Point2D moves the allocation where no dead local does (found in the rebuild (lane O147, max))

Found in the rebuild (lane O147, Opus max standing in for the Fable lane): isotype IsometricTileTypeClass::Draw_Tile 0x52C230 (6,967 B) is
not exact; its parked draft moved from 3,876 to 2,245 bytes by position, 221 to 204 instruction lines, 100 to 87 hunks, 57 to 39 lines with
registers and frame slots blind, and to the image's size (6,976 to 6,967 B). About 700 compiles in the box (18:26 to 19:35Z); tools, labs,
logs and the held text in `private/dossiers/fable/o147_tools` (O143's v.py/b.py/sv.py/reg.py/rb.py on this worktree, go.sh, gen.py: a toggle
generator over the new base, ruler2.py: a dead-local ruler at any anchor, label.py, rec.py). Reference grep over every tree: no matched text.

- Start from the evidenced place, then look for what keeps the regime. The image stores the record + 1 slot (0x60) at the SrcPixel store
  (0x52C724). Defined there (`unsigned char * image = (unsigned char *)IsoDrawData.SrcPixel;` right after the store), the local alone makes the
  fog loops, the depth-end compare and the slot stores the image's (830 to 1100 exact, 400 to 560 exact) and loses the regime upstream (271
  lines: Height out of ebx in the variation loop, x out of ebx at the left clip, a zero register at the record test). A search over toggles on
  that base (32, 128, 120 and 48 combinations) finds the regime back with one more early value through the clips: `clip_bottom` computed with
  the early declarations (on that base after right_clip, ahead of it 6,485 by position; the final order is in the row-clip point below)
  gives 214 lines, 55 with registers blind, 3,213 by
  position at the image's size; without it 274, and with right_clip at its evidenced place as well 309. So with the record + 1 local where the
  image has it, the original keeps two values live through the left and row clips that the draft writes as early declarations (right_clip and
  clip_bottom, both [compiler-local] in the guard; the image computes both later). `skip_extra` declared early is threaded away (flat).
- The frame-evidenced text joins in: on that base O143's unclipped `Point2D work` with the clipped lock_x and lock_y and `next` started from
  and compared with `this` keeps the image's frame, head store and multiply order, and it is part of the best rows (without the frame text 206
  lines but 5,608 by position). On the final text each of work's uses compiles the same read from x and y instead (the lock inits, the
  extra origin), but with none left the construction goes, the BaseDepth multiply flips and the draft is 214 lines (49 with registers
  blind): the lever is the constructed point, kept live by at least one use. So `work` is a copy of the parameters in the type the
  original constructs there; whether that reads as a readability alias is a ruling for any exact landing.
- A spelling that a dead local does not reproduce: `Point2D work = Point2D(x, y);` in place of `Point2D work(x, y);` takes the draft from 214
  to 207 lines (48 with registers blind, 2,243 by position) and makes the alpha-only end check's multiply order the image's (1100 to 1200
  exact). One to sixteen dead initialised locals at the top or just ahead of the declaration give other states (237, 242, 358 lines), never
  this one, so the copy-initialization (a constructed temporary copied in) acts on the allocation otherwise than a numbering shift. The tree
  and TibSun use this spelling for Point2D locals elsewhere (`Point2D point = Point2D(...)`). Try it beside the direct form whenever a
  constructed point is a lever.
- The row clip in TibSun's order on this text (spanh and clip_top computed from cliprect.Y, the SpanHeight and ClipTop stores, lock_y set
  last) together with clip_bottom declared ahead of right_clip gives the image's row clip but for its registers: cliprect.Y loaded twice
  (test, then the work value) and y kept, where every earlier text kept one cliprect.Y and loaded y twice (F146's and O143's reading): 207
  to 204 lines, 48 to 39 with registers blind. With TibSun's order all 24 orders of the four early declarations (spanw, clip_top,
  clip_bottom, right_clip) give 204 lines but the six with clip_bottom last (213, 214); the landed text keeps F146's order and puts
  clip_bottom ahead of right_clip. Either change alone is flat or worse (TibSun's order with clip_bottom last 213 at 6,976 B; clip_bottom
  ahead of right_clip with the old row order 207 at 6,523 by position). So the "split comes from the allocation" (O143) was the allocation
  of that text: once the regime is the image's, TibSun's statement order is the image's row clip. Each of the landed changes was checked
  by reversing it on the final text (every reversal is worse: 211 to 241 lines), and a 31-step dead-local ruler on it finds no better state
  (207 to 354 lines).
- Held, not landed: the same base with `clip_right` early and Get_Image_Data through tileptr is 176 lines, 45 with registers blind (the
  extra-image clip 72 to 29 lines), but 6,758 by position at 6,976 B, with this and tileptr both given homes at the head
  (o147_tools/isotype_held_cre_gi_176.cpp); with the copy-init it is worse (180, 54).
- What is left on the landed text (204 lines): clip_top in ecx for the image's edx, so the extra-image clip is the image's with ecx and edx
  exchanged (70 lines; its entry order is now the image's). O133's diagnostic second ClipTop store after table_off, on this text, gives 149
  lines with that region one line off: the clip_top web's extent is still the largest single lever. Natural forms that do not move it here:
  clip_top first or last among the early declarations, the clamps swapped, the table offset's operand order, ClipTop stored ahead of
  SpanHeight in the row clip. Then the tile count read through ecx (the halfbright mask in dx, the scratch rotation before the table
  builder), the builder's cell_offset, the ClipLeft zero, y in ebx for the image's edi in the row clip (edi holds the early right_clip),
  clip_bottom's place, one reload order in the blended-fog wrap loop. Also not it: the offset written in one or all of the row-table
  indexes in place of table_off (clip_top then takes edx and the extra-image clip is 3 lines off, but the run-length address is formed
  otherwise, 180 lines and 63 with registers blind at 6,976 B), TibSun's ClipTop read back (284), TibSun's extra-clip spellings
  (`record->ExtraWidth` in the left clip: the regime goes, 298).
- The angle-1 head forms on the frame text, measured: tileptr defined after the mask store or inside the variation block is folded into this
  (363 lines, this in ecx); next declared ahead of the count, the count read through next, or `int num` (TibSun) are flat or worse; with every
  loop use through this and Get_Image_Data through tileptr the fog loops are exact but this keeps ecx (263), and a 31-step dead-local ruler on
  that text gives this in ecx or ebp, never esi. The ClipTop field forms (no clip_top local) keep the field cached in a register but pool its
  zero with ClipLeft's and compare it unsigned (jbe for the image's jle); with signed fields 224 lines. A lab with the unit's options shows
  the three zero patterns: ClipLeft and ClipTop from clip_top's register (low pressure), a separate zero web for both (the draft), and the
  image's ClipLeft immediate with ClipTop from clip_top's register, which no form reached.
- Calibration used: yes (clip_bottom's early place and declaration order and the copy-init spelling were found by search and are named
  in the guard; the rulers and the second ClipTop store were diagnosis only, never kept).

## Set_Map_Dimensions: the matched twin is one bitfield-copy link from the image; which loops run on their own counters decides it, names and placement do not; a header form that turns a count row with no anchor candidate is taken only in part (found in the rebuild (lane O149, max))

Found in the rebuild (lane O149, Opus max standing in for the Fable lane): map MapClass::Set_Map_Dimensions 0x5484E0 (5,335 B) exact on
its image-derived bound, with all 334 map rows, the two rows it emits (AbstractClass::operator= 0x56A9F0, TPoint2D<short>::operator+=
0x56AA20) and every row of the 19 units that include tube.h. About 550 compiles (19:15 to 20:15Z); tools in
`private/dossiers/fable/o149_tools` (m.py one compile scoring the function, its site state and Zone_Reset; ts.py toggles over the twin
port; b.py batches; sub4.log the 385-set search; matrix*.sh the tube.h forms).

- ra2-decomp's matched Yuri's Revenge text (0x565C10, dk8827's 655045e2, merged with 1ca278c7) ported whole into this tree's names
  (Houses loop dropped, Anims / xObject / BlubCell) is 1,722 B by position, as lane O118 measured: the whole difference is one link of
  the restore copy's bitfield chain (bit 16 of +0x140) in the long form (`mov eax, ecx; xor eax, edx` where the image has
  `xor edx, ecx` in place), which rotates eax/ecx through the rest of the chain. The twin's reversed `!Is_Overlay_Bridge()` arms take
  the Coord constructor out of line here (1,736 B): RA2 has the TibSun archive's test.
- Own counters on loops of the restore block move that link and nothing else; the loops at the top change the code. Over every set of
  one to four own names (seven restore-block loops, three cell walks: 385 sets) none of three or fewer is exact, two of four are (the
  tube, object, occupy and Mark-down loops; the object, anim, occupy and Mark-down loops), and the states are not additive (pairs of
  one tube-or-anim loop with one object loop give R23, the waypoint loop with two object loops R22, the bridge walk alone R24). The
  counters' names, and whether they are declared in the for statement or together at the top of the block, change nothing; one
  counter shared by the four loops is not four counters. Landed: the first exact set in file order, flagged [compiler-local].
- Named In_Radar tests (all four, rule (b)) are function-neutral and carry Zone_Reset 0x54EBD0's count. With them and the counters
  the unanchored file (lane F126's Bridge_Start_Cell anchor undone) is exact, so that anchor goes back; without them Zone_Reset is 4 B
  and no anchor set of one or two moves restores it (moves past the row only lower its count).
- ra2-decomp's whole tube.h form (Get_Exit, Get_Count and Shift declared in the class and defined inline after it) makes Zone_Reset
  exact with the counters alone, but turns queue Print_CRCs 0x62A360 and startup WinMain 0x68E280, and startup has no count-anchor
  candidate ahead of WinMain (no file-scope declaration whose first user follows it): that header form cannot land. The Shift member
  alone, as the twin writes it, turns only Print_CRCs, which the rule re-anchors from the unanchored file with one move
  (ReconnectResult; F126's prototype pair goes back). The in-class spelling of Shift and the unit-local helper measure the same for
  Set_Map_Dimensions and Zone_Reset.
- Run the whole matched twin through allrows before reading its header form as a count lever: the form can be right for the row and
  still cost a unit no anchor can repair. List each row's anchor candidates (`mv.py UNIT LINE --list`) before the search: an empty
  list ends that route at once.
- Calibration used: the four counters are a set chosen by a stated rule among measured sets (fewest, first in file order); no probe or
  filler kept.

## Draw_Tile: a loop's pointer steps follow its twin loop; x's read in the extra origin is what costs x the image's ebx; clip_top takes edx whenever its web is lighter than x's scratch piece; the clipped row-table store order follows the registers (found in the rebuild (lane O152, max))

Found in the rebuild (lane O152, Opus max standing in for the Fable lane): isotype IsometricTileTypeClass::Draw_Tile 0x52C230 (6,967 B) is
not exact; its parked draft moved from 2,245 to 2,234 bytes by position, 204 to 195 lines, 87 to 84 hunks and 39 to 37 lines with registers
and slots blind, at the image's size. About 1,400 compiles in the box (21:05 to 23:05Z); tools, variant sets and logs in `private/dossiers/fable/o152_tools` (O147's v.py/b.py/sv.py/reg.py/
rb.py/mk.py on this worktree, go.sh, gen1.py: a random toggle generator, mksrc.py: a whole-file transform for probe bases). Reference grep over
every tree: no matched text. RobinDigitalPro's 1.001 tree carries this tree's body as a near miss (NOT_BYTE_EQUAL 1,459 B, REMATCH 2026-11-29);
its C2 notes (GUIDE L78: scratch preference eax, ecx, edx with a rotating start; L116: scratch temporaries rotate mod 3; L119: a whole-block
ecx/edx swap can come from the colourer's rotating start) were read as hypotheses only.

- The landed change: in the Z blended-fog loop (the halfbright wrap loop) the pointers step `++SrcPixel; ++DestPtr; ++DepthPtr;`, the
  order of its non-Z twin and of the Z checker loop (the draft had DepthPtr ahead of DestPtr only there). The reload group after the
  `*DepthPtr = 0` store then follows the image (SrcPixel, DepthPtr, then the DepthBuffer load ahead of DestPtr) and image lines 400 to 1347
  are exact: 204 to 195 lines. RobinDigitalPro's 1.001 study labels the same order for this loop from its own image (REMATCH 2026-11-29,
  mst8). Compare every loop with its twin for step order before reading a reload group as registers (Robin's GUIDE L113 says the same).
- x's web, read off the image: x is in ebx from the head (0x52C2B4) to the left clip, split around the table builder (reloaded from its
  parameter slot at 0x52C464 on the builder path only; the tables-built path keeps it), and the extra origin reads x again from that slot
  (0x52D6A6). In the draft x never gets a callee-saved register (eax at the head, edx at the left clip). A probe that drops the extra read
  (`ex` without `+ work.X`, diagnosis only) gives x ebx at once, and with clip_bottom computed at the bottom clip (its evidenced place) the
  head, the record test, the extra pass's record, the BaseDepth multiply and the slot store are the image's: 218 lines, 40 with registers
  blind (clip_bottom at the bottom clip alone already gives the image's two clip slots, clip_bottom 0x34 and clip_right 0x54). So x's long web (head to the extra block) is what loses ebx here; the
  original keeps the read and still gives x ebx, so its competitors in the clip region are weaker: cliprect.Height through the early
  clip_bottom in the draft, the record at its fetch once clip_bottom is late (ebx and a zero register at the test). The extra origin's
  operand orders compile the same; the Point2D operator forms (`work + Point2D(...)`) give x ebx with clip_bottom late but lose the record
  test and the extra pass (340 lines and more); `volatile` on the record (diagnosis) gives x ebx and 549 lines.
- clip_top's register follows from which of x's scratch piece and clip_top is coloured first. Whenever clip_top's web is lighter (no longer
  joined with table_off: O133's diagnostic second ClipTop store, 130 lines on the landed text, or the offset written into the RowRunLength index) x's
  piece takes ecx and clip_top edx, the image's. Writing `clip_x + ISO_DRAW_WIDTH * clip_top` into the RowRunLength index (table_off kept for the other two
  addresses, or all three written out, in either order) gives 170 lines (161 on the landed text), 54 with registers blind and the extra-image region 70 to 3 lines,
  but VC6 then forward-substitutes the offset into that address and reassociates it ((clip_top + 29 * max) * 60 + clip_x, 6,976 B). Seven
  forms that keep table_off as one value for all three addresses (R3 as `&_iso_run_lengths[0][table_off] + 1740 * max`, through a row
  pointer local, as `_iso_run_lengths[max] + table_off`, R3 first, and the orders) keep clip_top in ecx.
- The two levers add, and a third is left (diagnosis only): with x's extra read removed, O133's second ClipTop store after table_off and
  clip_bottom at the bottom clip, the draft is 148 lines, 36 with registers blind, at 6,967 B (eight of nine markers; the slot marker only
  because x's dead slot then holds the record + 1 value). With right_clip at the right clip as well the head goes (315 lines): `this`
  takes ebx unsplit, x edi and the record ebx at its fetch, so in the original x and cliprect.Height are coloured ahead of `this` without
  the early right_clip; one or two more x or cliprect.Height references in the clip region (probes) do not do it (270 to 324), and 100
  random toggle combinations on that text stay at 310.
- The clipped row-table stores: with clip_top in ecx, the image's store order (RowStartCol, RowSrcOffset, RowRunLength) needs that source
  order (194 lines and 33 with registers blind on the landed text; 193 with loop_pos declared ahead of cell_offset); with clip_top in edx
  (the diagnostic store) the draft's field order is the one that gives the image's store order (130 lines against 135 swapped). The store order follows the registers,
  so the swap is compensation: held, not landed.
- The FillDepth choice and the FogColor store in the other order lose the regime (296 lines): the HalfbrightMask field read is a web of its
  own from the head's store.
- Ruled out on this text (flat or worse): TibSun's ClipTop field form (the field read back at the clamp) reloads ClipTop there (288; with
  signed fields, spanh early from the field, TibSun's left clip from the field and the evidenced places, 32 combinations: 281 to 299); the
  ClipLeft clamp on a signed field with no clip_x local (byte-identical); table_off unsigned or const, clip_top unsigned, clip_x declared then
  assigned; the extra clip reusing clip_top (byte-identical) or spanw (286); work constructed ahead of the variation code (x in ebx only by a
  reload, 207 lines, 6,523 by position) or at the function's top (253); a named tile count through tileptr (227); the six builder declaration
  orders and chained zero inits (203 to 206); the spans declared ahead of the record fetch (292 to 387); a mod-3 scratch-rotation gauge (one to
  three probe loads at five places, Robin's B4 method: no flip of clip_top, so it is not the scratch rotation); 186 random combinations of 15
  natural toggles on the draft (best: the store order alone) and 120 on the text with right_clip and clip_bottom at the image's places (308,
  flat); the unit's own Next_Tile_From_Set (exact at 0x529520, defined ahead of Draw_Tile) called through a cast of this: VC6 inlines it,
  but its named count takes a callee-saved register and the head moves (230 to 351); `max(0, right_clip)` or the ternary for the
  run-length row and clip_top initialised from the ClipTop field read back (byte-identical).
- The builder's registers (cell_offset in edx for the image's ecx at the loop head, span_count and startcol exchanged) are not the
  scratch rotation: a one- or two-probe gauge at four places in and ahead of the builder leaves them (51 to 61 lines there); with
  clip_bottom at the bottom clip, 110 random toggle combinations stay out of the regime (253 at best).
- Which web takes ebx from x once clip_bottom is late (diagnosis): the record. With the record re-fetched at the extra block (a probe that
  ends its first web after the main draw's set-up) x takes ebx and the record test loses its zero register (302 lines against 264 for
  the same text without it); the original keeps one record web (it reloads the record from its home in the extra block), so the record
  is the weaker web there for some other reason.
- A last random search over the union of 31 natural toggles on the landed text (300 combinations) finds 194 lines at 37 with registers
  blind at best (three statement orders together: not better on registers-blind lines, not landed).
- The extra block's statement orders (ex and ey, the span and clip field inits, extra_ok's place, the clip tests' operand orders, the
  ImageRowStep and SurfacePitch order; 120 combinations) are byte-identical or worse: the 70-line exchange there is clip_top's.
- Next: what makes x (and cliprect.Height) colour ahead of `this` and the record with the extra read kept and right_clip at the right clip;
  then a form of the three row-table addresses with table_off shared in which clip_top's web stays lighter than x's piece. Robin's
  web-priority and scratch traces (GUIDE L111, L116; not in the published tree) would read both directly.
- Calibration used: no (the landed step order is the twin loop's; the probes, the gauge and the removed extra read were diagnosis only).

## Draw_Tile: clip_bottom at its evidenced place, the image local after the FillDepth choice and TibSun's tileptr loop give x the image's ebx; ClipTop is TibSun's cached field, and it takes edx once one row-table index reads it past table_off (found in the rebuild (lane O156, max))

Found in the rebuild (lane O156, Opus max standing in for the Fable lane): isotype IsometricTileTypeClass::Draw_Tile 0x52C230 (6,967 B) is
not exact; its parked draft moved from 195 to 68 instruction lines, 84 to 37 hunks and 37 to 19 lines with registers and slots blind, at
the image's size (6,516 bytes by position for 2,234: ClipLeft's zero comes from a register where the image stores an immediate, so
everything after it is 4 bytes early). About 3,300 compiles in the box (22:59 to 01:40Z of a box to 02:59Z); tools, variant sets and logs in
`private/dossiers/fable/o156_tools` (O152's v.py/sv.py/reg.py/rb.py/mk.py/d.py on this worktree; bt.py: compiles every variant of a set as
its own unit in one Wine command and scores them like prep.py, about five times the single-compile rate under the shared compiler lock;
gen5.py to gen10.py: toggle libraries). Reference grep over every tree: no matched text. The Yuri's Revenge retail body 0x547CF0 (gamemd
1.001) is this function instruction for instruction with every register the same (only addresses and the class offsets +0x30 differ).

- The landed text, in the order it was found (each part measured alone and together; reversing any one is worse):
  1. `int clip_bottom = cliprect.Y + cliprect.Height;` at the bottom clip, where the image computes it (lines 283 to 288); lane O147's
     early declaration ([compiler-local]) is gone.
  2. The record + 1 local `image` defined after the FillDepth choice, RobinDigitalPro's place (labelled STEERING in his tree). The image
     stores the slot at the SrcPixel store (0x52C724), so this place is [compiler-local], found by search; at the SrcPixel store the regime
     is lost (258 lines), after FogColor it compiles the same. 1 and 2 alone already give x ebx with the extra read kept (196 lines).
  3. `next` started from and compared with `tileptr` (TibSun's text): the loop's mask is then in cx, the tile count is read through esi,
     and the scratch rotation after the loop is the image's (image lines 11 to 77 exact). With `next = this` 196; one of the two 188 or 210.
  4. `IsoDrawData.ImageBase = image;` (RobinDigitalPro's text): with 1 to 4, 177 lines.
  5. The row clip sets `lock_y = cliprect.Y;` first and takes the span and the clip amount from it, the operands the image subtracts
     (esi there is lock_y); RobinDigitalPro's text. 177 lines at 32 with registers blind (TibSun's order 34).
  6. ClipTop kept in the blit state with no clip_top local (TibSun's text: `IsoDrawData.ClipTop = 0;`, `= lock_y - y;`), the clamp
     written on the field (`if (IsoDrawData.ClipTop > ISO_DRAW_HEIGHT - 1) IsoDrawData.ClipTop = ISO_DRAW_HEIGHT - 1;`) and the field
     signed, the image's `jle` (unsigned, one more line; a cast at the clamp compiles as signed). VC6 then caches the field through the
     clip block, the cached-static-field pattern of lane O143's lab. With TibSun's `int clip_y = IsoDrawData.ClipTop;` at the clamp the
     field is reloaded there and the regime is lost (267). With table_off in all three addresses the cache takes ecx (180 lines).
  7. `IsoDrawData.RowSrcOffset = &_iso_row_offsets[clip_x + ISO_DRAW_WIDTH * IsoDrawData.ClipTop];` with table_off kept for the two byte
     tables (`int table_off = ...` after it; ahead of it the same): the field is read past table_off and the cache takes edx; the bottom
     clip and the extra-image clip become exact (68 lines, 19 with registers blind). [compiler-local], found by search: written out in the
     start-column index instead compiles the same; in two or three indexes table_off has one use left, VC6 substitutes it into the
     run-length address and reassociates it (299).
- clip_top's register, read across the lane: any use of clip_top (or the cached field) after table_off is formed gives it edx. On the
  local form O133's second ClipTop store gives 104 lines; a store of clip_top into another field 115; a dead local assignment nothing
  (removed before allocation); on the field form a read into another field 99. The landed item 7 is the one natural statement found that
  does it. A 31-step dead-local ruler on the 177-line text (ahead of the drawer test and ahead of the clip block) never gave edx.
- TibSun's field form also explains the image's zero pattern (ClipLeft an immediate and reloaded at its clamp, ClipTop stored from the
  register it is compared in), where the local form always pools ClipLeft's zero into a second register. On the landed text one zero
  is left, but ClipLeft's store still takes it from ClipTop's edx: the last clip-block difference, and the 4-byte position shift.
- Still needed: right_clip early ([compiler-local], F146): at the right clip the regime goes on the new texts too (272; 120 random
  combinations forced with it on the 177-line text: 243 at best). It keeps y out of edi in the row clip (y and cliprect.Y in ecx and ebx).
- The builder's registers (cell_offset in edx for the image's ecx at the loop head, span_count and startcol in esi for edx) did not move
  in any text: declaration orders (loop_pos first is one line better but against the image's store order lut, cell_offset, loop_pos),
  the back-edge statement orders, TibSun's scan and ternary, the column loop as while or for (184 to 187, a numbering flip), span_count
  initialised, cell_offset unsigned, a mask row pointer for the scans (208 to 213), chained or copied zero inits (two zeros in every
  form), five operand orders of the scan index (flattened). In the image the two zero initialisations share one `xor ebp, ebp`
  (loop_pos's) and cell_offset copies it into ecx; the span scan's pointer then reuses cell_offset's ecx (`lea ecx, [ecx + edi + ...]`),
  so cell_offset is reloaded at the top of the column loop and startcol takes edx; ours keeps cell_offset in edx past the scan into the
  column loop's first pass (the jump over the reload), which sends span_count and startcol to esi. Also flattened on the 68-line text:
  the outer loop as a for over the row with cell_offset, loop_pos and lut derived from it (VC6 strength-reduces it back: the same
  builder), the scans as for loops, the not-found assignments swapped or chained, span_count and first_col declared at the builder's
  top, a start-column row pointer. The builder alone in a lab unit (o156_tools mklab.py, mklab2.py, labcmp.py: the builder's text in its
  own function, with and without values live across it) compiles to our pattern too (58 lines against the image's builder), so the
  builder's registers come from its own text, not from the rest of Draw_Tile: the lab is the place to search it (each compile is
  small).
- The head follows from one register: the image's `mov cx, [mask]` at the loop head frees ecx, so the tile count is read through esi; in
  the old draft tileptr's web held ecx at the loop head and every cursor temporary after the loop was one place off. A cursor shift
  after a loop is read from the last temporary inside the loop before tuning the code after it. On the landed text the tile pointer's
  home is tileptr's, stored from ecx ahead of the copy and one slot higher than the image's: `next = this` with the compare through
  tileptr gives the image's slot order (6,516 to 841 by position) at 70 lines and 22 with registers blind (next is then loaded from
  this's home where the image copies esi); next and the compare both through this give the image's head store but the mask in dx
  again (87). TibSun's `drawtest` copy and `int num` compile identically to each other (73 lines: one more local's numbering).
- The constructed Point2D work is still a lever: with no use left 187 lines on the 177-line text and 78 (29 with registers blind) on
  the landed one, so O147's open ruling item stands. With both evidenced places together (right_clip at the right clip and the image
  local at the SrcPixel store) 149 random combinations of the landed-text toggles all lose the regime (246 at best). Declaration-count
  windows (1 to 63 struct declarations ahead of the blit state) are flat on the landed text.
- Probes that did not flip x or Height (diagnosis only): one or two extra uses of x or cliprect.Height stored into an unused field at the
  clip start, the head, the left clip, the right clip or the variation loop; the builder removed or called out of line (the whole
  allocation changes). Code-neutral block forms are flattened by the front end (`&&` chains against nested ifs, the FillDepth if/else
  against a ternary, the record through Tiles[] against Fetch_Record_Pointer: byte-identical).
- Next: the builder's cell_offset at the loop head (ecx, killed by the scan pointer: about 45 of the 68 lines); then right_clip at the
  right clip with the regime kept (frees edi for y in the row clip); then ClipLeft's immediate (the shift).
- Calibration used: yes (items 2 and 7, found by search and named in the guard); the probes and rulers were diagnosis only.

## Draw_Ellipse: VC6 keeps loop 2's `2 * pitch` in the loop only when the doubled value has two or three uses and pitch is live beside it; the top and bottom pixels through pt give the image's frame; TibSun's text with them and per-arm steep steps is the new draft (found in the rebuild (lane O158, max))

Found in the rebuild (lane O158, Opus max standing in for the Fable lane): xsurface XSurface::Draw_Ellipse 0x7746C0 (1,478 B) is not
exact; its guarded draft moved from 1,254 to 970 bytes by position and 396 to 171 instruction lines (70 to 63 hunks), at the image's
size and now its frame (0x38) and multiply count (8). About 2,100 compiles in the box (01:58 to 03:25Z); scripts in
`private/dossiers/fable/o158_tools` (bt.py: every
variant of a set compiled as its own unit in one Wine command and scored like prep.py, with the indicators frame, multiply count,
cliprect.X in ebp at the entry, `sar ebp, 2`, and H/N for a hoisted or in-loop `2 * pitch`; lab.py and lab units of loop 2 alone; dbl.py
the hoisted/in-loop reader for lab listings; pin.py the same for compiled bodies; ds.py the slot-blind diff; x0..x41 the variant sets;
b_st.body.cpp the join-form text below, h007.cpp the landed one).

- The hoist test (labs and in place, probes only). VC6 hoists `2 * pitch` out of loop 2 whenever pitch is not otherwise live in or after
  the loop, with any number of row steps. With pitch otherwise live it keeps the doubling in the loop only when the doubled value has at
  most two uses (pitch also read at the loop head, in the head and the arm, or after the loop) or three (pitch also read in the decision
  arm); four row steps are hoisted whatever else reads pitch (one to five other reads, in the head, the arm, the plots or after the
  loop). A hoisted value that
  loses its register is spilled to a frame slot and reloaded, never recomputed (lab `Lab_Lose`), and in this function it never loses
  (under heavy probes it took ebx from cliprect.X): so the image's in-loop `mov ecx, [pitch]; add ecx, ecx` is a value VC6 never hoisted.
  The same test keeps `2 * radx_squared` in loop 2 (radx_squared is read plainly at the head; without that read it is hoisted) and keeps
  every doubling of the squares in both loops. Removing the squares' recomputation before part 2 does not move it. (Read the indicator
  from the loop itself: a doubling counted from the last 40% of the listing, or from a register reused later, misreads; pin.py anchors
  loop 2 after the last Put_Pixel call and looks for pitch's slot loaded and doubled there.)
- Flat for the hoist: every spelling of the four steps (`a = a + pitch`, `&a[pitch]`, `+= -pitch`, a comma list, an `int const &` alias,
  `short(pitch)`, char pointers with `pitch * 2` or `pitch << 1`, the bottom pair first), the steps ahead of or between the yterm and pt.Y
  updates, inline step helpers by reference or by value (their parameter copies are propagated first), loop 2 left by its return or a
  goto, `short volatile *` pointers (same bytes), named clip bounds or per-test rows in loop 2, arm and join statement orders, 4 to 128
  dead initialised locals (dropped before the test), 8 to 96 dead call results or global stores ahead of pitch or of part 2.
- The frame. With the hoist suppressed by probe, the image's 0x38 comes back only with the top and bottom pixels written through pt
  (`pt.X = point.X; pt.Y = bottom; Put_Pixel(pt, color);`): the image's 0x38 slot holds those pixels and then y and the never-read x, one
  object. The side pixels are a different object (the image's 0x40 slot, which loop 1's first clip row shares): temporaries.
- The join-form text (natural, nothing probed; first landed by this lane, then replaced, kept as b_st.body.cpp): TibSun's renderer
  text read through those slots. Top and bottom pixels through pt, side pixels
  through temporaries, loop 1 counting x (TibSun's xleft and xright counters in loop 1 are worse: 1,456 B, frame 0x40), the steep arcs
  starting from the side pixels' xleft and xright (no second assignment), TibSun's left and centre offsets read through pt.X (with radx
  the same bytes, but pt.X = radx then does no work), every clip test written out (loop 1's must be; the rest are flat). It has the
  image's entry block (cliprect.X in ebp, top and bottom stored) and `sar ebp, 2` for decision, and its first 140 instructions are the
  image's with registers in view but for the operand order of two cliprect.Y + Height sums (symbol order). Still different: 7 multiplies
  where the image has 8 (TibSun's centre offset is CSE'd; the draft's two products restore 8 and give pitch ebp again while the hoist
  stands: 1,504 B), loop 2's hoist, loop 1's `xterm += 2 * rady_squared` (the image loads xterm first and folds the doubling into a
  `lea`; this text doubles first: operand order again), and the plots' register pair. With only loop 1's first clip test through
  Is_Point_Within (the image's stored first row) 291 lines; not kept (two spellings in one loop). 1,049 by position, 293 lines.
- The landed draft: O146's per-arm steep steps (diagonal in the decision arm, `+= pitch - 1` and `-= pitch + 1`, the four pointers
  ahead of the xright and xleft counters, straight in an else arm) on that text with the draft's two part-2 products (8 multiplies), the
  steep arcs starting from the side pixels' xleft and xright, all four extreme pixels through pt, the extreme-pixel tests written out and
  both loops' tests through Is_Point_Within: 1,014 by position, 235 lines at 1,478 B, frame 0x38, the image's entry block and decision
  register, and pitch read in the steep loop (VC6 does not hoist a step that sits in both arms). With TibSun's repeated xleft and xright
  and the counters interleaved in the arm it was 278 lines (landed first, then replaced). Then, from random draws over statement orders
  (search, not evidence, named in the guard): every clip test through Is_Point_Within, the decision arm as bottom-right, top-left, the
  two counters, bottom-left, top-right and the decision updates last, and top-right set ahead of top-left in part 2: 970 by position,
  171 lines, 63 hunks, 93 to 96 with registers blind; landed (a last round of 200 draws reached 169, not landed). Its steep loop is not
  the image's shape (VC6 folds each arm's two steps into one). Beside the 278-line text these axes were flat (one
  decision variable, the squares' order, the part-2 statement order, which tests use the helper as long as the two loops and the extreme
  pixels differ: all through the helper is 1,488 B; 400 random joint draws of these axes, the arm orders and the counters' place).
  With the counters interleaved in the arm and no repeated xleft and xright it is 1,472 B (177 to 251 lines), with loop 1's tests
  written out 1,488 B (223 lines), with the side pixels through temporaries 280 lines and frame 0x3C. With the hoist suppressed by probe
  the join form with 8 multiplies is at 63 register-blind lines and 1,472 B.
- Next: the text whose loop-2 row step reaches VC6's test as a value with at most two or three uses beside a live pitch, or whatever
  else makes the test refuse four uses (no web count, symbol count or other read found here does); the per-arm form's 6-byte gap to
  the image's join form is the size of the difference.
- Calibration used: yes for the landed draft's statement orders (random draws over the decision arm, the part-2 pointer order and the
  test spelling, named in the guard); the mechanism readings are probes and labs only.

## Draw_Tile: an inline template's parameter copies decide the span-table builder's registers; MAX, the macro beside the max template, at the row-offset clamp gives the image's builder, and the extra-image entry's reload order follows that clamp's form (found in the rebuild (lane O157, max))

Found in the rebuild (lane O157, Opus max standing in for the Fable lane): isotype IsometricTileTypeClass::Draw_Tile 0x52C230 (6,967 B) is
not exact; its parked draft moved from 68 to 27 instruction lines, 37 to 18 hunks and 19 to 17 lines with registers and slots blind, at
the image's size (3,906 bytes by position for 6,516). About 2,800 function compiles and 250 lab compiles in the box (01:48 to 04:18Z);
tools, variant sets and logs in `private/dossiers/fable/o157_tools` (O156's bt.py, where a variant may now carry its own base text; lb.py
and ld.py, a lab batch for the builder alone at about 0.5 s a compile, with markers for the scan pointer's register, span_count's register
and the column loop's entry jump; ties.py, the per-region status of the head, builder, clip block, slot store and three far ties;
toggle libraries tog.py to tog3.py with gen.py and gen2.py). Reference grep over every tree: no matched text.

- The builder in the lab first (the brief's item 1). With the column loop's `_iso_start_cols[cell_offset + col]` replaced (probe only)
  the scans are the image's at once (cell_offset in ecx, the scan pointer built in it, span_count in edx), so the column loop is what holds
  cell_offset's register through the second scan; removing the run's or the scans' references does not. Then the five clamps: with
  `MAX(0, col - first_col)` at the row offset (always.h's macro; `t < 0 ? 0 : t` and `t >= 0 ? t : 0` compile the same) the lab's column
  loop is the image's; with the max template there it is ours. A template written with one return statement behaves as always.h's: the
  inline parameter copies are the lever, not the template's if/else. Without that clamp no form moved the lab's registers (the scans as
  TibSun's mask/scan do-while, for or && loops, the outer loop as while or for, declaration orders, the column loop as for or while, 24
  column declaration orders, the index operand orders).
- In the function the same clamp makes the whole builder the image's (cell_offset in ecx at the loop head and killed by the scan pointer,
  span_count and startcol in edx, cell_offset reloaded at the column loop's top) but for two operand orders (the scan pointer's lea and the
  run-length store address) and the slots that follow tileptr's home. `MAX(0, i - first_col)` in the run (`span_count - MAX(0, i -
  first_col) - max(0, left_clip)`) gives the run loop's schedule (VC6's two subtractions ahead of the `mov eax, 0`); on the template text it
  is byte-identical. MAX at the start column, at left_clip or at `max(0, run)` changes those sites' code away from the image's (59, 397, 77
  lines), so those three are the template: the image's text mixes the two spellings, each site readable from its code.
- Landed with it: the row clip in TibSun's order (spanh and the clip amount from cliprect.Y, the stores, lock_y last; TibSun's verbatim
  clip block with spanh declared beside spanw and the span read back from the field compiles byte-identically), and skip_extra declared
  with clipped_out at the top ([compiler-local], found by search; anywhere ahead of the span-table builder compiles the same, and from
  the builder on, every reference's place at the clip test among them, the RowAlpha row step's two loads swap: a first-use effect). Steps: MAX at the row offset 36 lines (28 with registers blind) at 6,976 B; with the run's MAX 34/26; TibSun's
  row clip 30/21 at 6,967 B; skip_extra 27/17. Each reversed on the landed text: 75, 29, 34, 30.
- The cost of the image's builder is two far ties: the RowAlpha row step's load order and the extra-image entry, where the record is
  reloaded after Unlock ahead of cliprect.X and cliprect.Y, so its load cannot be shared with the clipped path (a jmp and a second load,
  6 bytes). Neither is a numbering shift: dead-local rulers at the top, after the builder and ahead of skip_extra (31 states each) and
  dead template probes never restore them. The RowAlpha order comes back with skip_extra early (landed) and in probes with ImageBase
  from record + 1, clipped_out declared late or one more read of cliprect.Y. The extra entry is right only while the row-offset clamp is
  the template or compares col with first_col (`col < first_col ? 0 : col - first_col` and two more spellings: entry right, but then the
  builder's code differs, 80 lines); every form that clamps the difference itself (MAX, both ternaries, a named offset with MAX, with an
  if or with the template) keeps it wrong; across the lane's 2,486 compiled variants none has both the image's builder and the
  extra entry (1,607 the builder only, 47 the entry only). With the start column as TibSun's ternary the entry is right as well, but
  that site's code is then narrowed to a byte (no zeroing xor: the image's is the template's int); on the held ClipLeft text below the
  template at the row offset no longer brings the entry back, the col-against-first_col forms and the ternary start column do.
- ClipLeft's immediate (item 2), read late in the box: VC6 stores ClipLeft's zero from ClipTop's edx only while right_clip's constant
  is defined ahead of the init stores. Declared after them (still ahead of the left clip) the store is the image's immediate with the
  regime kept, and with next started from this as well the whole frame is the image's (slots in view equal slots blind) at 2,433 B by
  position, 30 lines, 20 with registers blind; the image defines right_clip at the right clip, after the stores too. Both held, not
  landed: the body is then 6,971 or 6,973 B, since the extra entry's 6 bytes are no longer offset by the 4-byte register store and
  next = this loads from this's home (o157_tools/isotype_held_clipleft_imm_31.cpp and isotype_held_clipleft_imm_nextthis_30.cpp).
  Eight orders of the init stores themselves keep the zero in edx.
- right_clip at its evidenced place (item 3): 127 to 255 lines on the MAX texts. The image local at the SrcPixel store keeps the regime
  only with clipped_out declared late (19 with registers blind), which the image contradicts (it stores clipped_out at the head and its
  frame is 4 bytes larger).
- Also flat or worse on the MAX texts: next = this (the head's store becomes the image's but the tile count is read through ecx and the
  mask takes dx: 20/43); Get_Image_Data through tileptr; the buffer-width accessors spelled as fields or calls at eight sites
  (byte-identical); per-loop `for (int row ...)` counters (the Z block's split flips the alpha-only end check's multiply, the same step as
  the column loop as RobinDigitalPro's for or the work point direct-initialized); the Lock-failure branch written as `DestPtr != NULL`
  with an else; the extra condition's operand order; the two-int frame; builder statement, declaration and loop forms.
- Reading for the next attempt: with the builder now the image's instruction for instruction, the extra entry's order can differ from the
  image only through what is still ours elsewhere (the head's this/tileptr webs, right_clip early, the image local's place), so it is
  most likely downstream of those three rather than a separate tie; probe stores of record or cliprect fields at the extra block's top
  (diagnosis) move the regime but never that order, and right_clip has to be defined after the init stores (ClipLeft) and ahead of the
  left clip (the regime: ahead of the row clip 113 lines, at the right clip 127).
- Next: start from the held ClipLeft text (right_clip after the init stores, next = this: frame, builder and ClipLeft the image's); the
  extra entry with the image's builder (a row-offset text whose code is the difference clamped by its sign while the entry stays right);
  then the head's home store from esi and next copied from esi with the image's slot order.
- Calibration used: yes (skip_extra's place, found by search, named in the guard); the MAX forms are readings of the builder's code and
  TibSun's row clip is reference text; probes, rulers and the lab were diagnosis only. The owner's ruling of 2026-11-30 stands: the
  constructed Point2D work kept alive by one use is acceptable, flagged [compiler-local].

## Draw_Ellipse: VC6 makes a join block's invariants loop candidates only when the join dominates every exit of its loop; one exit ahead of either join gives that loop's image join block (found in the rebuild (lane O163, max))

Found in the rebuild (lane O163, Opus max standing in for the Fable lane): xsurface XSurface::Draw_Ellipse 0x7746C0 (1,478 B) is not
exact; its guarded draft moved from 171 to 158 instruction lines (63 to 62 hunks, 96 to 88 with registers blind; 970 to 978
bytes by position), at the image's size, frame (0x38) and multiply count. About 3,100 function compiles and 50 lab compiles in the box
(05:43 to 07:05Z); scripts in `private/dossiers/fable/o163_tools` (O158's bt.py, lab.py, dbl.py, pin.py and ds.py on this worktree; lb.py
a lab batch driver; genlab*.py the loop-2 lab units; slots.py the image-to-ours frame-slot map; y0..y18 the variant sets with gen13, gen14, gen16 and gen17 their generators; j0.body.cpp
the draft with the image's join-form steep loop).

- The rule (labs `lab1/e*.cpp`, then in place; probes only). The use counts O158 read are a symptom: VC6 makes an invariant
  doubling in a loop block a candidate (hoisted, or materialised as its own value) only when that block dominates every exit of
  the loop. One extra exit ahead of the join (`if (color == 7) break;` at the loop head or inside the decision arm, or a return in
  the arm) keeps loop 2's four row steps on `mov r, [pitch]; add r, r` in the loop, as the image, and folds `yterm += 2 *
  radx_squared` into `lea r, [r + s*2]`, as the image; an extra exit after the join (ahead of the main test or after the plots) or
  a conditional block at the head changes nothing. In the function the same probe at loop 1's head gives loop 1's join block
  instruction for instruction (`mov eax, [xterm]; mov edx, [rady_squared]; lea eax, [eax + edx*2]; mov edx, [xright]; inc edx;
  ...`, image lines 141 to 150), which no spelling of `xterm += 2 * rady_squared` reaches (six spellings, flat). So both of the
  image's loops were optimised as if their joins did not dominate an exit, yet neither has a second exit in the code.
- What does not supply such an exit: loops on a flag (`bool more = true; while (more)` with `more = false` in place of the break
  and the plots in the else arm, `int done` with `while (!done)`, a flag recomputed each pass, `do .. while (more)`), `while
  (yterm <= xterm)` with the inner break (a guard ahead of the loop, the back edges threaded past the test), `if (0) break;`, a
  test the decision arm's own condition already decides (`if (steep_decision < 0) break;` inside the arm, either operand order): VC6
  threads or folds all of them before the loop optimizer and hoists. 16 to 200 live distinct expressions ahead of part 2 (stored
  to a global array) never stop the hoist (from 128 on VC6 also hoists `2 * radx_squared`); eight plots instead of four and a call
  in the loop do not either.
- Aliasing probes read the same way region by region but are not the mechanism: the address of pitch stored to a global keeps
  the row step in loop 2, of rady_squared gives loop 1's join block and part 2's two reads of rady_squared, but each moves the
  entry block (cliprect.X out of ebp) and part 1's pitch multiplies (memory operands where the image loads pitch once into edx).
- Flat in the join form (all hoisted, the same bytes or slots only): the top steps as `+= -pitch` or `-= (unsigned)pitch`, two
  steps through char pointers with `pitch << 1`, `pitch * 2` or `pitch + pitch`, `&p[pitch]`, the steps in pairs, `int step =
  pitch` at function scope or in the loop, `&buffer[pitch] - buffer`, a row pointer `buffer + pitch`, `top_right` and
  `bottom_left` derived from their partners (1,440 B). Flat on the draft: the plots as `(short)color` or `p[0]`, `unsigned short`
  pointers, five spellings of loop 1's `xterm += 2 * rady_squared`, the part-2 statement order (140 orders at the image's size, none
  below 171). Worse: TibSun's explicit xleft and xright counters in loop 1 with the pointers set from them (505 lines, 1,456 B,
  frame 0x3C); part 2 without `rady_squared = rady * rady` (205 lines: that line splits the web), while the draft's `radx_squared
  = radx * radx` compiles to nothing (the same bytes without it; dropped).
- The new draft (search, not evidence, named in the guard): from O158's, loop 1's one-pixel steps as bottom-right, bottom-left,
  top-right, top-left (720 join orders: 169), part 2's offsets each set just ahead of its first pointer (bottom offset, bottom-right,
  top offset, top-right, top-left, bottom-left; 80 orders: 163), and the steep decision arm as xterm, top-right, xright,
  bottom-left, xleft, bottom-right, the decision update, top-left (456 random arm orders and the 24 else orders: 158; 560 further joint draws over the five order axes: none below 158). The
  steep loop is still O146's per-arm form, not the image's join shape.
- Next: the loop shape whose join does not dominate an exit when VC6's loop optimizer runs but whose code keeps one exit per loop
  (an exit the code generator merges into the main one, an entry the optimizer reads as a second loop entry, a test it drops only
  after the loop pass), or another reason VC6 skips the join's invariants; with it, the image's join-form steep loop (b_st.body.cpp,
  j0.body.cpp) is the text to measure. A cheap stand-in for that exit on j0 (`if (xterm < 0) break;` after the steep arm's
  decision update) keeps the row step in the loop with the image's entry block and decision register: 291 lines, 39 hunks at
  1,488 B; there pitch takes a register for part 2's two products where the image multiplies from memory, the next gap.
- Calibration used: yes for the landed draft's statement orders (permutation and random searches, named in the guard); the
  mechanism readings are labs and probes only.

## Draw_Ellipse: loops entered in the middle keep the joins' invariants in the loop; the plot point through a Point2D pixel gives the image's frame; one canonical operand order is all that separates the closest text from the image (found in the rebuild (lane O166, max))

Found in the rebuild (lane O166, Opus max): xsurface XSurface::Draw_Ellipse 0x7746C0 (1,478 B) is not exact; its guarded draft
moved from 158 to 90 instruction lines (62 to 27 hunks, 88 to 17 with registers blind; 978 to 310 bytes by position), at the
image's size (1,478 B of code, no padding inside the compared range), frame (0x38) and multiply count. About 1,100 function
compiles and 16 lab compiles in the box (07:18 to 08:35Z); scripts and bodies in `private/dossiers/o166/tools` (O163's bt.py,
lab.py, lb.py, dbl.py on this worktree; tg.py the body generator with one option per axis; run.py its batch driver; s1..s35 the
variant sets; tsz.py the true code size, since bt.py's size counts the object's trailing nop padding up to the image's body;
final.body.cpp the landed text, d020.body.cpp and g_iiii.body.cpp the two closest texts below).

- The loop shape (labs `lab/m1..m3.cpp`, then in place): a loop entered in the middle, `goto step; do { plots; step: update }
  while (test);` (or the same as `while (test)` or `for (;;)` with the break), keeps every join block's invariants in the loop
  exactly as O163's probe exit ahead of the join does: loop 2's row step reads pitch in the join (`mov r, [pitch]; add r, r`)
  and the square updates fold into `lea`, with no extra exit or test in the code, and VC6 lays the block out update first,
  test, plots, back edge, as the image (no jump at the entry). A goto loop formed by a backward goto to the top (`loop: update;
  if (test) { plots; goto loop; }`) hoists like `while (true)`; a goto to the loop's first statement folds away. The natural
  reading: the extreme points are drawn first, so each arc steps before it plots. Lexical blocks around the plots, else arms
  and optimize pragmas (s, t, w, a, y) change nothing; `#pragma optimize("g", off)` is a different function.
- The plots: with the clip tests written out on a Point2D pixel (`pixel.X = point.X + x; pixel.Y = pt.Y + point.Y; if (pixel.X
  >= cliprect.X && ...)`), loop 1's plots take the image's registers (cliprect.X held in edx from plot 1 into plot 2, plot 1's y
  spilled to the pixel's Y slot [0x44], shared with the right and left points' Point2D) and the frame is 0x38; an `int ypos`
  spills to a slot of its own (0x3C), and every clip test through Is_Point_Within leaves cliprect.X in memory in loop 1's plots
  (1,470 B). Loop 2 counting x down from radx (`x = radx;`, `x--` in the decision arm, the plots on point.X +/- x) in TibSun's
  join form gives loop 2 the image's registers (steep_decision eax, the two columns edx and esi, cliprect.X ebx); loop 2 with
  explicit xright and xleft counters gives a pointer and pt.Y registers (1,504 B). part 2's `rady_squared = rady * rady;`
  compiles to nothing in this text (dropped).
- The landed draft (search, not evidence, named in the guard): part 2's statements as product, yterm, steep_decision, xterm,
  pt.X, pt.Y (91 permutations x two places for `x = radx`; the only order family at 1,478 B of code, all at 90 lines).
- The closest texts (not landed: not at the image's size). d020 (part 2 as product, pt.Y, xterm, pt.X, yterm, steep_decision;
  the pointers as bottom offset, bottom-right, top offset, top-left, top-right, bottom-left) is 24 lines in 12 hunks, 5 with
  registers blind, at 1,476 B: every remaining difference is the operand order of the commutative adds `cliprect.Y +
  cliprect.Height` (both extreme tests, loop 1's plots, the right and left tests, loop 2's last plot) and loop 1's first `pt.Y
  + point.Y`, the image adding into Y's register (and in loop 1's last plot copying Y, `mov edx, ecx`, the two missing bytes).
  g_iiii (the same text with every clip test through `cliprect.Is_Point_Within(pixel)`) has the image's operand order
  everywhere and differs only in loop 1's plots (cliprect.X not held, 7 hunks, 97 lines, 1,470 B). The order is global: any
  clip test written out in loop 1 flips it in every region (the extreme tests included); writing the sums either way round,
  or the other regions through Is_Point_Within, changes nothing.
- What the two halves need (probes on g_iiii, `probe_pr_A.body.cpp` and s36..s40 in the tools; probes only, not a text):
  the order flips on a direct reference to cliprect.Y in the source (`pixel.Y >= cliprect.Y` ahead of Is_Point_Within flips
  it, `pixel.X >= cliprect.X` or `cliprect.Height > 0` does not, and `cliprect.Height > 0 && pixel.Y >= cliprect.Y` restores
  it: the field referenced first directly decides the commutative order of their sum), and loop 1's plots hold cliprect.X when
  plot 2 or plot 3 names cliprect.X directly (plot 1, plot 4, part 0, the right and left tests or loop 2 do not). The redundant
  probe `pixel.X >= cliprect.X && cliprect.Is_Point_Within(pixel)` in plot 2 (or 3) of g_iiii is 3 lines in 2 hunks, 8 bytes
  by position, at 1,478 B and frame 0x38: the one remaining difference is loop 1's first `pt.Y + point.Y` (the image adds into
  point.Y's register in plot 1 and into pt.Y's in plot 4; ours into pt.Y's in both, whichever way the source writes it).
- Next: a natural loop-1 clip text that names cliprect.X directly in the middle plots and either never names cliprect.Y or
  names cliprect.Height first (the redundant probe test is dead code, not a text); then plot 1's operand order, which neither
  source order nor the statement order of pixel.X and pixel.Y moves.
- Calibration used: yes for the landed part-2 order (permutation search, named in the guard); the loop shape, the pixel, the
  x count and the operand-order reading are labs and controlled variants.

## Init_Control_Animation: an inlined helper's spelling is part of the caller's code even where the helper's own row cannot tell; one read of the window or the parent on the Mode3-to-Loops stretch decides the exchange (found in the rebuild (lane O167, max))

Found in the rebuild (lane O167, Opus max standing in for the Fable lane): ownrdraw OwnerDraw::Init_Control_Animation 0x5E8130
(1,110 B) is not exact; its guarded draft moved from 223 to 215 instruction lines (49 hunks; 778 to 779 bytes by position) with no
change to the draft's own text: Is_Animated_Control's 0x103 test is now one condition, and every ownrdraw row stays exact (250/255,
the five held rows as before; whole-file build exact). About 310 function compiles in the box (08:38 to 10:00Z); scripts in `private/dossiers/fable/o167_tools`
(v.py and dd.py as O145's on this worktree, ind.py the register indicators, allrows.py every row of the unit from one source,
hv*.py the helper-text variants with their own rows checked, g*.py the draft-text variant sets).

- A helper's spelling that compiles the same out of line can still change the expansion. `else if (kind == 0x103) { if (id ==
  0x72b) return true; }` and `else if ((kind == 0x103) && (id == 0x72b)) return true;` give Is_Animated_Control 0x5E1050 the same
  bytes, but expanded in Init_Control_Animation the first tests the id with `je` to the mode-4 block and `jmp` to the timer test,
  the second with the image's `jne` to the timer test (the block VC6 then copies there). The one-condition form is the one the helper
  already uses for 0xbc7 and Control_Animation_Art uses for 0x103 (lane F94), and RobinDigitalPro's 1.001 text reached it for its own
  image's expansion; it is in the tree now. Read every helper an expansion shows against the image before tuning the caller.
- Spellings that do not move the expansion (flattened before it is read): the kind as an inverted ternary or as if/else, the list
  test nested, getPointer for Get_Record, the dead kind or id removed from Is_Image_Mode3_Control and Control_Image, the 0x94 ids
  joined to their kind test, Control_Animation_Loops' result as a conditional or a bool, Control_Typing_Sound's test nested or with
  an else, every helper taking the dialog as an HWND (ra2-decomp's YR signatures). Spellings that do move it all turn the helper's own row: the kind assigned 0 before the record test (the
  image's entry registers, parent edi and zero ebp, 149 lines; Is_Animated_Control 461 B off), 0x103 and 0xbc7 in one test (143
  lines; 42 B off), tests added to the constant helpers (118 B off), Control_Animation_Art with one return (Art no longer expanded),
  Art's two chat tests joined (40 B off; 134 lines at 1,072 B, the parent still in ebp), Loops' result through a named local (314 B
  off). The tested arm's three stores in the other five orders are flat or worse (216 to 219 lines).
- The read map again, with a global load (`Dropdown_Window`) in place of one window or parent read: O145's constant 0 adds zero-
  register references (`push edi`, `mov edx, edi`), the global does not. Is_Image_Mode3_Control's or Is_Animated_Control's window
  read so replaced makes the window the loser (window evicted after its first piece, `animated` at the image's local 0x12, frame
  0x10); Control_Animation_Loops' window read or Is_Animated_Control's parent read gives the image's entry registers (parent edi,
  zero ebp, the parent's home kept); every other read (the tested arm's, Get_Record's, Is_Image_Control's, Control_Image's, Art's,
  Shape's, SetTimer's) changes nothing. Both of Is_Animated_Control's reads replaced give the image's entry registers and its slot for
  `animated` (the parent's home kept) but move the inline state. So the window/parent choice is made on the Mode3-to-Loops stretch, by about one conditional
  reference, and the original's own text cannot carry another read there (every read is in the image).
- The mode-4 copies, the mechanism confirmed: a probe second predecessor of the shape test (a never-true test in Is_Animated_Control's
  false path jumping to a label before it) gives all three copies of the two-store block, byte store first and each ending in a jump
  to the shape test, as the image has them. VC6 otherwise merges the block into the shape test, its only predecessor, before layout
  (mode 3 sharing the shape load compiles to the merged block). The image's last copy falls into the shape test, so whatever kept the
  shape test a join was gone before the final layout; a jump-only `goto done` block between the two would be (threaded away after the
  copy), but no natural text keeps the join until then. Is_Animated_Control's tests written out in the function with the two stores
  in each true arm do not give the copies either: VC6 merges the identical arms into one store pair, and the written-out text raises
  the function's own size enough to expand most lookups (1,456 B).
- Parameter-slot packing is downstream here: `animated` takes the window's slot whenever the window is never reloaded, even declared
  volatile, and every probe that makes the window the loser puts `animated` at the image's local 0x12. Struct and function
  declaration rulers (1 to 34 ahead of the draft) change nothing.
- Flat or worse: the reset statements written in each mode arm (VC6 does not merge the copies: 1,152 to 1,184 B), the mode tests
  inverted or reordered (normalized to the draft's code), the tail with an explicit return, a named delay or a nested frame-count
  arm (the nested arm falls to the 1,028 attractor), the parent declared unsigned, the flag assigned from Is_Animated_Control,
  dead initialisations of record, parent, art or the view pointer (each moves the inline state: Typing_Sound's lookup expanded and
  Control_Image's called, the 1,028 attractor; one dead `int` local anywhere does it), so the draft's own IL size is at the top of
  the window that gives the image's call list.
- The attractor is the budget, not the allocation. With the animation fields as WinData members (a header probe, not kept: F95's
  header cost stands) the draft is 780 by position and 214 lines at the image's call list and has room for about three more dead
  locals before the inline state moves; inside that room the nested frame-count arm, RobinDigitalPro's three temporaries, HWND
  copies of the window or the parent and one to three dead initialisations all compile to the same registers (parent ebp with its
  home, zero edi). So no statement of the function's own text tried moves the exchange once the inline state is held, and dead
  stores (Scout980 T2) do not move it here.
- The two questions are independent, measured with the inline state held: on the members probe a two-instruction second
  predecessor of the shape test (`if (!window) goto shape;` in Is_Animated_Control's false path, the label just ahead of the
  shape test) gives all three copies of the two-store block at the image's call list (1,104 B), and the registers stay exactly
  the draft's (parent ebp with its home, zero edi). The inverse read map on the same probe is one-sided: one extra read of the
  parent (a global store `Dropdown_Owner = parent;`) at any of eight places, the animated region included, never makes the parent
  win, and one extra window read in the tested arm, at the else arm's start, after the mode-4 stores or at the reset makes the
  window stronger still (edi, whole; the parent keeps its home). Two extra parent reads do move it, by place: at the else arm's
  start and the reset, after the mode-4 stores and the reset, after the mode-4 stores and ahead of Shape, or at Typing_Sound and
  the else arm's start, the parent is whole with no home (frame 0x10), zero takes the image's ebp, `animated` the image's 0x12 and
  the window is evicted, at the image's call list (137 to 138 lines; 552 B by position for the pair around Shape), but the parent
  takes ebx and the window edi, the image's pair exchanged; two reads at the top and the tested arm, ahead of Shape and the reset,
  after the stores and at the timer test, or at the top and after the stores change nothing. So the image's parent outranks the
  temporaries of the animated region (and the window) by about two references more than the draft's, and no statement the image
  shows carries them: unused copies of the parent (dead, removed) and the skip written as a break out of `do { } while (0)` or
  `for (;;)` in place of `goto done` (no loop weight survives) compile to the draft's registers on the same probe.
- Next: the source of the window/parent margin on the Mode3-to-Loops stretch (a candidate or a reference the original has there
  that the draft lacks, with every read and the IL size fixed by the image), and the construct that keeps the shape test a join until
  after the copy; then the image's 1,110 B follows.
- Calibration used: no.
