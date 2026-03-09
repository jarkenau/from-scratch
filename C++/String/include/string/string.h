#ifndef STRING_H
#define STRING_H

#include <cstddef>
#include <algorithm>
#include <iosfwd>

/**
 * @brief String class implementation which tries to mimic std::string.
 * 
 * Does not use the STL except for std::copy_n and std::equal.
 */
class String {
public:
    class iterator {
        public:
            iterator(char* ptr) : m_ptr(ptr){};
            bool operator !=(const iterator& other) const { return m_ptr != other.m_ptr;}
            iterator operator++(){ ++m_ptr; return *this;}
            const char& operator*() const {return *m_ptr;}
        private:
            char* m_ptr;
    };
    String();
    ~String(); // is noexcept by default, rule of three
    String(char str);
    /* supports nullptr argument, returns empty string */
    String(const char* str);

    String(const String& rhs); // copy constructor, rule of three
    String(String&& rhs) noexcept; // move constructor, rule of five

    std::size_t length() const;
    const char* c_str() const noexcept;

    friend String operator+(String& lhs, const String& rhs);
    friend bool operator==(const String& lhs, const String& rhs);   
    friend void swap(String& lhs, String& rhs) noexcept;
    
    String& operator+=(const String& rhs);
    char& operator[](std::size_t index); // must return a reference as it can be put on the left side 
    const char& operator[](std::size_t index) const;
    /* Take by value, allowing move construction and exception safety 
    (never enters the function if the copy fails) */
    String& operator=(String rhs) noexcept; // rule of three, rule of five is automatically handled
private:
   char* m_data;
   std::size_t m_length; 
public:
    iterator begin() const {return iterator(m_data); }
    iterator end() const {return iterator(m_data + m_length); }
};

std::ostream& operator<<(std::ostream& os, const String& rhs);

#endif // STRING_H