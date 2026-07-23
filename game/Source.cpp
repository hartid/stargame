#include <iostream>
using namespace std;

int main() {
    short a = 23, b = -30, c = 42, d = 21;

    short result = ~(a | b) & d & ~c;

    cout << "Result: " << result << endl;

    return 0;
}