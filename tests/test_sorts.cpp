// 정렬 함수 정확성 테스트.
//
//   make test
//
// 각 알고리즘에 빈 배열, 단일 원소, 오름차순/내림차순, 중복이 많은 입력,
// 난수 입력을 넣고 (1) 오름차순 정렬 여부와 (2) 원소 구성(순열)이 보존되는지를
// 함께 확인한다.

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "sortingFunctions.h"

namespace {

using SortFn = void (*)(int *, int);

struct Algorithm {
  const char *name;
  SortFn fn;
};

const Algorithm kAlgorithms[] = {
    {"bubble", bubble},
    {"selectAndSwap", selectAndSwap},
    {"mergeSortWrapper", mergeSortWrapper},
    {"shellSort", shellSort},
    {"quickSortWrapper", quickSortWrapper},
};

int g_cases = 0;
int g_failures = 0;

void expectSorted(const Algorithm &algo, const std::vector<int> &input) {
  std::vector<int> expected = input;
  std::sort(expected.begin(), expected.end());

  std::vector<int> actual = input;
  // 길이가 0일 때도 data()가 유효한 포인터를 가리키도록 여유 공간을 둔다.
  actual.push_back(0);
  algo.fn(actual.data(), static_cast<int>(input.size()));
  actual.pop_back();

  ++g_cases;
  if (actual != expected) {
    std::printf("FAIL: %s (n=%zu)\n", algo.name, input.size());
    ++g_failures;
  }
}

void runAll(const std::vector<int> &input) {
  for (const Algorithm &algo : kAlgorithms) {
    expectSorted(algo, input);
  }
}

std::vector<int> ascending(int n) {
  std::vector<int> v;
  for (int i = 0; i < n; ++i) v.push_back(i);
  return v;
}

std::vector<int> descending(int n) {
  std::vector<int> v;
  for (int i = n; i > 0; --i) v.push_back(i);
  return v;
}

std::vector<int> repeated(int n, int modulo) {
  std::vector<int> v;
  for (int i = 0; i < n; ++i) v.push_back(i % modulo);
  return v;
}

}  // namespace

int main() {
  runAll({});
  runAll({7});
  runAll({1, 2});
  runAll({2, 1});
  runAll(std::vector<int>(50, 42));  // 모두 같은 값
  runAll(ascending(50));             // 이미 정렬된 입력
  runAll(descending(50));            // 역순 입력
  runAll(repeated(200, 3));          // 중복이 많은 입력

  // 실제 실행과 같은 조건(1~100 사이 값, 1000개)
  std::vector<int> large(1000);
  std::srand(12345);
  for (int &x : large) x = std::rand() % 100 + 1;
  runAll(large);

  // 무작위 입력 200회
  std::srand(12345);
  for (int t = 0; t < 200; ++t) {
    std::vector<int> v;
    int n = std::rand() % 60;
    for (int i = 0; i < n; ++i) v.push_back(std::rand() % 10);
    runAll(v);
  }

  std::printf("%d cases, %d failures\n", g_cases, g_failures);
  return g_failures == 0 ? 0 : 1;
}
