#ifndef STRING_H
#define STRING_H

#include <cstring>
#include <algorithm>
#include <ostream>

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
    ~String() noexcept; // is already noexcept by default
    String(char str);
    String(const char* str);

    String(const String& rhs); // copy constructor
    String(String&& rhs) noexcept; // move constructor

    std::size_t length() const;
    char* c_str() const;

    friend std::ostream& operator<<(std::ostream& os, const String& rhs);
    friend String operator+(String& lhs, const String& rhs);
    friend bool operator==(const String& lhs, const String& rhs);   
    friend void swap(String& lhs, String& rhs) noexcept;
    
    String& operator+=(const String& rhs);
    char& operator[](std::size_t index);
    const char& operator[](std::size_t index) const;
    /* Take by value, allowing move construction and exception safety 
    (never enters the function if the copy fails) */
    String& operator=(String rhs) noexcept;
private:
   char* m_data;
   std::size_t m_length; 
public:
    iterator begin() const {return iterator(m_data); }
    iterator end() const {return iterator(m_data + m_length); }
};

#endif // STRING_H