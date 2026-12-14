// expect: 'int_ref1' points into 'iter1', which a later call may move or free before 'int_ref1' is used
// Two iterators into one vector, passed to one function: clearing through
// iter2 frees the buffer int_ref1 (taken through iter1) points into.
#include <vector>
struct A {
  std::vector<int> m_vec1;
};
template <typename T> void foo1(T iter1, T iter2) {
  iter1->m_vec1.push_back(7);
  auto &int_ref1 = iter1->m_vec1[0];
  iter2->m_vec1.clear();
  iter2->m_vec1.shrink_to_fit();
  int_ref1 = 9;
}
int main() {
  std::vector<A> a_vec(1);
  foo1(a_vec.begin(), a_vec.begin());
}
