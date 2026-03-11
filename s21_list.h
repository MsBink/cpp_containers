#ifndef __S21_LIST__
#define __S21_LIST__
#include <limits>

namespace s21 {

template <class T>
class list
{
private:
    /* data */
    struct Node
    {
        Node *prev;
        Node *next;
        T val;
        Node() : prev(nullptr), next(nullptr) {}
        Node(const T& val) : prev(nullptr), next(nullptr), val(val) {}
    };
    
public:

    // List member types
    using value_type = T;
    using reference = T &;
    using const_reference = const T &;
    using size_type = std::size_t;

    //iterator
    template <class NodePtr, class Ref>
    class ListBaseIterator {
    public:
        NodePtr curr_;

        ListBaseIterator() : curr_(nullptr) {}
        ListBaseIterator(NodePtr node) : curr_(node) {}

        ListBaseIterator(const ListBaseIterator<Node*, T&>& other) : curr_(other.curr_) {}

        Ref operator*() const { return curr_->val; }
        
        ListBaseIterator& operator++() {
            curr_ = curr_->next;
            return *this;
        }

        ListBaseIterator operator++(int) {
            ListBaseIterator tmp = *this;
            curr_ = curr_->next;
            return tmp;
        }

        ListBaseIterator& operator--() {
            curr_ = curr_->prev;
            return *this;
        }

        ListBaseIterator operator--(int) {
            ListBaseIterator tmp = *this;
            curr_ = curr_->prev;
            return tmp;
        }

        bool operator==(const ListBaseIterator &other) const { return curr_ == other.curr_; }
        bool operator!=(const ListBaseIterator &other) const { return curr_ != other.curr_; }

        const ListBaseIterator& operator=(const ListBaseIterator &other) {
            this->curr_ = other.curr_;
            return *this;
        }

    };

    using iterator = ListBaseIterator<Node *, reference>;
    using const_iterator = ListBaseIterator<const Node *, const_reference>;

    // List Functions
    list() {
        sentinel_ = new Node{};
        sentinel_->next = sentinel_;
        sentinel_->prev = sentinel_;
        sentinel_->val = T();
        size_ = 0;
    }


    explicit list(size_type n) : list() {
        for(size_type i{}; i < n; ++i) push_back(T());
    }

    list(std::initializer_list<value_type> const &items) : list() {
        for(const auto &item : items) push_back(item);
    }

    list(const list &l) : list() {
        for(Node *curr = l.sentinel_->next; curr != l.sentinel_; curr = curr->next) {
            push_back(curr->val);
        }
    }

    list(list &&l) noexcept;
    list& operator=(list &&l) noexcept;

    ~list() {
        clear();
        delete sentinel_;
    }
    
    //accesors
    const_reference front() const { return sentinel_->next->val; }
    const_reference back() const { return sentinel_->prev->val; }

    //iterators
    iterator begin() const { return sentinel_->next; }
    iterator end() const { return sentinel_; }

    //List Capacity
    bool empty() const { return size_ == 0; }
    size_type size() const { return size_; }
    size_type max_size() const {
        return std::numeric_limits<size_type>::max() / sizeof(Node);
    };

    //List Modifiers
    void clear();
    iterator insert(iterator pos, const_reference value);
    void erase(iterator pos);

    void push_back(const_reference value) {
        insert(end(), value);
    }

    void pop_back() {
        erase(--end());
    }

    void push_front(const_reference value) {
        insert(begin(), value);
    }

    void pop_front() {
        erase(begin());
    }

    void swap(list& other) {
        std::swap(sentinel_, other.sentinel_);
        std::swap(size_, other.size_);
    }

    template <class... Args>
    iterator insert_many(const_iterator pos, Args&&... args) {
        iterator it(const_cast<Node *>(pos.curr_));
        
        (insert(it, std::forward<Args>(args)), ...);
         
        return --it;

    }

    template <class... Args>
    void insert_many_back(Args&&... args) {
        insert_many(end(), std::forward<Args>(args)...);
    }

    
    template <class... Args>
    void insert_many_front(Args&&... args) {
        insert_many(begin(), std::forward<Args>(args)...);
    }
    

    void merge(list& other);
    void splice(const_iterator pos, list& other);
    void reverse();
    void unique();
    void sort();


     
    private:
        Node *sentinel_;
        size_type size_;
};


template <class T>
list<T>::list(list<T> &&l) noexcept {
    sentinel_ = l.sentinel_;
    size_ = l.size_;
    l.sentinel_ = nullptr;
    l.size_ = 0;
}


template <class T>
list<T>& list<T>::operator=(list &&l) noexcept {
    if(&l != this) {
        std::swap(sentinel_, l.sentinel_);
        std::swap(size_, l.size_);
    }
    return *this;
}


template <class T>
void list<T>::clear() {
    if(!sentinel_) return;
    Node *next = sentinel_->next;
    while (next != sentinel_) {
        next = next->next;
        delete next->prev;
    }
    sentinel_->next = next;
    sentinel_->prev = next;
    size_ = 0;
}


template <class T>
typename list<T>::iterator list<T>::insert(iterator pos, const_reference value) {
    Node *new_node = new Node();
    new_node->val = value;
    new_node->next = pos.curr_;
    new_node->prev = pos.curr_->prev;
    new_node->prev->next = new_node;
    pos.curr_->prev = new_node;

    ++size_;
    return iterator(new_node);
}

template <class T>
void list<T>::erase(iterator pos) {
    Node *curr = pos.curr_;
    if(curr == sentinel_) return;
    
    curr->prev->next = curr->next;
    curr->next->prev = curr->prev;
    delete curr;
    
    --size_;
}

template <class T>
void list<T>::merge(list<T>& other) {
    if (this == &other) return;
    auto it_self = begin();
    auto it_other{other.begin()};
    while(it_self != sentinel_ && it_other != other.end()) {
        if(*it_other < *it_self) {
            insert(it_self, *it_other);
            ++it_other;
        }
        else {
            ++it_self;
        }
    }
    while(it_other != other.end()){
        push_back(*it_other);
        ++it_other;
    }
    other.clear();
}

template <class T>
void list<T>::splice(const_iterator pos, list<T>& other) {
    if(this == &other || other.empty()) return;
    Node *first = other.sentinel_->next;
    Node *last = other.sentinel_->prev;
    other.sentinel_->next = other.sentinel_;
    other.sentinel_->prev = other.sentinel_;

    
    Node *curr = const_cast<Node *>(pos.curr_);
    first->prev = curr->prev;
    curr->prev->next = first;
    last->next = curr;
    curr->prev = last;
    
    size_ += other.size_;
    other.size_ = 0;
    
}


template <class T>
void list<T>::reverse() {
    std::swap(sentinel_->next, sentinel_->prev);
    Node *curr = sentinel_->prev;
    while(curr != sentinel_) {
        std::swap(curr->next, curr->prev);
        curr = curr->prev;
    }
}


template <class T>
void list<T>::unique() {
    for(Node *curr{sentinel_->next}; curr->next != sentinel_; curr = curr->next) {
        if(curr->val == curr->next->val) {
            Node *prev = curr->prev;
            prev->next = curr->next;
            curr->next->prev = prev;
            delete curr;
            --size_;
            curr = prev;
        }
    }
}


template <class T>
void list<T>::sort() {
    if(size_ < 2) return;
    list<T> tmp;
    while(!empty()) {
        list<T>::iterator min = begin();
        for(auto it = begin(); it != end(); ++it) {
            if(*it < *min) min = it; 
        }
        tmp.push_back(*min);
        erase(min);
    }
    swap(tmp);
}


}


#endif