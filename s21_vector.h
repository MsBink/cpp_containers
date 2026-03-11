#ifndef __S21_VECTOR__
#define __S21_VECTOR__
#include <limits>
#include <vector>
namespace s21 {
    
template <class T>
class vector
{
public:

    // member types
    using value_type = T;
    using reference = T &;
    using const_reference = const T &;
    using iterator = T *;
    using const_iterator = const T *;
    using size_type = std::size_t; 
    

    //member functions
    vector() : data_(nullptr), size_(0), capacity_(0)  {}

    explicit vector(size_type n) : data_(new value_type[n]{}), size_(n), capacity_(n) {}

    vector(std::initializer_list<value_type> const &items) : vector(items.size()) {
        std::copy(items.begin(), items.end(), data_);
    }

    vector(const vector &other) : vector(other.size_) {
        std::copy(other.data_, other.data_ + size_, data_);
    }
    
    vector(vector &&other) noexcept : vector()  {
        swap(std::move(other));
    }

    ~vector() {
        clear();
    }

    const vector& operator=(vector &&other) noexcept {
        if(this != &other) swap(std::move(other));
        return *this;
    };

    // accessors
    inline reference at(size_type pos)  {
        if (pos >= size_) throw std::out_of_range("Index out of range: " + std::to_string(pos));
        return data_[pos];
    }

    inline reference operator[](size_type pos) {
        return data_[pos];
    }

    inline const_reference front() const { return *data_; }

    inline const_reference back() const { return data_[size_ - 1]; }
    
    T* data() {
        return data_;  
    }


    //iterators
    iterator begin() { 
        return data_; 
    }

    iterator end() {
        return data_ + size_; 
    }

    // capacity
    inline bool empty() { return size_ == 0; }

    inline size_type size() { return size_; }

    size_type max_size() {
        return std::numeric_limits<size_type>::max() / sizeof(T) / 2;
    }

    void reserve(size_type size) {
        if (size <= capacity_) return;
        T *tmp = new T[size]{};
        std::move(data_, data_ + size_, tmp);
        delete[] data_;
        data_ = std::move(tmp);
        capacity_ = size; 
    }

    inline size_type capacity() { return capacity_ ;}
    
    void shrink_to_fit() {
        if (size_ >= capacity_) return;
        value_type *tmp = new value_type[size_];
        std::move(data_, data_ + size_, tmp);
        delete []data_;
        data_ = tmp;
        capacity_ = size_;
    }

    //modifiers
    void clear() {
        delete[] data_;
        data_ = nullptr;
        size_  = 0;
        capacity_ = 0;
    }

    iterator insert(iterator pos, const_reference value) {
        size_type idx =  pos - data_;
        if(size_ + 1 > capacity_) {
            reserve(capacity_ ? capacity_ * 2 : 1);
        }
        std::move_backward(data_ + idx, data_ + size_, data_ + size_ + 1);
        data_[idx] = value;
        ++size_;
        return data_ + idx;
            
    }

    void erase(iterator pos) {
        std::move(pos + 1, data_ + size_, pos);
        --size_;
    }

    void push_back(const_reference value) {
        if(size_ + 1 > capacity_) {
            reserve(capacity_ ? capacity_ * 2 : 1);
        }
        data_[size_] = value;
        ++size_;
    }

    void pop_back() {
        if(size_) --size_;
    }

    template <class... Args>
    iterator insert_many(const_iterator pos, Args&&... args) {
        iterator it(const_cast<iterator>(pos));
        for(auto el : {std::forward<Args>(args)...}) {
            it = insert(it, el) + 1;
        }
        return it;
    }

    template <class... Args>
    void insert_many_back(Args&&... args) {
        insert_many(end(), std::forward<Args>(args)...);
        
    }

    void swap(vector &other) {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    void swap(vector &&other) {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }
 
private:
    T *data_;
    size_type size_;
    size_type capacity_;
};



}




#endif