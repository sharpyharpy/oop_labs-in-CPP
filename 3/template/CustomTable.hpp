#ifndef CUSTOMTABLE_HPP
#define CUSTOMTABLE_HPP

#include <cstddef>
#include <functional>
#include <initializer_list>
#include <limits>
#include <type_traits>
#include <utility>
#include <algorithm>
#include <iterator>
#include <new>

/**
 * @brief Forward declaration of TableIterator class template
 * @tparam T Type of elements stored in the table
 * @tparam is_const Boolean flag indicating constness of iterator
 */
template <typename T, bool is_const>
class TableIterator;

/**
 * @brief Forward declaration of CustomTable class template
 * @tparam T Type of elements stored in the table
 * @tparam Hash Hash function type for hashing elements
 */
template <typename T, typename Hash>
class CustomTable;

/**
 * @brief Structure representing a node in the hash table
 * @tparam T Type of element stored in the node
 */
template<typename T>
struct TableNode{
    /**
     * @brief Enumeration of possible states for a table node
     */
    enum State { FREE, BUSY, DELETED };
    State state = FREE; ///< Current state of the node (FREE, BUSY, or DELETED)
    T* value = nullptr; ///< Pointer to the stored value (nullptr if node is empty)
};


/**
 * @brief Bidirectional iterator for CustomTable class
 * @tparam T Type of elements stored in the table
 * @tparam is_const Boolean flag indicating constness of iterator
 */
template <typename T, bool is_const>
class TableIterator{
    public:
    /**
     * @brief Type alias for pointer to TableNode (const or non-const based on is_const)
     */
    typedef std::conditional_t<is_const, const TableNode<T>, TableNode<T>> *ptr_type;

    private:
    ptr_type begin_ptr; ///< Pointer to the beginning of the table data
    ptr_type current_ptr; ///< Pointer to the current node
    ptr_type end_ptr; ///< Pointer to the end of the table data
    
    /**
     * @brief Moves iterator forward, skipping FREE and DELETED nodes
     */
    void skip_forward(){
        while (current_ptr != end_ptr) {
            if (current_ptr->state == TableNode<T>::BUSY && current_ptr->value != nullptr) {
                break;
            }
            ++current_ptr;
        }
    }
    /**
     * @brief Moves iterator backward, skipping FREE and DELETED nodes
     */
    void skip_backward(){
        while (current_ptr != begin_ptr){
            if (current_ptr->state == TableNode<T>::BUSY && current_ptr->value != nullptr) {
                break;
            }
            --current_ptr;
        }
    }

    public:
    /**
     * @brief Standard iterator type definitions
     */
    typedef ptrdiff_t difference_type;
    typedef T value_type;
    typedef std::conditional_t<is_const, const T, T> *pointer;
    typedef std::conditional_t<is_const, const T, T> &reference;
    typedef std::bidirectional_iterator_tag iterator_category;
    
    /**
     * @brief Construct a new TableIterator object (default constructor)
     * Creates a null iterator
     */
    TableIterator() noexcept{
        begin_ptr = nullptr;
        current_ptr = nullptr;
        end_ptr = nullptr;
    }

    /**
     * @brief Construct a new TableIterator object
     * @param curr Pointer to the current node
     * @param end Pointer to the end of the table data
     */
    TableIterator(ptr_type curr, ptr_type end){
        begin_ptr = curr;
        current_ptr = curr;
        end_ptr = end;
        skip_forward();
    }
   
    /**
     * @brief Construct a new TableIterator object
     * @param begin Pointer to the beginning of the table data
     * @param curr Pointer to the current node
     * @param end Pointer to the end of the table data
     */
    TableIterator(ptr_type begin, ptr_type curr, ptr_type end){
        begin_ptr = begin;
        current_ptr = curr;
        end_ptr = end;
        skip_forward();
    }
    
    /**
     * @brief Construct a new TableIterator object from a non-const iterator (conversion constructor)
     * @tparam other_const Boolean flag of source iterator
     * @param other Source non-const iterator to convert from
     */
    template <bool other_const, typename std::enable_if<is_const && !other_const, int>::type = 0>
    TableIterator(const TableIterator<T, other_const>& other) noexcept{
        begin_ptr = other.begin_ptr;
        current_ptr = other.current_ptr;
        end_ptr = other.end_ptr;
    }
    
