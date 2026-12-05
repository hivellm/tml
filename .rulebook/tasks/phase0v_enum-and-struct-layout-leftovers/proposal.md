# Proposal: phase0v_enum-and-struct-layout-leftovers

## Why
While making `@repr`, `@packed` and `@inline` do what they say (phase0f, v0.3.92), eight older defects in the layout of enums and structs were found and left alone because they are outside that task. One of them gives a wrong value without any message: an enum written with explicit discriminants (`A = 5`) stores the variant index, so a cast returns 0 where the source says 5.

## What Changes
Each defect found in phase0f gets a decision or a fix with a test: explicit enum discriminants outside `@flags`, `@flags` enums of an imported module, the tag-only typedef of payload enums, `align_of`, SIMD structs at the registry typedef sites, `size_of` on the MIR path, the routing rule on the `--legacy` and Cranelift paths, and the names of local impl methods.

## Impact
- Affected specs: none
- Affected code: none
- Breaking change: NO
- User benefit: none
