//tcp gateway,risk gateway, squencer, matching , market data, heartbeat
//normal and nice system what should you do in the code 
// in nice system all this steps happen in a one thread

//ring buffer 
//a buffer is just an allocation so that all the steps mentioned above to work simultaneously and giving output 
//producer and consumer are never blocking eachother and working together 


#pragma once

#include<array>
#include<atomic>
#include<cstddef>
#include<cstdint>
#include<type_traits>

namespace exchange::core {
    template <typename T,std::size_t N> class SPSCQueue{
        static_assert(N>1,"SPSCQueue requires at least two slots.");
        static_assert((N&(N-1U)) == 0U,"SPSCQueue capacity must be a power of two." );
        static_assert(std::is_trivially_copyable_v<T>, "SPSCQueue payloads must be trivially copyable.");
        struct alignas(128) Cursor {
            std::atomic<std::uint64_t> value{0};
        };
        public:
            bool push(const T &value) noexcept{
                const std::uint64_t tail = Tail.value.load(std::memory_order_relaxed);
                const std::uint64_t head = Head.value.load(std::memory_order_acquire);

                if((tail-head)==N)[[unlikely]]{
                    return false;
                }
                buffer_[tail & MASK] = value;
                Tail.value.store(tail+1U,std::memory_order_release);
            }
            bool pop(T &value) noexcept{
                const std::uint64_t head = Head.value.load(std::memory_order_relaxed);
                const std::uint64_t tail = Tail.value.load(std::memory_order_acquire);
                if (head == tail)[[unlikely]]{
                    return false;
                }
                value = buffer_[head & MASK];
                Tail.value.store(head+1U,std::memory_order_release);
                return true;
            }
            [[nodiscard]] bool empty() const noexcept{
                return Head.value.load(std::memory_order_acquire) ==
                Tail.value.load(std::memory_order_acquire);
            }

        private:
            static constexpr std::size_t MASK = N - 1U;
            std::array<T, N> buffer_{};
            
            Cursor Head{};
            Cursor Tail{};
    };
}