    /**
     * @brief Dereference operator
     * @return reference Reference to the element at the current position
     */
    reference operator*() const noexcept { return *(current_ptr->value); }
    
    /**
     * @brief Member access operator
     * @return pointer Pointer to the element at the current position
     */
    pointer operator->() const noexcept { return current_ptr->value; }

    /**
     * @brief Prefix increment operator
     * Moves iterator to the next valid element
     * @return TableIterator& Reference to the incremented iterator
     */
    TableIterator& operator ++(){
        do{
            ++current_ptr;
        } while (current_ptr != end_ptr &&
                 (current_ptr->state != TableNode<T>::BUSY || current_ptr->value == nullptr));
        return *this;
    }

    /**
     * @brief Postfix increment operator
     * Moves iterator to the next valid element
     * @return TableIterator Copy of iterator before increment
     */
    TableIterator operator ++(int){
        TableIterator temp = *this;
        ++(*this);
        return temp;
    }
   
    /**
     * @brief Prefix decrement operator
     * Moves iterator to the previous valid element
     * @return TableIterator& Reference to the decremented iterator
     */
    TableIterator& operator --(){
        if (begin_ptr == nullptr || end_ptr == nullptr){
            return *this;
        }
        if (current_ptr == end_ptr){
            if (begin_ptr == end_ptr){
                return *this;
            }
            current_ptr = end_ptr - 1;
            skip_backward();
            return *this;
        }
        if (current_ptr == begin_ptr){
            return *this;
        }
        --current_ptr;
        skip_backward();
        return *this;
    }

    /**
     * @brief Postfix decrement operator
     * Moves iterator to the previous valid element
     * @return TableIterator Copy of iterator before decrement
     */
    TableIterator operator --(int){
        TableIterator temp = *this;
        --(*this);
        return temp;
    }

    /**
     * @brief Equality comparison operator
     * @tparam other_const Boolean flag of the other iterator
     * @param other Iterator to compare with
     * @return true If iterators point to the same element
     * @return false If iterators point to different elements
     */
    template <bool other_const>
    bool operator == (const TableIterator<T, other_const>& other) const{
        return current_ptr == other.current_ptr;
    }

    /**
     * @brief Inequality comparison operator
     * @tparam other_const Boolean flag of the other iterator
     * @param other Iterator to compare with
     * @return true If iterators point to different elements
     * @return false If iterators point to the same element
     */
    template<bool other_const>
    bool operator != (const TableIterator<T, other_const>& other) const{
        return !(*this == other);
    }

    /**
     * @brief Get the underlying node pointer
     * @return ptr_type Pointer to the current table node
     */
    ptr_type base() const { return current_ptr; }
    friend class TableIterator<T, !is_const>;
    template <typename U, typename H>
    friend class CustomTable;
};

/**
 * @brief Custom hash table implementation with open addressing
 * @tparam T Type of elements stored in the table
 * @tparam Hash Hash function type for hashing elements (defaults to std::hash<T>)
 */
template <typename T, typename Hash = std::hash<T>>
class CustomTable{
    public:
    typedef T key_type;
    typedef T value_type;
    typedef Hash hasher;
    typedef bool (*key_equal)(const T&, const T&);
    typedef T& reference;
    typedef const T& const_reference;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef TableIterator<T, false> iterator;
    typedef TableIterator<T, true> const_iterator;
    typedef ptrdiff_t difference_type;
    typedef size_t size_type;

    private:
    typedef TableNode<T> node_t;
    node_t *data = nullptr;
    size_type table_size = 0;
    size_type table_capacity = 0;
    Hash hash_function_;
    key_equal eq_function;
    float max_load = 0.75f;

