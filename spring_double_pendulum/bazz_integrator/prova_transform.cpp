#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

int main() {
  std::vector<int> v1{1, 2, 3, 4, 5};
  std::vector<int> v2{6, 7, 8, 9, 10};
  std::vector<int> res_somma(5);
  std::vector<int> res_multiply(5);

  for (size_t i = 0; i < v1.size(); i++) {
    std::cout << "v1[" << i << "] = " << v1[i] << '\n';
  };
  std::cout << "\n";

  for (size_t i = 0; i < v2.size(); i++) {
    std::cout << "v2[" << i << "] = " << v2[i] << '\n';
  };
  std::cout << "\n";

  for (size_t i = 0; i < res_somma.size(); i++) {
    std::cout << "res_somma[" << i << "] = " << res_somma[i] << '\n';
  };
  std::cout << "\n";
  std::cout << "\n";

  std::transform(v1.begin(), v1.end(), v2.begin(), res_somma.begin(),
                 std::plus<int>());
  std::cout << "  DOPO TRANSFORM somma \n";

  for (size_t i = 0; i < v1.size(); i++) {
    std::cout << "v1[" << i << "] = " << v1[i] << '\n';
  };
  std::cout << "\n";

  for (size_t i = 0; i < v2.size(); i++) {
    std::cout << "v2[" << i << "] = " << v2[i] << '\n';
  };
  std::cout << "\n";

  for (size_t i = 0; i < res_somma.size(); i++) {
    std::cout << "res_somma[" << i << "] = " << res_somma[i] << '\n';
  };
  std::cout << "\n";
  std::cout << "\n";

  std::transform(v1.begin(), v1.end(), res_multiply.begin(),
                 std::bind(std::multiplies<float>(), std::placeholders::_1, 3));
  std::cout << "  DOPO TRANSFORM moltiplicazione\n";
  
  for (size_t i = 0; i < v1.size(); i++) {
    std::cout << "v1[" << i << "] = " << v1[i] << '\n';
  };
  std::cout << "\n";

  for (size_t i = 0; i < v2.size(); i++) {
    std::cout << "v2[" << i << "] = " << v2[i] << '\n';
  };
  std::cout << "\n";

  for (size_t i = 0; i < res_multiply.size(); i++) {
    std::cout << "res_multiply[" << i << "] = " << res_multiply[i] << '\n';
  };
}