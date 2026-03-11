#ifndef __S21_TREE__
#define __S21_TREE__

namespace s21{

template <class Key, class Val>
class Tree
    {

private:
    /* data */

public:
    class Iterator;
    class Const_iterator;
    using key_type = Key;
    using value_type = std::pair<const Key, Val>;
    using reference = value_type&;
    using const_reference = const value_type&;
    using iterator = Iterator;
    using const_iterator = Const_iterator;
    using size_type = std::size_t;
    
    Tree(/* args */);

    Tree(const Tree& other);

    Tree(Tree&& other);

    ~Tree();

    const Tree& operator=(Tree &&other);
    
    class Iterator {
        Iterator();
    }


protected:


};
    
    // Tree::Tree(/* args */)
    // {
    // }
    
    // Tree::~Tree()
    // {
    // }
    
}







#endif