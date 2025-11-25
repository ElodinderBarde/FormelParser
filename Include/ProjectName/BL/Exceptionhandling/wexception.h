#pragma once
#include <exception>
#include <string>
namespace Messerli::Exceptions {

/// <summary>
/// Custom wide-character exception class.
/// </summary>
class wexception : public std::exception {

  public:
    explicit wexception(const std::wstring& msg) :
        wmsg(msg),
        utf8msg(utf16_to_utf8(msg))
    {
    }

    const char* what() const noexcept override
    {
        return utf8msg.c_str();
    }

    const std::wstring& wwhat() const noexcept
    {
        return wmsg;
    }

      private:
    std::wstring wmsg;
    std::string utf8msg;

    static std::string utf16_to_utf8(const std::wstring& s)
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
} // namespace Messerli::Exceptions
