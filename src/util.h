#pragma once

#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace vf
{

/**
 *  Tip 12-1: Avoiding string allocations
 *
 *      When a string literal is passed to a const std::string& parameter, a temporary
 *      std::string is constructed, possibly causing a heap allocation. Use std::string_view
 *      to avoid an allocation.
 *
 *      Do not chain strings with +, which creates several temporary std::string objects.
 *      Default-construct a std::string (which does not allocate) then reserve(...) to
 *      allocate.
 */
inline void ensure(bool predicate, std::string_view sig, std::string_view message)
{
    if (predicate)
    {
        return;
    }

    std::string full;
    std::string_view sep { " - " };
    full.reserve(sig.size() + sep.size() + message.size());
    full.append(sig);
    full.append(sep);
    full.append(message);
    throw std::logic_error(full);
}

const std::string DIGITS_BASE_10 = "0123456789";
const std::string DIGITS_BASE_16 = "0123456789abcdefABCDEF";

std::string read_file(const std::filesystem::path& path);

/**
 *  @brief
 *      Return true if `str` begins with `prefix`, delimited by one of `delim`.
 *
 *  @example
 *      startswith("integer", "int")            => true
 *      startswith("integer", "int", " ")       => false
 *      startswith("int i", "int", " ")         => true
 */
bool startswith(std::string_view str, std::string_view prefix, std::string_view delim = "");

/**
 *  @brief
 *      Return true if `str` starts with a valid int and set `out` to the int.
 *
 *      If `base` is not nullptr and an integer is found, set `base`.
 *
 *  @example
 *      ```
 *      std::string_view out;
 *      int base;
 *      startswith_int("42abc", out, &base);    // true, out = "42", base = 10
 *      ```
 */
bool startswith_int(std::string_view str, std::string_view& out, int* base = nullptr);

/**
 *  @brief
 *      Split a string by a delimiter. Empty parts are kept.
 *
 *  @example
 *      split("hello", '.')             => { "hello" }
 *      split("a + b ", '+')            => { "a ", " b "}
 *      split("one,,two,three,", ',')   => { "one", "", "two", "three", ""}
 */
std::vector<std::string> split(const std::string& str, char delimiter);

/**
 *  @brief
 *      Return true if `str` starts with a valid float and set `out` to the float.
 */
bool startswith_float(std::string_view str, std::string_view& out);

inline bool is_one_of(std::string_view str, std::string_view any)
{
    return str.size() == 1 && str.find_first_of(any) != std::string_view::npos;
}

/**
 *  @brief
 *      Return `text` with non-printable characters replaced by a printable equivalent.
 *
 *      Common non-printables (eg, newline, tab) are replaced by a literal backslash and
 *      single character (newline -> \n, tab -> \t). Others are printed as hex (eg, EOT
 *      -> \x04).
 */
std::string sanitize(std::string_view text);

/**
 *  @brief
 *      The last slash-separated portion of the path.
 */
std::string name(const std::filesystem::path& path);

/**
 *  @brief
 *      The filename with the non-first dot and tail removed.
 */
std::string stem(const std::filesystem::path& path);

/**
 *  @brief
 *      Everything right of the non-first dot in the filename.
 */
std::string tail(const std::filesystem::path& path);

std::filesystem::path with_tail(const std::filesystem::path& path, const std::string& tail);

inline int to_int(size_t sz)
{
    if (sz > static_cast<size_t>(std::numeric_limits<int>::max()))
    {
        throw std::out_of_range("size exceeds int max");
    }
    return static_cast<int>(sz);
}

inline size_t to_sz(int value)
{
    if (value < 0)
    {
        throw std::out_of_range("Negative value cannot be converted to size_t");
    }
    return static_cast<size_t>(value);
}

};
