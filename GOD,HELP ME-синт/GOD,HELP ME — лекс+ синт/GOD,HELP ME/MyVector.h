#pragma once
template <typename T>
class MyVector {
private:
    T* data;
    int size_;
    int cap_;
public:
    MyVector() : data(nullptr), size_(0), cap_(0) {}
    ~MyVector() { delete[] data; }

    MyVector(const MyVector& other) : data(nullptr), size_(0), cap_(0) {
        for (int i = 0; i < other.size_; ++i) push_back(other.data[i]);
    }

    MyVector& operator=(const MyVector& other) {
        if (this != &other) {
            delete[] data;
            data = nullptr;
            size_ = 0;
            cap_ = 0;
            for (int i = 0; i < other.size_; ++i) push_back(other.data[i]);
        }
        return *this;
    }

    void push_back(const T& v) {
        if (size_ == cap_) {
            int newCap = (cap_ == 0) ? 8 : cap_ * 2;
            T* newData = new T[newCap];
            for (int i = 0; i < size_; ++i) newData[i] = data[i];
            delete[] data;
            data = newData;
            cap_ = newCap;
        }
        data[size_++] = v;
    }
    int size() const { return size_; }
    const T& operator[](int i) const { return data[i]; }
    T& operator[](int i) { return data[i]; }
};