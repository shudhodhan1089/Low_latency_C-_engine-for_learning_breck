#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <limits>
#include <map>
#include <memory>
#include <memory_resource>
#include <optional>
#include <span>
#include <type_traits>
#include <unordered_map>

#include "core/memory_pool.h"
#include "core/types.h"
#include "matching/events.h"
#include "matching/level.h"
#include "matching/order.h"


namespace exchange::matching {
    struct OrderRecord {
        Order *order{nullptr};
        core::OrderStatus last_status{core::OrderStatus::NEW};

    };
    static_assert(std::is_trivially_copyable_v<OrderRecord>);

    // monotonic buffer
    // resource it is pmr resources advances of offset pointers  
    class OwnedMonotonicBuffer {
        public:
            explicit OwnedMonotonicBuffer(std::size_t bytes)
            : storage_(std::make_unique<std::byte[]>(bytes)),
                resource_(storage_.get(),bytes,std::pmr::null_memory_resource()) {}
            OwnedMonotonicBuffer(const OwnedMonotonicBuffer &) = delete;
            OwnedMonotonicBuffer &operator=(const OwnedMonotonicBuffer &) = delete;
            OwnedMonotonicBuffer(OwnedMonotonicBuffer &&) = delete;
            OwnedMonotonicBuffer &operator=(OwnedMonotonicBuffer &&) = delete;
            
            [[nodiscard]] std::pmr::memory_resource *resource() noexcept{
                return &resource_;
            }
        private:
            std::unique_ptr<std::byte[]>storage_;
            std::pmr::monotonic_buffer_resource resource_;
    };

    template <
        std::size_t OrderCapacity = 1'00'000,std::size_t LevelCapacity = 10'000,
        std::size_t EventCapacity = 262'144,std::size_t StopCapacity = 65'536>
    class OrderBook {
        using BidMap = std::pmr::map<core::Price,Level *,std::greater<core::Price>>;
        using AskMap = std::pmr::map<core::Price,Level *,std::less<core::Price>>;
        using StopMap = std::pmr::multimap<core::Price, Order *>; 
        BidMap bids_;
        AskMap asks_;
        StopMap stop_buys_;
        StopMap stop_sells_;
        
    };
}