# elide/23.x: Safe C on LLVM 23

This branch carries [Safe C / Safe C++](https://github.com/safe-c-project/safe-c)
on swiftlang `stable/23.x`, so the Elide toolchain can ship a Safe C checker built
from the same LLVM release (23.1.6) as its own clang. It is built as a separate,
opt-in add-on; it never replaces the toolchain's default clang.

## Bases

| What | Commit |
| --- | --- |
| swiftlang/llvm-project `stable/23.x` (contains `llvmorg-23.1.6`) | `b020f209c0bda0108416ed4b0b36471838716774` |
| safe-c-project/safe-c `main` (tag `safe-c-v0.5.13`) | `42fb6eb42291fc937e25a9fd4c8ed49a0799ae73` |
| Safe C's merge-base with swiftlang `next` | `e8a437232002e97754090111994707c0246b34de` |

## Series

On top of the swiftlang base, in order:

1. `[Safe C] Import the Safe C / Safe C++ compiler core`: Safe C's changes
   (merge-base..main) under `clang/include`, `clang/lib`, `clang/docs`,
   `clang-tools-extra`, `llvm/include`, `llvm/lib`, `llvm/utils/lit`, applied
   with a 3-way merge. The commit message lists every conflict and how it was
   resolved.
2. `[Safe C] Import the Safe C / Safe C++ lit tests`: the same for `clang/test`.
3. `[Safe C] Import safe-c-std, safe-cxx-std, safe-c-types and front-end scripts`:
   `safe-c-std/`, `safe-cxx-std/`, `safe-c-types/`, the top-level scripts of
   `clang/utils/safe-c/` and `clang/utils/safe-cxx/`, and Safe C's `README.md`.
4. `[elide] Port Safe C to the LLVM 23 / ClangIR 23 APIs`: fixes for API drift
   between LLVM main and `stable/23.x`.
5. This file.

The squash commits keep Safe C's upstream author; the port commits are ours.

## Excluded upstream paths

Not imported: Safe C's changes to `.github/` and `.gitignore`, `.vscode/`,
`AGENTS.md`, `CONTRIBUTING.md`, `NULLSAFE.md`, `PERFORMANCE.md`, `docs/`, `safe-c-docs/`
(docs site), `safe-c-notes/` (notes, audits, ports), `safe-c-lean/` (Lean
proofs), `playground/`, `tools/`, `try/`, and the corpora and harnesses under
`clang/utils/safe-c/*/` and `clang/utils/safe-cxx/*/` (Juliet, CVE cases,
races, holes, spike, ports, fuzz, ...), `clang/utils/safe-c/*.ts`,
`clang/utils/safe-c/juliet_*`, and `clang/utils/nullability-safety/`.
`README.md` links into `safe-c-docs/`, which is not here.

## Building

Safe C's ownership check (`-fsafe-c`) runs on ClangIR, so the build needs MLIR
and ClangIR:

```
-DLLVM_ENABLE_PROJECTS="clang;mlir"
-DCLANG_ENABLE_CIR=ON
-DLLVM_TARGETS_TO_BUILD="X86;AArch64"
```

`-fsafe-cxx` needs neither, but the add-on enables both.

## Re-syncing

To move to newer upstreams, rebuild the series rather than merging:

1. Pick the new `stable/23.x` commit (or a later `stable/*` branch) and the new
   Safe C `main` commit; let `MB` be `git merge-base <safe-c main> swiftlang/next`.
2. For each import commit, make a commit on `MB` whose tree is `MB` plus the
   listed paths from Safe C `main` (for example with a temporary index:
   `git read-tree MB; git ls-tree -r <safe-c main> -- <paths> | git update-index --index-info`),
   then cherry-pick it onto the new base and resolve conflicts the same way:
   keep the base's code, add only Safe C's lines.
3. Re-apply or drop the `[elide]` port commits (a later LLVM base may already
   have the APIs), re-audit Safe C's added code against the base's
   declarations, and update the table above.
