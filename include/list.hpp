#ifndef LIST_HPP
#define LIST_HPP

#include <iostream>  // cout, endl
#include <cmath>
#include <cassert>   // assert()
#include <cstddef>   // std::ptrdiff_t
#include <iterator>  // bidirectional_iterator_tag

namespace sc {  // linear sequence. Better name: sequence container (same as
                // STL).
/*!
 * A class representing a biderectional iterator defined over a linked list.
 *
 * \note
 * This iterator only works for traversing elements inside the same list.
 *
 * This class is incomplete and it is provided "as is".
 *
 * \date May, 2nd 2017.
 * \author Selan R. dos Santos
 */

template <typename T>
class list {
private:
  //=== the data node.
  struct Node {
    T data;  // Tipo de informação a ser armazenada no container.
    Node* next;
    Node* prev;

    Node(const T& d = T{}, Node* n = nullptr, Node* p = nullptr)
        : data{ d }, next{ n }, prev{ p } { /* empty */ }
  };

  //=== The iterator classes.
public:
  class const_iterator : public std::bidirectional_iterator_tag {
    //=== Some aliases to help writing a clearer code.
  public:
    using value_type = T;              //!< The type of the value stored in the list.
    using pointer = T*;                //!< Pointer to the value.
    using reference = T&;              //!< reference to the value.
    using const_reference = const T&;  //!< const reference to the value.
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

  private:
    Node* m_ptr;  //!< The raw pointer.

  public:
    const_iterator(Node* ptr = nullptr) {  m_ptr = ptr; }
    ~const_iterator() = default;
    const_iterator(const const_iterator&) = default;
    const_iterator& operator=(const const_iterator&) = default;
    reference operator*() { return m_ptr->data; }
    const_reference operator*() const { return m_ptr->data; }
    const_iterator operator++() { 
      m_ptr = m_ptr->next;
      return *this; 
    }
    const_iterator operator++(int){ 
      auto temp = *this;
      m_ptr = m_ptr->next;
      return temp; 
    }
    const_iterator operator--(){ 
      m_ptr = m_ptr->prev;
      return *this; 
    }
    const_iterator operator--(int){ 
      auto temp = *this;
      m_ptr = m_ptr->prev;
      return temp; 
    } 
    bool operator==(const const_iterator& rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const const_iterator& rhs) const { return m_ptr != rhs.m_ptr; }

    //=== Other methods that you might want to implement.
    /// it += 3; // Go back  3 positions within the container.
    const_iterator operator+=(difference_type step) { 
      for(difference_type i = 0;i<step; i++){
        m_ptr=m_ptr->next;
      }
    }
    /// it -= 3; // Go back  3 positions within the container.
    const_iterator operator-=(difference_type step) { 
      for(difference_type i = 0;i<step; i++){
        m_ptr=m_ptr->prev;
      }
    } 
    friend const_iterator operator+(int n, const_iterator It) {
      int count=0;
      while(count<n){
        It++;
        count++;
      }
      return count;
    }
    friend const_iterator operator+(const_iterator It, int n) {
      int count=0;
      while(count<n){
        It++;
        count++;
      }
      return It;
    }
    const_iterator operator-(int n) const {
      auto temp = *this;
      int count=0;
      while(count<n){
        temp--;
        count++;
      }
      return temp;
    }
    difference_type operator-(const const_iterator& rhs) const { 
      auto temp=*this;
      difference_type cont=0;
      while(temp.m_ptr!=m_head){
        if(temp==rhs){
          return cont;
        }
        temp--;
        cont++;
      }
      if(temp.m_ptr==m_head){
        temp = *this;
        while(temp.m_ptr!=m_tail){
          if(temp==rhs){
          return cont;
        }
        temp++;
        cont++;
        }
      }
      return cont;
    }
    // We need friendship so the list<T> class may access the m_ptr field.
    friend class list<T>;

    friend std::ostream& operator<<(std::ostream& os_, const const_iterator& s_) {
      os_ << "[@" << s_.m_ptr << ", val = " << s_.m_ptr->data << "]";
      return os_;
    }
  };

