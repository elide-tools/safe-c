## What changed

- Same compiler as v0.5.11, which shipped without a macOS package because a docs check failed on that runner. This release adds it.

- glibc 2.44 under `_GNU_SOURCE` or C23 (#254): Safe C files that call `strchr`, `strrchr` or `memchr` no longer get an error from inside glibc's `string.h` or crash the compiler. A `?:` that mixes a terminated and an unterminated pointer is allowed where it is never evaluated (a `_Generic` controlling expression, `sizeof`, `typeof`) and still refused everywhere else.
- Hole closed (#253): using an object after `static_cast<T&&>(x)` or `std::forward<T>(x)` compiled. It is now an error, the same as after `std::move(x)`.
- Docs: Safe C++ works without the C++ standard library, using your own containers marked `[[gsl::Owner]]` in an `-isystem` header (FAQ and safe-cxx-rules.md, "Your own containers").

## Upgrading

- Code that uses an object after `static_cast<T&&>(x)` or `std::forward<T>(x)` now gets an error. Assign it a new value before using it again.
