#include <array>
#include <cstddef>
#include <iostream>
#include <algorithm>

template <typename T, std::size_t N>
class RingBuffer
{
public:
    RingBuffer() : count_(0), head_(0), tail_(0)
    {
    }

    constexpr void push(const T &value)
    {
        buffer_[head_] = value;
        head_ = (head_ + 1) % N;
        if (count_ < N)
        {
            ++count_;
        }
        else
        {
            tail_ = (tail_ + 1) % N;
        }
    }

    constexpr void push(T&& value)
    {
        buffer_[head_] = value;
        head_ = (head_ + 1) % N;
        if (count_ < N)
        {
            ++count_;
        }
        else
        {
            tail_ = (tail_ + 1) % N;
        }
    }

    constexpr const T &back() const
    {
        return buffer_[(head_ + N - 1) % N];
    }

    constexpr const T &front()
    {
        return buffer_[tail_];
    }

    constexpr std::size_t size() const
    {
        return count_;
    }

    constexpr bool empty() const
    {
        return count_ == 0;
    }

    constexpr bool full() const
    {
        return count_ == N;
    }

    constexpr std::size_t capacity() const
    {
        return N;
    }

    constexpr T pop()
    {
        T value = buffer_[tail_];
        tail_ = (tail_ + 1) % N;
        --count_;
        return value;
    }

    class const_iterator
    {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T *;
        using reference = const T &;

        const_iterator(const RingBuffer *rb, size_t index, size_t iterated) : rb(rb), index(index), iterated(iterated) {}

        reference operator*() const { return rb->buffer_[index]; }
        pointer operator->() const { return &rb->buffer_[index]; }

        const_iterator &operator++()
        {
            index = (index + 1) % N;
            ++iterated;
            return *this;
        }

        const_iterator &operator--()
        {
            index = (index + N - 1) % N;
            --iterated;
            return *this;
        }

        bool operator==(const const_iterator &other) const
        {
            return iterated == other.iterated;
        }

        bool operator!=(const const_iterator &other) const
        {
            return !(*this == other);
        }

    private:
        const RingBuffer *rb;
        size_t index;
        size_t iterated;
    };

    const_iterator cbegin() const { return const_iterator(this, tail_, 0); }
    const_iterator cend() const { return const_iterator(this, tail_, count_); }

    const_iterator begin() const { return cbegin(); }
    const_iterator end() const { return cend(); }

    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }
    const_reverse_iterator crend() const { return const_reverse_iterator(cbegin()); }

    const_reverse_iterator rbegin() const { return const_reverse_iterator(cend()); }
    const_reverse_iterator rend() const { return const_reverse_iterator(cbegin()); }

private:
    std::array<T, N> buffer_;
    size_t count_;
    size_t head_;
    size_t tail_;
};

int main()
{
    RingBuffer<const char *, 5> rb;
    rb.push("a");
    rb.push("b");
    rb.push("c");
    rb.push("d");
    rb.push("e");
    rb.push("f");
    rb.push("g");
    std::cout << "Ring buffer capacity: " << static_cast<int>(rb.capacity()) << "\n";
    std::cout << "Ring buffer size: " << static_cast<int>(rb.size()) << "\n";
    std::cout << "Oldest element: " << rb.back() << "\n";
    std::cout << "Newest element: " << rb.front() << "\n";
    std::cout << "Forward print:\n";
    std::for_each(rb.cbegin(), rb.cend(), [](const char *x)
                  { std::cout << x << " "; });
    std::cout << std::endl;

    std::cout << "Backward print:\n";
    std::for_each(rb.crbegin(), rb.crend(), [](const char *x)
                  { std::cout << x << " "; });
    std::cout << std::endl;
    return 0;
}