  class iterator : public std::bidirectional_iterator_tag {
    //=== Some aliases to help writing a clearer code.
  public:
    using value_type = T;              //!< The type of the value stored in the list.
    using pointer = T*;                //!< Pointer to the value.
    using reference = T&;              //!< reference to the value.
    using const_reference = const T&;  //!< const reference to the value.
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

  private:
    Node* m_ptr;  //!< The raw pointer.

  public:
    iterator(Node* ptr = nullptr) { m_ptr = ptr; }
    ~iterator() = default;
    iterator(const iterator&) = default;
    iterator& operator=(const iterator&) = default;
    reference operator*() { return m_ptr->data; }
    const_reference operator*() const { return m_ptr->data; }
    iterator operator++() { 
      m_ptr = m_ptr->next;
      return *this; 
    }
    iterator operator++(int){ 
      auto temp = *this;
      m_ptr = m_ptr->next;
      return temp; 
    }
    iterator operator--(){ 
      m_ptr = m_ptr->prev;
      return *this; 
    }
    iterator operator--(int){ 
      auto temp = *this;
      m_ptr = m_ptr->prev;
      return temp; 
    } 
    bool operator==(const iterator& rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const iterator& rhs) const { return m_ptr != rhs.m_ptr; }

    //=== Other methods that you might want to implement.
    /// it += 3; // Go back  3 positions within the container.
    iterator operator+=(difference_type step) { 
      for(difference_type i = 0;i<step; i++){
        m_ptr=m_ptr->next;
      }
      return *this;
    }
    /// it -= 3; // Go back  3 positions within the container.
    iterator operator-=(difference_type step){ 
      for(difference_type i = 0;i<step; i++){
        m_ptr=m_ptr->prev;
      }
      return *this;
    } 
    friend iterator operator+(int n, iterator It) {
      int count=0;
      while(count<n){
        It++;
        count++;
      }
      return It;
    }
    friend iterator operator+(iterator It, int n) {
      int count=0;
      while(count<n){
        It++;
        count++;
      }
      return It;
    }
    iterator operator-(int n) const {
      int count=0;
      auto temp = *this;
      while(count<n){
        temp--;
        count++;
      }
      return temp;
    }
    difference_type operator-(const iterator& rhs) const { 
      auto temp=*this;
      difference_type cont=0;
      while(temp.m_ptr!=m_head){
        if(temp==rhs){
          return cont;
        }
        temp--;
        cont++;
      }
      if(temp.m_ptr==m_head){
        temp = *this;
        while(temp.m_ptr!=m_tail){
          if(temp==rhs){
          return cont;
        }
        temp++;
        cont++;
        }
      }
      return cont;
    }

    // We need friendship so the list<T> class may access the m_ptr field.
    friend class list<T>;

    friend std::ostream& operator<<(std::ostream& os_, const iterator& s_) {
      os_ << "[@" << s_.m_ptr << ", val = " << s_.m_ptr->data << "]";
      return os_;
    }
  };

  //=== Private members.
private:
  size_t m_len;  // comprimento da lista.
  Node* m_head;  // nó cabeça.
  Node* m_tail;  // nó calda.

public:
  //=== Public interface

  //=== [I] Special members
  list() {
    m_len=0;
    m_head = new Node;
    m_tail = new Node;
    m_head->next = m_tail;
    m_head->prev = nullptr;
    m_tail->next = nullptr;
    m_tail->prev = m_head;
    /*  Head & tail nodes.
     *     +---+    +---+
     *     |   |--->|   |--+
     *     | H |    | T |  |
     *  +--|   |<---|   |  |
     *  |  +---+    +---+  |
     *  |                  |
     * ===                ===
     *  =                  =
     */
  }