    /**
     * @brief Finds the appropriate index for a given key using open addressing
     * @param key Key to find index for
     * @return size_type Index where the key should be stored or found
     */
    size_type find_index(const T& key) const{
        if (table_capacity == 0) {
            return 0;
        }
        size_type hash = hash_function_(key) % table_capacity;
        size_type index = hash;
        size_type probe = 0;
        size_type first_deleted = table_capacity;
        while (data[index].state != node_t::FREE){
            if (data[index].state == node_t::BUSY){
                if (data[index].value != nullptr && eq_function(*data[index].value, key)){
                    return index;
                }
            } else {
                if (first_deleted == table_capacity){
                    first_deleted = index;
                }
            }
            probe += 1;
            index = (hash + probe) % table_capacity;
            if (probe >= table_capacity){
                break;
            }
        }
        if (first_deleted != table_capacity){
            return first_deleted;
        }
        return index;
    }
    
    /**
     * @brief Checks if the table needs rehashing based on load factor
     * @return true If load factor exceeds maximum load factor
     * @return false If load factor is within acceptable range
     */
    bool need_rehash() const{
        if (table_capacity == 0) {
            return false;
        }
        if (static_cast<float>(table_size) / table_capacity > max_load){
            return true;
        }
        return false;
    }

    public:
    /**
     * @brief Construct a new CustomTable object (default constructor)
     * Creates table with default capacity of 8 and default hash function
     */
    CustomTable(): table_capacity(8), eq_function(is_equal){
        data = new node_t[table_capacity];
    }

    /**
     * @brief Construct a new CustomTable object with specified bucket count
     * @param bucket_count Initial number of buckets (capacity)
     * @param hash Hash function object
     * @param equal Key equality function
     */
    explicit CustomTable(size_type bucket_count,
                        const Hash& hash = Hash(),
                        key_equal equal = is_equal)
        : hash_function_(hash),
          eq_function(equal) {
        table_capacity = 8;
        if (bucket_count > 0) {
            table_capacity = bucket_count;
        }
        data = new node_t[table_capacity];
    }

    /**
     * @brief Construct a new CustomTable object by copying another table
     * Copy constructor
     * @param other Table to copy from
     */
    CustomTable(const CustomTable& other)
        : table_capacity(other.table_capacity),
          hash_function_(other.hash_function_),
          eq_function(other.eq_function),
          max_load(other.max_load){
        data = new node_t[table_capacity];
        table_size = 0;
        try{
            for (size_type i = 0; i < table_capacity; ++i){
                if (other.data[i].state == node_t::BUSY && other.data[i].value != nullptr){
                    data[i].state = node_t::BUSY;
                    data[i].value = new T(*other.data[i].value);
                    ++table_size;
                }
            }
        } catch (...){
            for (size_type i = 0; i < table_capacity; ++i) {
                if (data[i].value != nullptr) {
                    delete data[i].value;
                    data[i].value = nullptr;
                }
                data[i].state = node_t::FREE;
            }
            delete[] data;
            data = nullptr;
            table_capacity = 0;
            table_size = 0;
            throw;
        }
    }

    /**
     * @brief Construct a new CustomTable object by moving from another table
     * Move constructor
     * @param other Table to move from
     */
    CustomTable(CustomTable&& other) noexcept
        : data(other.data),
          table_size(other.table_size),
          table_capacity(other.table_capacity),
          hash_function_(std::move(other.hash_function_)),
          eq_function(other.eq_function),
          max_load(other.max_load){
        other.data = nullptr;
        other.table_size = 0;
        other.table_capacity = 0;
    }

    /**
     * @brief Destroy the CustomTable object
     * Cleans up all dynamically allocated memory
     */
    ~CustomTable(){
        clear();
        delete[] data;
    }

    /**
     * @brief Copy assignment operator
     * @param other Table to copy from
     * @return CustomTable& Reference to this table
     */
    CustomTable& operator=(const CustomTable& other){
        if (this != &other) {
            CustomTable temp(other);
            swap(temp);
        }
        return *this;
    }

    /**
     * @brief Move assignment operator
     * @param other Table to move from
     * @return CustomTable& Reference to this table
     */
    CustomTable& operator=(CustomTable&& other) noexcept{
        if (this != &other) {
            clear();
            delete[] data;
            data = other.data;
            table_size = other.table_size;
            table_capacity = other.table_capacity;
            hash_function_ = std::move(other.hash_function_);
            eq_function = other.eq_function;
            max_load = other.max_load;
            other.data = nullptr;
            other.table_size = 0;
            other.table_capacity = 0;
        }
        return *this;
    }

