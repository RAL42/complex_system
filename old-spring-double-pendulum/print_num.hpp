#ifndef print_hpp
#define print_hpp

template <typename T>
void print(T number, int sintax) {
  if (sintax == 1)
    std::cout << number << ' ';
  else if (sintax == 2) // "c" sta per "a Capo"
    std::cout << number << '\n';
}

#endif