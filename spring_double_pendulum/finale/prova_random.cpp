#include <time.h>  // So we can use time() function

#include <iostream>  // To output results to console

int main() {
  srand(time(NULL));  // Randomize seed initialization
  for (int i = 0; i < 5; i++) {
    std::cout << rand() % 2 << " ";  // Output the results to console
  }
  std::cout << "\n ";  // Output the results to console

  // return 0; //Generate an "EXIT SUCCESS" return code
}