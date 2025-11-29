#ifndef CUTILS_BUFFER
#define CUTILS_BUFFER
#include <stdlib.h> // for malloc()
#include <string.h> // for memcpy()
#include <iostream>

// For creating buffers from other types
#include <string>
#include <vector>

/// @brief A dynamically sized buffer of arbitrary binary data
class Buffer
{
private:
    unsigned char* _data = nullptr;
    size_t _size = 0;
    size_t _datasize = 0;
    size_t upper_1_5power(size_t n)
    {
        float g = 1;
        while (g < n)
        {
            if(g > (float)(~(0UL))) { return ~0UL;}
            g *= 1.5F;
        }
        return (size_t)g;
    }
    void scale_lin(size_t t)
    {
        if(t > _size)
        {
            unsigned char* new_buffer = (unsigned char* )malloc(t);
            if (new_buffer == nullptr)
            {
                // TODO fail
            }
            memcpy(new_buffer, _data, _datasize);
            // Swap the pointers
            // save old pointer in temp
            // set _data to new pointer
            // free old buffer
            unsigned char* temp = _data;
            _data = new_buffer;
            free(temp);
            _size = t;
        }
        _datasize = t;
    }
    void scale_exp(size_t t)
    {
        size_t bsize = upper_1_5power(t);
        if(t > _size)
        {
            unsigned char* new_buffer = (unsigned char* )malloc(bsize);
            if (new_buffer == nullptr)
            {
                // TODO fail
            }
            memcpy(new_buffer, _data, _datasize);
            // Swap the pointers
            // save old pointer in temp
            // set _data to new pointer
            // free old buffer
            unsigned char* temp = _data;
            _data = new_buffer;
            free(temp);
            _size = bsize;
        }
        _datasize = t;
    }
public:
    const float growth_factor = 1.5F;

    // Utility constructors
    Buffer()
    {
        _size = 0;
        _datasize = 0;
        _data = nullptr;
    }
    Buffer(Buffer &obj)
    {
        scale_exp(obj._size);
        memcpy(_data, obj._data, obj._size);
    }
    Buffer(std::string _S)
    {
        scale_exp(_S.size());
        memcpy(_data, _S.data(), _S.size());
    }
    Buffer(std::vector<unsigned char> _S)
    {
        scale_exp(_S.size());
        memcpy(_data, _S.data(), _S.size());
    }
    Buffer(std::vector<char> _S)
    {
        scale_exp(_S.size());
        memcpy(_data, _S.data(), _S.size());
    }
    Buffer(char* _S)
    {
        size_t len = strlen(_S);
        scale_exp(len);
        memcpy(_data, _S, len);
    }

    ~Buffer()
    {
        if(_data != nullptr)
        {
            free(_data);
        }
    }




    void reserve(size_t n)
    {
        if(n > _size)
        {
            unsigned char* new_buffer = (unsigned char* )malloc(n);
            if (new_buffer == nullptr)
            {
                // TODO fail
            }
            memcpy(new_buffer, _data, _datasize);
            // Swap the pointers
            // save old pointer in temp
            // set _data to new pointer
            // free old buffer
            unsigned char* temp = _data;
            _data = new_buffer;
            free(temp);
            _size = n;
        }
    }
    /// @brief Expands the buffers contents and fills new space with null bytes
    /// @param s the target size, if its less than current size this function has no effect
    void expand_content(size_t s)
    {
        if(_datasize > s)
        {
            return;
        }
        size_t odata_size = _datasize;
        scale_exp(s);
        memset(&_data[_datasize], 0, _datasize-odata_size);
    }
    void shrink_content(size_t s)
    {
        if(_datasize < s || s < 0)
        {
            return;
        }

            unsigned char* new_buffer = (unsigned char* )malloc(s);
            if (new_buffer == nullptr)
            {
                // TODO fail
            }
            memcpy(new_buffer, _data, s);
            // Swap the pointers
            // save old pointer in temp
            // set _data to new pointer
            // free old buffer
            unsigned char* temp = _data;
            _data = new_buffer;
            free(temp);
            _datasize = s;
            _size = s;




    }
    Buffer &operator=(const Buffer &b)
    {
        reserve(b._datasize);
        memcpy(_data, b._data, b._datasize);
    }

    unsigned char& operator[](size_t idx)
    {
        return _data[idx];
    }



    void operator+=(unsigned char c)
    {
        scale_exp(_datasize+1);
        _data[_datasize-1] = c;
    }

    void operator+=(Buffer& obj)
    {
        unsigned char* insert = &_data[_datasize];
        scale_exp(_datasize+obj._datasize);
        memcpy(insert, obj._data, obj._datasize);
    }

    void operator+=(std::string s)
    {
        unsigned char* insert = &_data[_datasize];
        scale_exp(_datasize+s.length());
        memcpy(insert, s.c_str(), s.length());
    }



    void append(unsigned char* b, size_t n)
    {
        unsigned char* insert = &_data[_datasize];
        scale_exp(_datasize+n);
        memcpy(insert, b, n);
    }


    /// @brief Returns size of buffers contents. \n
    /// Not to be confused with memory_size() which returns the amount of memory allocated for the buffer
    /// @return size of buffers contents
    size_t size()
    {
        return _datasize;
    }

    /// @brief Returns amount of memory allocated by the buffer. \n
    /// Not to be confused with size() which returns the size of the buffers contents.
    /// @return amount of allocated memory
    size_t memory_size()
    {
        return _size;
    }



    /// @brief Returns pointer to internal data
    /// @return pointer to internal data
    unsigned char* data()
    {
        return _data;
    }
};
#endif