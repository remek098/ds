#pragma once

#pragma once

#include "common.h"

#include <type_traits>

namespace ds::id {
using id_t = u32;

namespace detail {
// index part gives us the index of the entity in lookup array.
// generation part is used to distinguish entities created at the same index slot

constexpr u32 generation_bits{ 10 };
constexpr u32 index_bits{ sizeof(id_t) * 8 - generation_bits };

// mask to be able to retrieve information
constexpr id_t generation_mask{ (id_t{ 1 } << generation_bits) - 1 };
constexpr id_t index_mask{ (id_t{ 1 } << index_bits) - 1 };
} // namespace detail

constexpr id_t invalid_id{ id_t(-1) };
constexpr u32  minimum_deleted_elements{ 1024 };

using generation_t =
    std::conditional_t<detail::generation_bits <= 16, std::conditional_t<detail::generation_bits <= 8, u8, u16>, u32>;
static_assert(sizeof(generation_t) * 8 >= detail::generation_bits,
              "detail::generation_bits exceeds the bit capacity of the chosen generation type!");
static_assert((sizeof(id_t) - sizeof(generation_t)) > 0,
              "The id::generation_t type is too large! It leaves 0 bytes for the entity index "
              "inside the id.");

constexpr bool
is_valid(id_t id) {
    return id != invalid_id;
}

constexpr id_t
index(id_t id) {
    id_t index{ id & detail::index_mask };
    ASSERT_MSG(index != detail::index_mask,
               "id::index(id): Attempting to extract an index from an invalid or uninitialized entity "
               "ID! You might want to check if id::is_valid(id)");
    return index;
}

constexpr id_t
generation(id_t id) {
    return (id >> detail::index_bits) & detail::generation_mask;
}

constexpr id_t
new_generation(id_t id) {
    const id_t generation{ id::generation(id) + 1 };
    // check if we don't exceed the max amount this unsigned type can hold -> e.g.
    // u8 -> 255
    // u16 -> 65535
    // u32 -> 4294967295

    // -1 because we count generations from 0. We have to check this
    ASSERT_MSG(generation < (((u64)1 << detail::generation_bits) - 1),
               "id::new_generation(id): New generation would exceed max generation count for current "
               "setup.");
    return index(id) | (generation << detail::index_bits);
}

#if DS_IS_DEBUG
namespace detail {
struct id_base {
    constexpr explicit id_base(id_t id) : m_id{ id } {}

    // for doing e.g. u32 id = ...
    constexpr operator id_t() const { return m_id; }

  private:
    id_t m_id;
};
} // namespace detail

// one constructor takes value, other initializes with invalid index.
#define DEFINE_TYPED_ID(name)                                                                                          \
    struct name final : id::detail::id_base {                                                                          \
        constexpr explicit name(id::id_t id) : id_base{ id } {}                                                        \
                                                                                                                       \
        constexpr name() : id_base{ 0 } {}                                                                             \
    };
#else
#define DEFINE_TYPED_ID(name) using name = id::id_t;
#endif

} // namespace ds::id