  explicit list(size_t count) { 
    m_len=count;
    m_head = new Node;
    m_tail = new Node;
    m_head->next = m_tail;
    m_head->prev = nullptr;
    m_tail->next = nullptr;
    m_tail->prev = m_head;
    iterator passar{m_head};
    for(int i=0;i<count; i++){
      Node* temp = new Node{};
      temp->prev = passar.m_ptr;
      passar.m_ptr->next = temp;
      temp->next = m_tail;
      m_tail->prev = temp;
      passar++;
    }
  }
  template <typename InputIt>
  list(InputIt first, InputIt last) { 
    m_len=0;
    m_head = new Node;
    m_tail = new Node;
    m_head->next = m_tail;
    m_head->prev = nullptr;
    m_tail->next = nullptr;
    m_tail->prev = m_head;
    while(first!=last){
      push_back(*first);
      first++;
    }
  }
  list(const list& clone_){
    m_len=0;
    m_head = new Node;
    m_tail = new Node;
    m_head->next = m_tail;
    m_head->prev = nullptr;
    m_tail->next = nullptr;
    m_tail->prev = m_head;
    iterator cloneit{clone_.m_head};
    cloneit++;
    for(size_t i=0;i<clone_.m_len; i++){
      push_back(*cloneit);
      cloneit++;
    }
  }
  list(std::initializer_list<T> ilist_) {
    m_len=0;
    m_head = new Node;
    m_tail = new Node;
    m_head->next = m_tail;
    m_head->prev = nullptr;
    m_tail->next = nullptr;
    m_tail->prev = m_head;
    auto ilistIt = ilist_.begin();
    while(ilistIt != ilist_.end()){
      push_back(*ilistIt);
      ilistIt++;
    }
  }
  ~list() {
    int temp_size = m_len;
    for(int i=0;i<temp_size;i++)
    {
      pop_back();
    }
    delete m_head;
    delete m_tail;
  }
  list& operator=(const list& rhs) { 
    erase(begin(), end());
    for(auto t : rhs)
    {
      push_back(t);
    }
    return *this;
  }
  list& operator=(std::initializer_list<T> ilist_) {
    erase(begin(), end());
    for(auto t : ilist_){
      push_back(t);
    }
    return *this;
  }
  //=== [II] ITERATORS
  ///@brief returns an iterator pointing to the first element of the list [first, last)
  iterator begin() { return iterator{m_head->next}; }
  iterator begin() const { return iterator{m_head->next}; }
  /// @brief returns a constant iterator pointing to the first element of the list 
  const_iterator cbegin() const {  return const_iterator{m_head->next}; }
  /// @brief returns an iterator pointing to the end of the list [first, last)
  iterator end() { return iterator{m_tail}; }
  iterator end() const { return iterator{m_tail}; }
  /// @brief returns a constant iterator pointing to the end of the list [first, last)
  const_iterator cend() const { return const_iterator{m_tail}; }
  //=== [III] Capacity/Status
  
  /// @brief checks if the list is empty
  /// @return true if the list is empty, false otherwise
  [[nodiscard]] bool empty() const { return m_len==0; }
  
  /// @brief returns the size of the list
  [[nodiscard]] size_t size() const { return m_len; }

  //=== [IV] Modifiers