    /**
     * @brief Get iterator to the beginning of the table
     * @return iterator Iterator pointing to the first element
     */
    iterator begin() noexcept{
        return iterator(data, data, data + table_capacity);
    }

    /**
     * @brief Get iterator to the end of the table
     * @return iterator Iterator pointing past the last element
     */
    iterator end() noexcept{
        return iterator(data, data + table_capacity, data + table_capacity);
    }

    /**
     * @brief Get const iterator to the beginning of the table
     * @return const_iterator Const iterator pointing to the first element
     */
    const_iterator begin() const noexcept{
        return const_iterator(data, data, data + table_capacity);
    }

    /**
     * @brief Get const iterator to the end of the table
     * @return const_iterator Const iterator pointing past the last element
     */
    const_iterator end() const noexcept{
        return const_iterator(data, data + table_capacity, data + table_capacity);
    }

    /**
     * @brief Get const iterator to the beginning of the table
     * @return const_iterator Const iterator pointing to the first element
     */
    const_iterator cbegin() const noexcept { return begin(); }

    /**
     * @brief Get const iterator to the end of the table
     * @return const_iterator Const iterator pointing past the last element
     */
    const_iterator cend() const noexcept { return end(); }

    /**
     * @brief Get the number of elements in the table
     * @return size_type Number of elements currently stored
     */
    size_type size() const noexcept { return table_size; }

    /**
     * @brief Get the maximum possible number of elements
     * @return size_type Maximum size the table can theoretically hold
     */
    size_type max_size() const noexcept{
        return std::numeric_limits<size_type>::max();
    }

    /**
     * @brief Check if the table is empty
     * @return true If table contains no elements
     * @return false If table contains at least one element
     */
    bool empty() const noexcept { return table_size == 0; }
    
    /**
     * @brief Swap contents with another table
     * @param other Table to swap with
     */
    void swap(CustomTable& other) noexcept{
        std::swap(data, other.data);
        std::swap(table_size, other.table_size);
        std::swap(table_capacity, other.table_capacity);
        std::swap(hash_function_, other.hash_function_);
        std::swap(eq_function, other.eq_function);
        std::swap(max_load, other.max_load);
    }
    
    /**
     * @brief Insert a value into the table
     * @param value Value to insert
     * @return iterator Iterator pointing to the inserted element
     */
    iterator insert(const value_type& value){
        if (need_rehash()){
            rehash(table_capacity * 2);
        }
        if (table_capacity == 0){
            rehash(8);
        }
        size_type hash = hash_function_(value) % table_capacity;
        size_type index = hash;
        size_type probe = 0;
        size_type first_deleted = table_capacity;
        while (data[index].state != node_t::FREE){
            if (data[index].state == node_t::DELETED){
                if (first_deleted == table_capacity){
                    first_deleted = index;
                }
            }
            probe += 1;
            if (probe >= table_capacity){
                break;
            }
            index = (hash + probe) % table_capacity;
        }
        if (data[index].state != node_t::FREE){
            if (first_deleted != table_capacity){
                index = first_deleted;
            } else {
                size_type new_size = 8;
                if (table_capacity != 0){
                    new_size = table_capacity * 2;
                }
                rehash(new_size);
                return insert(value);
            }
        } else{
            if (first_deleted != table_capacity){
                index = first_deleted;
            }
        }
        T* new_value = new T(value);
        data[index].value = new_value;
        data[index].state = node_t::BUSY;
        ++table_size;
        return iterator(data, data + index, data + table_capacity);
    }
    
    /**
     * @brief Insert a range of values into the table
     * @tparam InputIt Type of input iterator
     * @param first Iterator to the beginning of the range
     * @param last Iterator to the end of the range
     */
    template<typename InputIt>
    void insert(InputIt first, InputIt last) {
        while (first != last) {
            insert(*first);
            ++first;
        }
    }
    
    /**
     * @brief Insert values from initializer list
     * @param ilist Initializer list containing values to insert
     */
    void insert(std::initializer_list<value_type> ilist) {
        for (const auto& value : ilist) {
            insert(value);
        }
    }

