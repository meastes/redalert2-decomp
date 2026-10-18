# Boot Camp first-objective production mission owners

`BootCampMissionWorld` now gives the application stable owners for the first
Day1 discovery objective. It binds supplied mission Tag `043BD15C`, Trigger
`043B011C`, its one discovery event and ten action records, and structures
`1019675`/`1019676` from the same `MissionDefinition` already used by
`BootCampWalkWorld`. The owner reuses recovered Unit discovery, Trigger, Tag,
expiration, deferred cleanup and destruction kernels. It is not a second
simulation or a replacement mission engine.

**The action effects are not recovered. The application does not invoke structure
discovery and the owner refuses before mutation unless an explicit action-effects
service is present. Walking and objective status are unchanged.** The native
integration check supplies a diagnostic no-effect action callback only to exercise
the completed owner/lifetime composition; it does not establish those actions'
behavior or a playable objective.

## Scope and ownership

The exact supplied base remains 4,485,392 bytes, SHA256
`e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`.
Embedded1.08, supplied1.006 lineage, reported no-CD provenance and unverified
pristine authenticity remain distinct. Only Apple Silicon macOS is tested. This
milestone performs no original execution, executable read, Windows action,
download or dependency change.

Construction validates the actual supplied Day1 relationships:

- Tag `043BD15C` has persistence0 and points to Trigger `043B011C`.
- The Trigger belongs to Other2, has exactly event4/value0 and the ten supplied
  action definitions with kinds `11,4,17,19,37,54,53,21,54,53`.
- Structures `1019675` (CAARMY04 at71,92) and `1019676` (CAARMY01 at69,96)
  both own the Tag. Recovered Object Tag assignment produces instance count2.
- House identities come from the mission's actual House table. The bounded
  `Other2`/`Other2 House` spelling association is explicit supplied startup policy.
- Trigger uses destruction registries A40AA0/AC0CB0/AC0D48 and Tag uses
  AC0CB0/AC0D48/ABFE48. The native owner retains four physical vectors with the
  middle two shared. The Tag expiration map/logic views also borrow those shared
  vectors instead of copying their values.

The application constructs this owner inside `BootCampWalkWorld`, alongside the
existing GI and mutable map owners. It does not schedule or synthesize discovery.
The real structure records are not yet rendered or inserted into recovered Techno
membership; their mission identity, Tag reference and discovery fields are stable
owned records at this bounded join.

## Native composition check

`boot-camp-walk-check` first verifies the production owner is cold: two tagged
structures, Tag instance count2, empty deferred queue and registry counts1/2/2/1.
Calling discovery without action effects refuses before any mission mutation.

With the named diagnostic action callback installed, actual `discoverUnit` invokes
the recovered Tag event on structure1019675. The recovered Trigger traverses all
ten actual action records, destroys and queues itself, clears both Object Tag
references through recovered Tag44 expiration, and queues the Tag. Before cleanup,
the queue order is Trigger then Tag, instance count is0 and the four registries are
1/1/1/1. Recovered deferred cleanup then destroys Trigger first, detaches the Tag's
FirstTrigger link, destroys the Tag without requeueing the freed Trigger, and drains
all four registries. Stable storage records base/free effects; it does not emulate
heap deallocation.

Generic kind-38 expiration beyond the recovered Tag recipient remains supplied.
Initial construction/vtable/heap associations, original scheduler/pulse production,
House startup, structure membership/rendering, all ten action effects and objective
UI/state remain supplied or unrecovered. The test callback's false results and
absence of effects are diagnostic inputs, not original observations.

The exact behavior of every reused kernel remains covered by its existing fresh
original and normal/sanitizer/uncached replay receipts. This new composition is a
current-native shared-owner check against actual mission data. It adds no new
original evidence and is not independent acceptance.

## Checks and commands

Normal and sanitizer `boot-camp-walk-check` pass on the supplied Day1 assets,
including the prior eight-direction movement, Stop/repeated orders and refusal
isolation. Their final concurrent command bodies took2.15s/1.53s. Ten mission
CTests pass in each build and21 related Python guards pass. The normal SDL
application build passes with the existing harmless duplicate-library warning.
No SDL smoke was rerun because this internal owner is not called by the current
player flow.

```sh
./build.command
./test.command
./run.command --boot-camp-walk
# Player-visible capability remains selection/walking/Stop/pause.
build/native/boot-camp-walk-check private/official-1006-probe
build/sanitize/boot-camp-walk-check private/official-1006-probe
```

Next recover the encountered action effects needed by Trigger043B011C and the
actual discovery producer/schedule that calls these production records. Bind them
one by one with explicit unsupported-action refusal; only then may ordinary SDL
movement into discovery range advance Objective1. Do not substitute destination
arrival or diagnostic callbacks for original discovery/action behavior. Full base
RA2/YR remains incomplete.