  /// @brief erases all elements of the list
  void clear() { 
    size_t tempsize=m_len;
    for(int i=0;i<tempsize;i++){
      pop_back();
    }
  }
  /// @brief returns the element in the front of the list (the first element)
  T front() { return m_head->next->data; }
  T front() const { return m_head->next->data; }
  /// @brief returns the element in the back of the list (the last element)
  T back() { return m_tail->prev->data; }
  T back() const { return m_tail->prev->data; }
  /// @brief inserts the element in the front of the list
  /// @param value_ the value to be added
  void push_front(const T& value_) 
  {
    Node* a = new Node(value_);
    if(m_len == 0)
    {
        m_head->next = a;
        a->prev = m_head;
        a->next = m_tail;
        m_tail->prev = a;
    }
    else
    {
      iterator passar(m_head);
      passar++;
      passar.m_ptr->prev = a;
      a->next = passar.m_ptr;
      a->prev = m_head;
      m_head->next = a;
    }
    m_len++;
  }
  /// @brief inserts the element in the back of the list
  /// @param value_ the value to be added
  void push_back(const T& value_) 
  { 
      Node* a = new Node(value_);
      if(m_len == 0)
      {
        m_head->next = a;
        a->prev = m_head;
        a->next = m_tail;
        m_tail->prev = a;
      }
      else
      {
        iterator passar(m_tail);
        passar--;
        passar.m_ptr->next = a;
        a->prev = passar.m_ptr;
        a->next = m_tail;
        m_tail->prev = a;
      }
      m_len++;
  }
  /// @brief erases the element in the front of the list 
  void pop_front() 
  {
    if(m_len == 0){return;}
    else if(m_len == 1)
    {
      iterator passar(m_head);
      passar++;
      delete passar.m_ptr;
      m_head->next = m_tail;
      m_tail->prev = m_head;
    }
    else
    {
      iterator passar(m_head);
      passar++;
      passar++;
      delete passar.m_ptr->prev;
      passar.m_ptr->prev = m_head;
      m_head->next = passar.m_ptr;
    }
    m_len--;
  }
  /// @brief erases the element in the back of the list
  void pop_back() 
  {
    if(m_len == 0){return;}
    else if(m_len == 1)
    {
      iterator passar(m_head);
      passar++;
      delete passar.m_ptr;
      m_head->next = m_tail;
      m_tail->prev = m_head;
    }
    else
    {
      iterator passar(m_tail);
      passar--;
      passar--;
      delete passar.m_ptr->next;
      passar.m_ptr->next = m_tail;
      m_tail->prev = passar.m_ptr;
    }
    m_len--;    
  }

  //=== [IV-a] MODIFIERS W/ ITERATORS
  
  /// @brief replaces all elements in the list with the defined range
  /// @param first_ the iterator pointing to the beginning of the list
  /// @param last_ the iterator pointing to the end of the list
  template <class InItr>
  void assign(InItr first_, InItr last_) { 
    clear();
    while(first_ != last_){
      push_back(*first_++);
    }
  }
  /// @brief replaces all elements of the list with the initializer list
  /// @param ilist_ the initializer list
  void assign(std::initializer_list<T> ilist_) {
    clear();
    auto first_ = ilist_.begin();
    auto last_ = ilist_.end();
    while(first_ != last_){
      push_back(*first_++);
    }
  }

  /*!
   *  Inserts a new value in the list before the iterator 'it'
   *  and returns an iterator to the new node.
   *
   *  \param pos_ An iterator to the position before which we want to insert the
   * new data. \param value_ The value we want to insert in the list. \return An
   * iterator to the new element in the list.
   */
  iterator insert(iterator pos_, const T& value_) 
  {
    Node* novo = new Node(value_);
    
    iterator anterior{pos_.m_ptr->prev};
    
    anterior.m_ptr->next = novo;
    novo->prev = anterior.m_ptr;
    novo->next = pos_.m_ptr;
    pos_.m_ptr->prev = novo;
    m_len++;
    
  return iterator{novo};
     
  }
  /*!
   *  Inserts a range into the list before the iterator 'it'
   *  and returns an iterator to the beginning of the new elements.
   *
   *  \param pos_ An iterator to the position before which we want to insert the
   * new data. \param first_ The beginning of the range we want to insert in the list. \param last_ The
   * end of the range we want to insert in the list \return An
   * iterator to the new element in the list.
   */
  template <typename InItr>
  iterator insert(iterator pos_, InItr first_, InItr last_) { 
    bool count=0;
    iterator retornar;
    while(first_!=last_){
      if(pos_.m_ptr->next == m_tail){
        push_back(*first_++);
        retornar = end()-1;
      }
      else{
        retornar = insert(pos_, *first_++);
      }
    }
    return retornar;
  }
  /*!
   *  Inserts an initializer list in the list before the iterator 'it'
   *  and returns an iterator to the new node.
   *
   *  \param cpos_ An iterator to the position before which we want to insert the
   * new data. \param ilist_ Initializer list we want to insert in the list. \return An
   * iterator to the new element in the list.
   */
  iterator insert(iterator cpos_, std::initializer_list<T> ilist_)
  {
    return insert(cpos_, ilist_.begin(), ilist_.end());
  }

