
#include <iostream>
#include <cstddef>
#include <utility>
using namespace std;

class IntArray {
private:
    size_t size_;  
    int* data_;  

public:
    
    explicit IntArray(size_t n)
        : size_(n), data_(new int[n]{}) {
        
    }

   
    ~IntArray() {
        delete[] data_; 
    }

    
    IntArray(const IntArray& other)
        : size_(other.size_),
          data_(new int[other.size_]) {

       
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }


    IntArray& operator=(const IntArray& other) {

        if (this == &other) {
            return *this; // 
        }

        int* newData = new int[other.size_];

        for (size_t i = 0; i < other.size_; ++i) {
            newData[i] = other.data_[i];
        }

        delete[] data_;

        data_ = newData;
        size_ = other.size_;

        return *this;
    }

    IntArray(IntArray&& other) noexcept
        : size_(other.size_),
          data_(other.data_) {

        other.size_ = 0;
        other.data_ = nullptr;
    }


    IntArray& operator=(IntArray&& other) noexcept {

        if (this != &other) {
            delete[] data_;

            // Забираем ресурс у other
            size_ = other.size_;
            data_ = other.data_;

            // other больше не владеет памятью
            other.size_ = 0;
            other.data_ = nullptr;
        }

        return *this;
    }


    int& operator[](size_t i) {
        return data_[i];
    }


    const int& operator[](size_t i) const {
        return data_[i];
    }

    // 9. МЕТОД SIZE()
    size_t size() const {
        return size_;
    }
};

int main() {
    IntArray a(3);   // Параметризованный конструктор
    a[0] = 10;
    a[1] = 20;
    a[2] = 30;

    IntArray b = a;  // Конструктор копирования
    b[0] = 100;      // a[0] останется 10

    IntArray c(2);
    c = a;           // Копирующее присваивание
    c = c;           // Безопасное самоприсваивание

    IntArray d = std::move(b); // Конструктор перемещения

    c = std::move(d); // Перемещающее присваивание

    const IntArray& ref = a;
    // Используется const operator[]
    cout << ref[0] << "\n";

    cout << "a size = " << a.size() << "\n";
    cout << "c size = " << c.size() << "\n";
    cout << "c[0] = " << c[0] << "\n";
}