    /**
     * @brief Construct and insert an element in-place
     * @tparam Args Types of arguments for element construction
     * @param args Arguments to forward to element constructor
     * @return iterator Iterator pointing to the inserted element
     */
    template<typename... Args>
    iterator emplace(Args&&... args) {
        T value(std::forward<Args>(args)...);
        return insert(value);
    }
    
    /**
     * @brief Erase element at specified position
     * @param pos Iterator to the element to erase
     * @return iterator Iterator following the erased element
     */
    iterator erase(const_iterator pos) {
        if (pos == end()) {
            return end();
        }
        size_type index = static_cast<size_type>(pos.base() - data);
        if (data[index].state == node_t::BUSY && data[index].value != nullptr) {
            delete data[index].value;
            data[index].value = nullptr;
            data[index].state = node_t::DELETED;
            --table_size;
        }
        iterator next(data, data + index, data + table_capacity);
        ++next;
        return next;
    }
    
    /**
     * @brief Erase element with specified key
     * @param key Key of element to erase
     * @return size_type Number of elements erased (0 or 1)
     */
    size_type erase(const key_type& key) {
        const_iterator it = find(key);
        if (it == end()) {
            return 0;
        }
        erase(it);
        return 1;
    }
    
    /**
     * @brief Erase range of elements [first, last)
     * @param first Iterator to the beginning of the range
     * @param last Iterator to the end of the range
     * @return iterator Iterator following the last erased element
     */
    iterator erase(const_iterator first, const_iterator last) {
        while (first != last) {
            first = erase(first);
        }
        size_type pos = static_cast<size_type>(last.base() - data);
        return iterator(data, data + pos, data + table_capacity);
    }
 
    /**
     * @brief Clear all elements from the table
     */
    void clear() noexcept {
        for (size_type i = 0; i < table_capacity; ++i) {
            if (data[i].value != nullptr) {
                delete data[i].value;
                data[i].value = nullptr;
            }
            data[i].state = node_t::FREE;
        }
        table_size = 0;
    }
 
    /**
     * @brief Find element with specified key
     * @param key Key to search for
     * @return iterator Iterator to found element, or end() if not found
     */
    iterator find(const key_type& key) {
        if (table_size == 0) {
            return end();
        }
        size_type index = find_index(key);
        if (data[index].state == node_t::BUSY && data[index].value != nullptr && eq_function(*data[index].value, key)) {
            return iterator(data, data + index, data + table_capacity);
        }
        return end();
    }
    
    /**
     * @brief Find element with specified key (const version)
     * @param key Key to search for
     * @return const_iterator Const iterator to found element, or end() if not found
     */
    const_iterator find(const key_type& key) const {
        if (table_size == 0) {
            return end();
        }
        size_type index = find_index(key);
        if (data[index].state == node_t::BUSY && data[index].value != nullptr && eq_function(*data[index].value, key)) {
            return const_iterator(data, data + index, data + table_capacity);
        }
        return end();
    }
    
    /**
     * @brief Count elements with specified key
     * @param key Key to count occurrences of
     * @return size_type Number of elements with specified key (0 or 1)
     */
    size_type count(const key_type& key) const {
        if (find(key) != end()) {
            return 1;
        }
        return 0;
    }
    
    /**
     * @brief Check if table contains element with specified key
     * @param key Key to search for
     * @return true If element with key exists in table
     * @return false If element with key does not exist in table
     */
    bool contains(const key_type& key) const {
        if (find(key) != end()) {
            return true;
        }
        return false;
    }
 
    /**
     * @brief Get the hash function object
     * @return hasher Hash function object
     */
    hasher hash_function() const {
        return hash_function_;
    }
 
    /**
     * @brief Get the key equality function
     * @return key_equal Key equality function
     */
    key_equal key_eq() const {
        return eq_function;
    }
 
    /**
     * @brief Get the current load factor
     * @return float Current load factor (size / capacity)
     */
    float load_factor() const {
        if (table_capacity == 0){
            return 0.0f;
        }
        return static_cast<float>(table_size) / table_capacity;
    }
  
