#include <iostream>
#include <cmath>

using namespace std;

size_t MAX = 2147483647;
size_t x = 1;
size_t a =16807;
size_t b = 0;

size_t random_num() {
  x = (a * x + b) % MAX;
  return x;
}



int main() {
  
  int count = 0;

  for (size_t i = 0; i < 1000000; i++) {
    double px = double(random_num())/double(MAX-1);
    double py = double(random_num())/double(MAX-1);

    if (pow(abs(px), 2.0/3.0) + pow(abs(py), 2.0/3.0) <= 1) count += 1;
  }

  double res = double(count)/1000000 * 4.0;
  cout << res << endl;


	return 0;
}