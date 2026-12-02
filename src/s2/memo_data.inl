
constexpr std::array<std::array<std::int16_t, 10>, 135> memoLineFlags{{
#include "s2/memo_page_flags.inl"
}};

struct ConditionalMemoLine {
    std::array<std::int32_t, 2> flags;
    std::array<const char *, 2> text;
    std::array<const char *, 2> ruby;
};
constexpr std::array<ConditionalMemoLine, 45> conditionalMemoLines{{
#include "s2/memo_conditional_lines.inl"
}};
