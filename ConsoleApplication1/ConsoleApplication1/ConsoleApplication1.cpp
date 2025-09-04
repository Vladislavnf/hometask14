#include <iostream>
#include <stdexcept>

template <typename T>
class Array {
private:
    T* data;         
    int size;         
    int count;
    int grow;         

public:
  
    Array(int initSize = 0, int growBy = 1) : size(initSize), count(0), grow(growBy) {
        if (size < 0) size = 0;
        data = (size > 0) ? new T[size] : nullptr;
    }

 
    ~Array() {
        delete[] data;
    }


    Array(const Array& other) : size(other.size), count(other.count), grow(other.grow) {
        data = (size > 0) ? new T[size] : nullptr;
        for (int i = 0; i < count; i++) {
            data[i] = other.data[i];
        }
    }

    Array& operator=(const Array& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            count = other.count;
            grow = other.grow;
            data = (size > 0) ? new T[size] : nullptr;
            for (int i = 0; i < count; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    int GetSize() const {
        return size;
    }

    void SetSize(int newSize, int growBy = 1) {
        if (newSize < 0) return;
        grow = (growBy > 0) ? growBy : 1;

        T* newData = (newSize > 0) ? new T[newSize] : nullptr;
        int elementsToCopy = (newSize < count) ? newSize : count;

        for (int i = 0; i < elementsToCopy; i++) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        size = newSize;
        count = elementsToCopy;
    }

    int GetUpperBound() const {
        return (count > 0) ? count - 1 : -1;
    }

   
    bool IsEmpty() const {
        return count == 0;
    }

    
    void FreeExtra() {
        if (count < size) {
            SetSize(count, grow);
        }
    }

    void RemoveAll() {
        delete[] data;
        data = nullptr;
        size = 0;
        count = 0;
    }

    T GetAt(int index) const {
        if (index < 0 || index >= count)
            throw std::out_of_range("Індекс виходить за межі!");
        return data[index];
    }

    
    void SetAt(int index, const T& value) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Індекс виходить за межі!");
        if (index >= count) count = index + 1;
        data[index] = value;
    }

  
    T& operator[](int index) {
        if (index < 0 || index >= count)
            throw std::out_of_range("Індекс виходить за межі!");
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= count)
            throw std::out_of_range("Індекс виходить за межі!");
        return data[index];
    }

 
    void Add(const T& value) {
        if (count >= size) {
            SetSize(size + grow, grow);
        }
        data[count++] = value;
    }

   
    void Append(const Array& other) {
        for (int i = 0; i < other.count; i++) {
            Add(other.data[i]);
        }
    }

    T* GetData() {
        return data;
    }

    const T* GetData() const {
        return data;
    }

   
    void InsertAt(int index, const T& value) {
        if (index < 0 || index > count)
            throw std::out_of_range("Індекс виходить за межі!");

        if (count >= size) {
            SetSize(size + grow, grow);
        }

        for (int i = count; i > index; i--) {
            data[i] = data[i - 1];
        }

        data[index] = value;
        count++;
    }

   
    void RemoveAt(int index) {
        if (index < 0 || index >= count)
            throw std::out_of_range("Індекс виходить за межі!");

        for (int i = index; i < count - 1; i++) {
            data[i] = data[i + 1];
        }
        count--;
    }

    int GetCount() const {
        return count;
    }
};


int main() {
    Array<int> arr(5, 5);

    std::cout << "Додаємо числа 1..7\n";
    for (int i = 1; i <= 7; i++) {
        arr.Add(i);
    }

    std::cout << "Елементи масиву: ";
    for (int i = 0; i < arr.GetCount(); i++) {
        std::cout << arr[i] << " ";
    }

    std::cout << "\nUpperBound = " << arr.GetUpperBound() << "\n";
    std::cout << "Size = " << arr.GetSize() << "\n";

    std::cout << "Вставляємо число 99 на позицію 3\n";
    arr.InsertAt(3, 99);

    for (int i = 0; i < arr.GetCount(); i++) {
        std::cout << arr[i] << " ";
    }

    std::cout << "\nВидаляємо елемент на позиції 2\n";
    arr.RemoveAt(2);

    for (int i = 0; i < arr.GetCount(); i++) {
        std::cout << arr[i] << " ";
    }

    std::cout << "\nFreeExtra()\n";
    arr.FreeExtra();
    std::cout << "Size = " << arr.GetSize() << ", Count = " << arr.GetCount() << "\n";

    return 0;
}