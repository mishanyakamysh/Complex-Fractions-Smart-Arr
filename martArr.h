#ifndef MARTARR_H
#define MARTARR_H
#include <algorithm>
#include <cmath>
#include <vector>
#include <string>

template <typename T>
class SmartArr {
private:
    T* arr;
    int size = 0;
    int capacity = 0;
    static int counter;
public:
    SmartArr(int = 8);
    SmartArr(const SmartArr&);
    SmartArr(SmartArr&&) noexcept;
    ~SmartArr();
    void push_back(T);
    void insert(T, int);
    void resize();
    void resize(int);
    T* begin();
    T* end();
    SmartArr& operator=(const SmartArr&);
    T operator[](int);
   
};
#endif;