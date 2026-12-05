# The owner's request that opened cycle 1 (2026-12-05)

## Decision

Not a decision. This is the request the cycle answers, translated from
Portuguese as faithfully as possible, followed by voice B's reading of it.

## The request (translation)

> I want to take advantage of the fact that technology has evolved since the
> start of the project to do a general analysis. One point bothers me deeply
> today: our test system is getting slower and slower because of the linker.
> Maybe think about a hybrid approach, with a VM or an interpreter, to optimise
> the tests, leaving the build process only for when the user actually wants to
> generate the final executable. Also take the opportunity to analyse the
> project as a whole and list attention points regarding the premise and the
> earlier models that modelled it up to here. As an evolution in the way of
> working, I want you to talk to the other open session and use the same
> structure it is using: multiple LLMs together, through 9router, with Jev, and
> Astra as the judge for long cycle control. This is the structure we will use
> from now on.

Two instructions given later the same day:

> Here in TML everything is in English; that standard is not to be changed.

The owner also asks, as a standing preference, to be told in plain language
whether something is viable, what it means and what there is to decide, not
compiler internals.

## Voice B's reading (an interpretation, open to challenge)

The request contains four questions and one instruction about method.

1. **Is the linker what makes the tests slow?** The owner states it as the
   cause. It has to be measured before it is accepted. If it is not the linker,
   what is?
2. **Is a hybrid worth building?** Run tests through something that does not
   need the full build (a VM, an interpreter, a JIT), and keep the full
   compile-and-link only for producing the final executable. Which variant, at
   what cost, with what risk, and is there something cheaper that gets most of
   the benefit?
3. **What should the owner watch for regarding the premise?** What the project
   set out to be, what it is now, and whether the difference was decided or
   drifted.
4. **What should the owner watch for regarding how earlier models built it?**
   Habits and decisions of the earlier AI-driven work that should not be
   repeated.
5. **Method.** This multi-model structure is how long cycles are run from now
   on.

Questions 1 and 2 can be answered with measurements and experiments, and the
council may close them. Questions 3 and 4 touch the premise and the goals of the
project: the council lists and argues, and the decisions stay with the owner
(`owner-pending-*` documents).

## Evidence

The request itself. The fact base gathered for it is in
`docs/analysis/general-review-2026-12/`.
