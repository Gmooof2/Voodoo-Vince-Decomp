# Reading the source: a guide for modders

This source is written to compile back to the retail game's exact bytes, not to be the cleanest C++. A few markers
show where the two goals pull apart. This page explains them in plain terms, so you can tell the original game's
logic from what is there only to make the bytes match. The full rules are in
[`docs/matching/CONVENTIONS.md`](../docs/matching/CONVENTIONS.md); the section numbers below point into it.
Every example comes from one file, `src/Apps/Vince/scripts/french_quarter/Blender.cpp` (the Blender level
scripts), unless it names another.

## The three lines above a function (§1)

```
// FUNCTION: USA 0x0007783E
// PROTOTYPE: PREVIEW 0x00463882 identical
// NAME: proto-pdb:default.pdb
void VinceGiblets::Giblet::Update()
```

- `FUNCTION: USA 0x...` is where the function sits in the retail USA executable. Search for it to find a function
  by address.
- `PROTOTYPE: PREVIEW 0x... identical` is where the same function sits in the July 2003 preview build, and how sure
  that pairing is: `identical` (its bytes are the same once addresses are masked out), `near-identical` or
  `ambiguous` (several candidates fit). It helps a reader, but proves nothing about this source: only the gate
  decides whether a function matches. No line 2 means the preview has no pair for it.
- `NAME: ...` says where the name came from. `proto-pdb:default.pdb` is the preview's debug file. A file whose first
  line is `// NAMES: proto-pdb:default.pdb` leaves this line out wherever that is the source.
- `FOLDED` after the address means the linker merged several identical functions into one address, and each copy
  is marked.

## `#ifdef NON_MATCHING` (§5)

The gate never defines `NON_MATCHING`, so nothing inside such a block is built or checked. It holds:

- drafts of functions that do not match yet, each with one `// best:` line saying how close it got and what still
  differs, for example `src/Apps/Vince/core/Whammy.cpp`'s `WhammyProjectileMain::InitCurve`;
- helpers that matched code may not use, kept beside those drafts, such as the free `Vector3` operators near the top
  of `Whammy.cpp`;
- in a few files, a declaration of one copy of a folded function (in `Blender.cpp`, the `_Construct<Matrix, Matrix>`
  instantiation that shares an address with a matched one).

The address lines stay outside the block, so a search still finds the function. Code outside every
`NON_MATCHING` block is the matched set, plus the scaffolds below. A draft can be wrong; treat it as a sketch.

## `// !FAKE:` lines (§4)

A `!FAKE` line sits above code the original author most likely did not write but which the compiler needs to give
retail's exact output: a temporary, a cast, a statement order, a hand-written copy of an inlined call. It has three
parts separated by `;`:

```
// !FAKE: <what it steers>; <what was written>; <why, with the evidence>
// !FAKE: c2 register allocation; neutral stand-in local (no PDB local); retail keeps elapsed in st(0) throughout
```

The first part, the kind, is one of:

- a compiler stage it steers: `c1xx front end` (parsing and code generation order), `c2 register allocation`,
  `c2 block layout`, `c2 scheduling` and other `c2 ...` stages (the optimizer and code generator), `inliner`
  (retail inlined a call this compiler won't, so the body is written out by hand), `EH state` (exception
  handling), `linker ...`, `preprocessor`;
- `retail string literal`: text copied from retail's strings, not a trick. Most of these are the source file
  paths retail passes to its debugging `new`, as in `VinceInBlender::creationFunc`;
- `provenance`: a name chosen because the debug file has none (see stand-in locals below); the code itself may well
  be original.

A few older lines use other words for the first part (`opaque tail`, on a struct padded to retail's size). To read
the original logic, read through a `!FAKE` construct to what it does; to change behaviour without breaking the
match elsewhere, leave the line and its construct together.

`// Stands in for: <plain form>` on the next line shows the ordinary code a hand-written form replaces, read off
the hand form's own operands. In `Blender.cpp`'s copy of `allocator::destroy`, the hand-written `(_Ptr)->~_Ty();`
stands in for `_Destroy(_Ptr);`. It is a comment only. Older hand forms may lack it.

## Dummy and stand-in locals (§4, §7 "Locals")

The preview's debug file names most local variables. Where it lists a function's locals but the match needs one
more, the extra local gets a neutral name (`v0`, `v2`, `tmp`, `i`, `p`) and a `!FAKE` line:

- a dummy local exists only to steer the compiler, for example to hold a value in a register or to change call
  order (`!FAKE: c2 register allocation; dummy local; ...` in `src/Apps/Vince/core/AmbientSound.cpp`);
- a stand-in local holds a value retail keeps in a register or on the stack, which the debug file does not name
  (`Critter* p = pManager->Find("WallSwitch");` in `BlenderMain::AnimationFinished`).

The neutral name says nothing about meaning on purpose: the project never invents a name the records don't give.
Rename such locals freely in your own copy; a rename alone does not change the bytes.

## `RegisterMe` and `registerMe`

Most script classes declare a nested `struct RegisterMe` and a `static RegisterMe registerMe;`, and define the
constructor:

```
BlenderMain::RegisterMe::RegisterMe()
{
    SwampScriptManager::Instance().Add("BlenderMain", creationFunc);
}
```

`Add` records the class's name with its `creationFunc`, which builds the class with `new`. That is how the game
looks a script up by name. In C++ a static object's constructor runs at startup, before `main`, so each class
registers itself without any central list. The names come from the preview's debug file. This source declares
`registerMe` but does not define it yet; the startup code that constructs it is not matched. Classes that register
scene nodes rather than scripts call `SwampNodeManager` instead (`BlenderWeapon`).

## Scaffolds (§1, §5)

A function named `pin_emit_<...>` carries a `!FAKE: c1xx front end; scaffold call; ...` line. It is not game code:
it makes the compiler emit a function retail has (often an implicit destructor) that this unit would not otherwise
produce, as `pin_emit_BlenderMain_dtor` does. It goes once the real code that emits the function is matched.

## What is not here

No game bytes: no executable, no disc data, no assets. Addresses, names and strings in the source come from the
records described above. To build and check anything, you need your own retail disc; see `SETUP.md`.
