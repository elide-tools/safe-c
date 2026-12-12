// expect: 'p' is used after it was moved from; assign it a new value first
// static_cast<T&&>(p) moves p just as std::move(p) does; *p then follows the
// null pointer the move left behind.
#include <memory>
#include <utility>
void take(std::unique_ptr<int> p) {}
int main() {
  auto p = std::make_unique<int>(1);
  take(static_cast<std::unique_ptr<int> &&>(p));
  return *p;
}
