#include <iostream>
#include <algorithm>
using namespace std;

int main(int argc, char **argv){
    (void)argc;
    (void)argv;
    auto add = [](int a, int b) -> int {return a + b;};//lambda
    int sum = add(3,5);
    auto print_sum = [sum]()->void {cout<<"3 + 5 = "<<sum<<endl;};
    print_sum();
    return 0;
}