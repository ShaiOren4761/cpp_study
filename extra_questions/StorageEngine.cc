#include <iostream>

class Storage{
    public:
        Storage(int size){
            _size = size;
            std::cout << "Storage of size " << size << " declared \n";
        }

        virtual ~Storage(){
            std::cout << "Storage destructor called \n";
        }

        virtual void write(int value) = 0;
        virtual int read(int index) const = 0;
        virtual int size() const = 0;
    
    protected:
        int _size;
};

class MemoryStorage : public Storage{
    public:
        MemoryStorage(int size) : Storage(size) {
            _nums = new int[size];
            _offset = 0;
            std::cout << "MemoryStorage declared, int[] of size " << size << " allocated to the heap. \n";
        }

        ~MemoryStorage() override{
            delete[] _nums;
            std::cout << "MemoryStorage destructor called. \n";
        }
    
    void write(int value) override{
        if (_offset == _size){
            std::cout << "MemoryStorage full. Cannot write more integers. \n";
            return;
        }

        _nums[_offset++] = value;
    }

    int read(int index) const override {
        if (index >= _offset || index < 0){
            std::cout << "Invalid index provded. Returning -1.";
            return -1;
        }
        return _nums[index];
    }
    
    int size() const override{
        return _offset;
    }

    private:
        int* _nums;
        int _offset;
};


class FileStorage : public Storage{
    public:
        FileStorage(int size) : Storage(size){

        }
};




int main() {
    Storage* storage = new MemoryStorage(100);

    storage->write(42);
    storage->write(17);

    std::cout << storage->read(0) << '\n'; // 42
    std::cout << storage->size() << '\n';  // 2

    delete storage;
}