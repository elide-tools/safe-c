## What changed

- Hole closed: a function taking two iterators of one container type could change the container through one and write through a reference taken from the other (`iter2->v.clear(); r = 9;` where `r` came from `iter1`). It is now an error.
- Merged the latest upstream LLVM and Apple Clang (swiftlang/next), including their newest lifetime safety and bounds safety work.
- Docs: FAQ "Can I write my own vector or other container?".

## Upgrading

- A function that changes a container through one iterator parameter while using a reference taken through another iterator parameter of the same type now gets an error. Take the reference after the change, or pass an index.