  /*!
   *  Erases the node pointed by 'it_' and returns an iterator
   *  to the node just past the deleted node.
   *
   *  \param it_ The node we wish to delete.
   *  \return An iterator to the node following the deleted node.
   */
  iterator erase(iterator it_) 
  {
    iterator proximo{it_.m_ptr->next};
    it_.m_ptr->prev->next = proximo.m_ptr;
    proximo.m_ptr->prev = it_.m_ptr->prev;
    delete it_.m_ptr;
    m_len--;
    return proximo; 
  }
  /// \brief Erases the items from [start; end) and returns an iterator just past the deleted
  iterator erase(iterator start, iterator end) { 

    iterator antes{start.m_ptr->prev};
    iterator depois{end.m_ptr};
    
    auto copia = start;
    while(copia.m_ptr != end.m_ptr){
        iterator guarda{copia.m_ptr->next};
        delete copia.m_ptr;
        copia = guarda;
        m_len--;
    }
    
    antes.m_ptr->next = depois.m_ptr;
    depois.m_ptr->prev = antes.m_ptr;

    return end; 
  }
  /// @brief searches for the given element in the list
  /// @param value_ the element to be searched for
  /// @return returns a constant iterator pointing to the first ocurrence of the element. if the element is not on the list returns .end()
  const_iterator find(const T& value_) const {  
    const_iterator passar = cbegin();
    while(passar!=cend()){
      if(*passar==value_){
        return passar;
      }
    }
    return passar;
  }
  /// @brief searches for the given element in the list
  /// @param value_ the element to be searched for
  /// @return returns an iterator pointing to the first ocurrence of the element. if the element is not on the list returns .end()
  iterator find(const T& value_) { 
    iterator passar = begin();
    while(passar!=end()){
      if(*passar==value_){
        return passar;
      }
    }
    return passar;
  }

  //=== [V] UTILITY METHODS
  /// @brief This method merges the two lists into one: the list invoking the action and the list passed
  /// @note The method only works if the two lists are sorted.
  /// @note all elements are removed from the passed list
  /// @param other The list to be merged with 
  void merge(list& other) 
  {
    iterator It1=begin();
    iterator It2 = other.begin();
    while(It1 != end() and It2 != other.end()){
      if(*It2<*It1)
      {
        iterator It2next{It2.m_ptr->next};
        move_node(It1.m_ptr->prev, It2.m_ptr);
        It2=It2next;
        m_len++;
        other.m_len--;
      }
      else
      {
        It1++;
      }
    }
    if(It1 == end()){
      while(It2!=other.end()){
        iterator It2next = It2+1;
        move_node(It1.m_ptr->prev, It2.m_ptr);
        It2=It2next;
        m_len++;
        other.m_len--;
      }
    }
  }
  private:
  /// @brief The internal implementation of the sort 
  iterator hatemerge(iterator left, iterator fin, size_t size__)
  {
    iterator direita{left+(size__/2)};
    size_t righthand = size__%2==0 ? size__/2 : size__/2+1; // size__ - size__/2
    //std::cout << "[" << *left << "], " << "[" << *direita << "]\n";
    if(size__ <=1 ){return left;}
    if(size__ > 2)
    {
      left = hatemerge(left, direita, size__/2); 
      direita = hatemerge(direita, fin, righthand);
    }

    Node* esquerda = left.m_ptr;
    Node* right = direita.m_ptr;
    Node* last = fin.m_ptr;

    int countesq{};
    int countdir{};

    Node* backup = left.m_ptr->prev;
    Node* guardacomplexa;

    while( countesq != (size__/2) && countdir != righthand )
    {
      if(right->data < esquerda->data)
      {
        Node* proximo = right->next;

        right->prev->next = right->next;
        right->next->prev = right->prev;

        right->prev = esquerda->prev;
        esquerda->prev->next = right;
        right->next = esquerda;
        esquerda->prev = right;
        

        right = proximo;
        countdir++;
      }
      else 
      {
        guardacomplexa = esquerda;
        esquerda = esquerda->next;
        countesq++;
      }
    }
    if( countdir < (size__ - (size__/2)) )
    {
        guardacomplexa->next = right;
        right->prev = guardacomplexa;      
    }

    return iterator{backup->next};
  }

