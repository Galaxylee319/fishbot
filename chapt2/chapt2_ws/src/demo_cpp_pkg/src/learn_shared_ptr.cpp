
//#include <iostream>
//#include <memory>
#include<bits/stdc++.h>

using namespace std;

int main(int argc, char **argv){
    (void)argc;
    (void)argv;

    auto p1 = make_shared<string>("This is a str. ");
    cout<<"p1 的引用计数为："<<p1.use_count()<<", 指向的内存地址为："<<p1.get()<<endl;

    auto p2 = p1;
    cout<<"p1 的引用计数为："<<p1.use_count()<<", 指向的内存地址为："<<p1.get()<<endl;
    cout<<"p2 的引用计数为："<<p2.use_count()<<", 指向的内存地址为："<<p2.get()<<endl;

    p1.reset();
    cout<<"p1 的引用计数为："<<p1.use_count()<<", 指向的内存地址为："<<p1.get()<<endl;
    cout<<"p2 的引用计数为："<<p2.use_count()<<", 指向的内存地址为："<<p2.get()<<endl;
    cout<<"p2 指向资源的内容为："<<p2->c_str()<<endl;

    return 0;
}