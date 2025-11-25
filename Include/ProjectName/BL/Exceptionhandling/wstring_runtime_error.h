#pragma once
#include <stdexcept>
#include <string>

namespace Messerli::Exception {

/// <summary>
/// Custom wide-character runtime error class.
/// </summary>
class wstring_runtime_error : public std::runtime_error {
 
  public:
    explicit wstring_runtime_error(const std::wstring& msg) :
        std::runtime_error(Utf16ToUtf8(msg)),
        wmsg(msg)
    {
    }

    const std::wstring& wwhat() const noexcept
    {
        return wmsg;
    }
 private:
    std::wstring wmsg;

    static std::string Utf16ToUtf8(const std::wstring& s)
    {
        std::string out;
        out.reserve(s.size());

        for (wchar_t c : s) {
            uint32_t cp = static_cast<uint32_t>(c);

            if (cp <= 0x7F) {
                out.push_back(static_cast<char>(cp));
            } else if (cp <= 0x7FF) {
                out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
                out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
            } else {
                out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
                out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
                out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
            }
        }

        return out;
    }

};
} // namespace Messerli::Exception