  /// @brief moves node 2 into what's after node 1
  void move_node(Node* node1, Node* node2){
    Node* prev2 = node2->prev;
    Node* next2 = node2->next;
    node2->prev->next=next2;
    node2->next->prev=prev2;
    node2->prev=node1;
    node2->next = node1->next;
    node1->next->prev=node2;
    node1->next = node2;

  }
  public:

  ///@brief This method sorts the elements of the container in ascending order
  void sort()
  {
    hatemerge(begin(), end(), size());
  }

  /// @brief This method inserts all elements of the other list into the main list just befores the pos iterator.
  /// @note using the list that calls splice on itself leads to undefined behavior
  /// @param pos the iterator to position you want to insert the spliced list
  /// @param other the list to be spliced together
  void splice(const_iterator pos, list& other)
  {
    if(other.size() == 0){ return; }
    iterator begin2 = other.begin();
    iterator end2 = other.end();
    end2--;
  
    // [ ], [1], []
    //      ||
    m_len += other.size();

    other.m_head->next = other.m_tail;
    other.m_tail->prev = other.m_head;
    other.m_len = 0;

    begin2.m_ptr->prev = pos.m_ptr->prev;
    begin2.m_ptr->prev->next = begin2.m_ptr;

    end2.m_ptr->next = pos.m_ptr;
    pos.m_ptr->prev = end2.m_ptr;


  }

  /// @brief Reverses the list;
  void reverse()
  {
    if(m_len <= 1){ return; }
    
    Node* a = m_head;
    
    while(a != nullptr)
    {
      std::swap(a->next, a->prev);
      a = a->prev;
    }
    std::swap(m_head, m_tail);
  }
  /// @brief Removes all consecutive duplicate elements from the list. Only the first element in each group of equal elements is left.
  /// @note only works if the data type has the operator == for comparisons
  void unique(){
    if(m_len < 2){
      return;
    }
    else{
      T previous = m_head->next->data;
      size_t length = m_len;
      iterator It = begin();
      It++;
      for(int i=1;i<length; i++){
        if(*It==previous){
          previous = *It;
          It = erase(It);
          continue;
        }
        previous = *It;
        It++;
      }
    }
  }
  
  friend std::ostream& operator<<(std::ostream& os_, const list& lista_print){
      os_ << "[ ";
      int i=0;
      for(auto t : lista_print){
        if(i!=lista_print.size()-1){
          os_ << t << " - ";
        }
        else{
          os_ << t << " ]";
        }
        i++; 
      }
      return os_;
    }
};

//=== [VI] OPETARORS

/// @brief Checks whether the content of two lists is the same.
/// @tparam T Type of data in a list.
/// @param l1_ First list to be compared.
/// @param l2_ Second list to compare with.
/// @return A boolean value that is true if and only with the lists are equal.
template <typename T>
inline bool operator==(const sc::list<T>& l1_, const sc::list<T>& l2_) {
  if (l1_.size() != l2_.size()){return false;}
  auto a = l1_.cbegin();
  auto b = l2_.cbegin();
  while (a != l1_.cend())
  {
    if(!(*a == *b)){return false;}
    a++;
    b++;  
  }
  return true;
}

/// @brief Checks whether the content of two lists is not the same.
/// @tparam T Type of data in a list.
/// @param l1_ First list to be compared.
/// @param l2_ Second list to compare with.
/// @return A boolean value that is true if and only with the lists are different.
template <typename T>
inline bool operator!=(const sc::list<T>& l1_, const sc::list<T>& l2_) 
{
  return !(l1_==l2_);
}
}  // namespace sc
#endif
