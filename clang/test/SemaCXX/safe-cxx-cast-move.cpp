// A move is any expression that turns a local lvalue into an xvalue, not
// only a call named std::move: static_cast<T&&>(x) and std::forward<T>(x)
// with T not a reference move x too, and x may not be used after them until
// it is assigned again.

// RUN: %clang_cc1 -std=c++20 -fsyntax-only -fsafe-cxx -isystem %S/Inputs/safe-cxx-smart-ptr -verify %s

#include <memory>

struct Str {
  unsigned n = 1;
  unsigned size() const { return n; }
};

void take(std::unique_ptr<int> p);
void take_s(Str s);

int castUniquePtr() {
  auto p = std::make_unique<int>(1);
  take(static_cast<std::unique_ptr<int> &&>(p)); // expected-note {{moved from here}}
  return *p; // expected-error {{'p' is used after it was moved from}}
}

unsigned castStr() {
  Str s;
  take_s(static_cast<Str &&>(s)); // expected-note {{moved from here}}
  return s.size(); // expected-error {{'s' is used after it was moved from}}
}

unsigned forwardNonReference() {
  Str s;
  take_s(std::forward<Str>(s)); // expected-note {{moved from here}}
  return s.size(); // expected-error {{'s' is used after it was moved from}}
}

unsigned forwardLvalueReference() {
  Str s;
  Str &r = std::forward<Str &>(s);
  return r.size() + s.size();
}

unsigned castInBranch(bool b) {
  Str s;
  if (b)
    take_s(static_cast<Str &&>(s)); // expected-note {{moved from here}}
  return s.size(); // expected-error {{'s' is used after it was moved from}}
}

unsigned reassignAfterCast() {
  Str s;
  take_s(static_cast<Str &&>(s));
  s = Str();
  return s.size();
}

template <class T> void fwd(T &&x) { take_s(static_cast<T &&>(x)); }

unsigned forwardLvalueArg() {
  Str s;
  fwd(s);
  return s.size();
}

unsigned forwardMovedArg() {
  Str s;
  fwd(std::move(s)); // expected-note {{moved from here}}
  return s.size(); // expected-error {{'s' is used after it was moved from}}
}