    /**
     * @brief Get the maximum load factor
     * @return float Maximum allowed load factor
     */
    float max_load_factor() const{
        return max_load;
    }
 
    /**
     * @brief Set the maximum load factor
     * @param ml New maximum load factor (must be > 0)
     */
    void max_load_factor(float ml){
        if (ml > 0){
            max_load = ml;
            if (load_factor() > max_load){
                rehash(table_capacity * 2);
            }
        }
    }
    
    /**
     * @brief Rehash the table to new capacity
     * @param count New capacity for the table
     */
    void rehash(size_type count){
        size_type new_capacity = count;
        if (new_capacity < table_size / max_load) {
            new_capacity = static_cast<size_type>(table_size / max_load) + 1;
        }
        if (new_capacity < 8) {
            new_capacity = 8;
        }
        node_t* old_data = data;
        size_type old_capacity = table_capacity;
        size_type old_size = table_size;
        node_t* new_data = nullptr;
        try{
            new_data = new node_t[new_capacity];
            size_type new_size = 0;
            for (size_type i = 0; i < old_capacity; ++i){
                if (old_data[i].state == node_t::BUSY && old_data[i].value != nullptr){
                    size_type hash = hash_function_(*old_data[i].value) % new_capacity;
                    size_type index = hash;
                    size_type probe = 0;
                    size_type first_deleted = new_capacity;
                    while (new_data[index].state != node_t::FREE){
                        if (new_data[index].state == node_t::DELETED){
                            if (first_deleted == new_capacity){
                                first_deleted = index;
                            }
                        }
                        probe += 1;
                        if (probe >= new_capacity){
                            break;
                        }
                        index = (hash + probe) % new_capacity;
                    }
                    if (new_data[index].state != node_t::FREE){
                        if (first_deleted != new_capacity){
                            index = first_deleted;
                        } else{
                            delete[] new_data;
                            new_data = nullptr;
                            size_type retry_capacity = new_capacity * 2;
                            if (retry_capacity < 8) {
                                retry_capacity = 8;
                            }
                            new_capacity = retry_capacity;
                            new_data = new node_t[new_capacity];
                            i = static_cast<size_type>(-1);
                            new_size = 0;
                            continue;
                        }
                    } else{
                        if (first_deleted != new_capacity){
                            index = first_deleted;
                        }
                    }
                    new_data[index].value = old_data[i].value;
                    new_data[index].state = node_t::BUSY;
                    new_size += 1;
                }
            }
            data = new_data;
            table_capacity = new_capacity;
            table_size = new_size;
            delete[] old_data;
        } catch (...){
            if (new_data != nullptr){
                delete[] new_data;
                new_data = nullptr;
            }
            data = old_data;
            table_capacity = old_capacity;
            table_size = old_size;
            throw;
        }
    }
    
    /**
     * @brief Reserve space for specified number of elements
     * @param count Number of elements to reserve space for
     */
    void reserve(size_type count){
        if (count > table_size){
            size_type new_capacity = static_cast<size_type>(count / max_load) + 1;
            if (new_capacity > table_capacity) {
                rehash(new_capacity);
            }
        }
    }
    
    /**
     * @brief Default key equality comparison function
     * @param a First value to compare
     * @param b Second value to compare
     * @return true If values are equal
     * @return false If values are not equal
     */
    static bool is_equal(const T& a, const T& b){
        return a == b;
    }
    
    /**
     * @brief Advance iterator by specified number of positions
     * @param it Iterator to advance
     * @param n Number of positions to advance (must be positive)
     * @return iterator Advanced iterator
     */
    iterator advance(const iterator& it, difference_type n) const {
        if (n <= 0) return it;
        
        iterator result = it;
        while (n > 0 && result != end()) {
            ++result;
            --n;
        }
        return result;
    }
    
    /**
     * @brief Advance const iterator by specified number of positions
     * @param it Const iterator to advance
     * @param n Number of positions to advance (must be positive)
     * @return const_iterator Advanced const iterator
     */
    const_iterator advance(const const_iterator& it, difference_type n) const {
        if (n <= 0) return it;
        
        const_iterator result = it;
        while (n > 0 && result != end()) {
            ++result;
            --n;
        }
        return result;
    }
};

#endif