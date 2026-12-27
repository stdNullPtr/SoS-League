#pragma once
#include <algorithm>
#include <Windows.h>
#include <TlHelp32.h>
#include <string>
#include <memory>
#include <cstdint>
#include <optional>
#include <regex>
#include <string_view>
#include <type_traits>
#include <system_error>
#include "XorStr.h"

// This is a user-defined "deleter" which gets passed to our smart-pointer. 
//It is required because smart-pointers call "delete" by default and we need "CloseHandle". It is used on WINAPI HANDLES.

namespace win_raii
{
    // Meant for internal usage only.
    namespace detail
    {
        struct HandleDisposer
        {
            // We do "using pointer = HANDLE" because a unique_ptr will check for a "pointer" type on our deleter struct. 
            // This also allows us to pass "HANDLE" to our unique_ptr. If we didn't do this it will be the equivalent of HANDLE* which is "void**"
            // We could pass a regular "void" which would end up as "void*" but it's much cleaner to use the typedef defined in the windows headers.
            using pointer = HANDLE;

            // operator that gets called when our object is going to be destroyed.

            void operator()(HANDLE handle) const
            {
                // we check for both INVALID_HANDLE_VALUE and NULL as not all winapi functions will return INVALID_HANDLE_VALUE.
                if (handle != INVALID_HANDLE_VALUE && handle != nullptr)
                {
                    CloseHandle(handle);
                }
            }
        };

        // WINAPI HANDLE wrapped around a unique_ptr, inside "detail" as this is mean't for internal use.
        using unique_handle = std::unique_ptr<HANDLE, HandleDisposer>;
    }

    enum SafeMemory_Access
    {
        SafeMemory_AllAccess = PROCESS_ALL_ACCESS,
        SafeMemory_ReadAccess = PROCESS_VM_READ,
        SafeMemory_WriteAccess = PROCESS_VM_WRITE,
        SafeMemory_Operation = PROCESS_VM_OPERATION
    };

    class SafeMemory
    {
    public:
        // Acquires the process-id and opens the handle based on the process-name. 
        // Functions labled as "noexcept(false)" mean that it will throw a exception upon failure. Regular "noexcepts" are safe to use without any try/catch handling.
        struct ConstructProcessName
        {
        };

        struct ConstructWindowName
        {
        };

        struct ConstructProcessID
        {
        };

        explicit SafeMemory(std::wstring_view process_name, const SafeMemory_Access processFlags,
                            ConstructProcessName) noexcept(false)
        {
            // Acquire the handle in the constructor.
            const std::optional<std::uint32_t> process_id = this->AcquireProcessID(process_name);

            if (!process_id.has_value() || !this->AcquireProcessHandle(process_id.value(), processFlags) || !
                SetHandleInformation(this->m_processHandle.get(), HANDLE_FLAG_PROTECT_FROM_CLOSE,
                                     HANDLE_FLAG_PROTECT_FROM_CLOSE))
                throw std::system_error(GetLastError(), std::system_category(),
                                        xor("Failed to open a handle to the specified process. An error code has been returned"));

            this->m_processID = process_id.value();
        }

        // Acquires the process-id and opens the handle based on the window-name.
        explicit SafeMemory(const std::wstring& window_name, const SafeMemory_Access processFlags,
                            ConstructWindowName) noexcept(false)
        {
            // Acquire the handle in the constructor.
            const std::optional<std::uint32_t> process_id = this->AcquireProcessIDByWindowName(window_name);

            if (!process_id.has_value() || !this->AcquireProcessHandle(process_id.value(), processFlags) || !
                SetHandleInformation(this->m_processHandle.get(), HANDLE_FLAG_PROTECT_FROM_CLOSE,
                                     HANDLE_FLAG_PROTECT_FROM_CLOSE))
                throw std::system_error(GetLastError(), std::system_category(),
                                        xor("Failed to open a handle to the specified process. An error code has been returned"));

            this->m_processID = process_id.value();
        }

        // Opens the handle based on the process-id passed to the constructor.
        explicit SafeMemory(const std::uint32_t process_id, const SafeMemory_Access processFlags,
                            ConstructProcessID) noexcept(false)
        {
            if (!process_id || !this->AcquireProcessHandle(process_id, processFlags) || !SetHandleInformation(
                this->m_processHandle.get(), HANDLE_FLAG_PROTECT_FROM_CLOSE, HANDLE_FLAG_PROTECT_FROM_CLOSE))
                throw std::system_error(GetLastError(), std::system_category(),
                                        xor("Failed to open a handle to the specified process. An error code has been returned"));

            this->m_processID = process_id;
        }

        // Disables the copy ctor and copy assignment operator to ensure no copy of the object is created.
        // If a copy is made and the original one goes out of scope will be left with a invalid handle.
        // This shouldn't be copyable anyway since we are using a handle wrapped around a unique_ptr.
        // If it is intended for a function to take this object it should be passed by reference.
        SafeMemory(const SafeMemory&) = delete;
        SafeMemory& operator =(const SafeMemory&) = delete;
        ~SafeMemory() { SetHandleInformation(this->m_processHandle.get(), HANDLE_FLAG_PROTECT_FROM_CLOSE, NULL); }
    private:
        // Main handle that lives throughout until the object-lifetime is over.
        win_raii::detail::unique_handle m_processHandle;
        std::uint32_t m_processID = 0;
    private:
        // Acquires the process id by process-name.
        static std::optional<std::uint32_t> AcquireProcessID(std::wstring_view process_name) noexcept
        {
            PROCESSENTRY32W processEntry;
            const win_raii::detail::unique_handle snapshot_handle(CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0));

            if (snapshot_handle.get() == INVALID_HANDLE_VALUE)
                return std::nullopt;

            processEntry.dwSize = sizeof(PROCESSENTRY32W);

            if (Process32FirstW(snapshot_handle.get(), &processEntry))
            {
                while (Process32NextW(snapshot_handle.get(), &processEntry))
                {
                    if (process_name == processEntry.szExeFile)
                        return std::optional<std::uint32_t>(processEntry.th32ProcessID);
                }
            }
            return std::nullopt;
        }

        // Acquires the process id by the window-name.
        // We cannot use "c_str" to return a null-terminated character array like we would with a regular std::string.
        static std::optional<std::uint32_t> AcquireProcessIDByWindowName(const std::wstring& window_name) noexcept
        {
            DWORD temp_process_id = 0;

            const HWND window_handle(FindWindowW(nullptr, window_name.c_str()));

            if (window_handle == nullptr)
                return std::nullopt;

            if (GetWindowThreadProcessId(window_handle, &temp_process_id) == 0)
                return std::nullopt;

            return std::optional<std::uint32_t>(temp_process_id);
        }

        // Opens the specified handle.
        bool AcquireProcessHandle(const std::uint32_t process_id, const DWORD processFlags) noexcept
        {
            std::optional<win_raii::detail::unique_handle> processhandle =
                CreateProcessHandle(process_id, processFlags);

            if (!processhandle.has_value())
                return false;

            this->m_processHandle = std::move(processhandle.value());

            return true;
        }

        // Creates a handle.
        std::optional<detail::unique_handle> CreateProcessHandle(
            const std::uint32_t process_id, const DWORD processFlags) const noexcept
        {
            // Passes the ownership to the main handle.
            win_raii::detail::unique_handle processHandle(OpenProcess(processFlags, false, process_id));

            if (processHandle.get() == nullptr)
                return std::nullopt;

            return std::optional<win_raii::detail::unique_handle>(std::move(processHandle));
        }

    public:
        std::optional<std::uintptr_t> GetModuleBaseAddress(const std::wstring& module_name = L"") const noexcept
        {
            MODULEENTRY32W moduleEntry;

            const win_raii::detail::unique_handle snapshot_handle(
                CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, this->m_processID));

            if (snapshot_handle.get() == INVALID_HANDLE_VALUE)
                return std::nullopt;

            moduleEntry.dwSize = sizeof(MODULEENTRY32W);

            if (Module32FirstW(snapshot_handle.get(), &moduleEntry))
            {
                if (module_name.empty())
                {
                    return std::optional<std::uintptr_t>(reinterpret_cast<std::uintptr_t>(moduleEntry.modBaseAddr));
                }
                while (Module32NextW(snapshot_handle.get(), &moduleEntry))
                {
                    if (module_name == moduleEntry.szModule)
                    {
                        return std::optional<std::uintptr_t>(reinterpret_cast<std::uintptr_t>(moduleEntry.modBaseAddr));
                    }
                }
            }
            return std::nullopt;
        }

        std::optional<DWORD> GetModuleSize(const std::wstring_view module_name = L"") const noexcept
        {
            MODULEENTRY32W moduleEntry;

            const win_raii::detail::unique_handle snapshot_handle(
                CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, this->m_processID));

            if (snapshot_handle.get() == INVALID_HANDLE_VALUE)
                return std::nullopt;

            moduleEntry.dwSize = sizeof(MODULEENTRY32W);

            if (Module32FirstW(snapshot_handle.get(), &moduleEntry))
            {
                if (module_name.empty())
                {
                    return std::optional<DWORD>(moduleEntry.modBaseSize);
                }
                while (Module32NextW(snapshot_handle.get(), &moduleEntry))
                {
                    if (module_name == moduleEntry.szModule)
                    {
                        return std::optional<DWORD>(moduleEntry.modBaseSize);
                    }
                }
            }
            return std::nullopt;
        }

        static void StrReplaceAll(std::string& subject, const std::string& search, const std::string& replace)
        {
            size_t pos{0};
            while ((pos = subject.find(search, pos)) != std::string::npos)
            {
                subject.replace(pos, search.length(), replace);
                pos += replace.length();
            }
        }

    public:
        // RPM/WPM 
        template <typename T>
        std::optional<T> Read(const std::uintptr_t address_ptr) const noexcept(false)
        {
            T length;

            if ((!ReadProcessMemory(this->m_processHandle.get(), reinterpret_cast<void*>(address_ptr),
                                    std::addressof(length), sizeof(length), nullptr)))
            {
                return std::nullopt;
            }
            return length;
        }

        template <typename T>
        T ReadChecked(const std::uintptr_t address_ptr) const noexcept(false)
        {
            const std::optional<T> resultOpt{Read<T>(address_ptr)};
            if (!resultOpt.has_value())
                throw std::runtime_error(std::string(xor("Failed reading memory: ")) + std::to_string(GetLastError()));

            return resultOpt.value();
        }

        bool ReadBytes(void* buf, const std::uintptr_t address_ptr, const size_t bytes) const noexcept(false)
        {
            return !!ReadProcessMemory(this->m_processHandle.get(), reinterpret_cast<void*>(address_ptr), buf, bytes,
                                       nullptr);
        }

        std::string ReadStringPtr(const std::uintptr_t address_ptr) const noexcept(false)
        {
            const std::uintptr_t strAddress{ReadChecked<uint32_t>(address_ptr)};

            return ReadStringAddress(strAddress);
        }

        std::string ReadStringAddress(const std::uintptr_t address_ptr) const noexcept(false)
        {
            char buf[64];
            if (!ReadProcessMemory(this->m_processHandle.get(), reinterpret_cast<void*>(address_ptr),
                                   std::addressof(buf), sizeof buf, nullptr))
            {
                return std::string{};
            }

            buf[sizeof buf - 1] = '\0';
            // terminate just in case for some reason it isn't terminated before parsing to std::string but it should never happen
            return std::string(buf);
        }

        // Read-only by design
        /*template<typename T>
        bool Write(const std::uintptr_t address_ptr, const T& length) const noexcept
        {
            return !!WriteProcessMemory(this->m_processHandle.get(), reinterpret_cast<void*>(address_ptr), std::addressof(length), sizeof(length), 0);
        }*/

        // accepts ida-style, single and double question marks, lower case and uppercase
        // FindPattern(offsets::sGameVersion, 0x5, 0x0)
        uintptr_t FindPattern(std::string pat, const int offset, const int extra,
                              const uint32_t oExpectedSigLocation = 0x0, const std::wstring& moduleName = L"") const
        {
            pat.insert(0, " ");
            std::transform(pat.begin(), pat.end(), pat.begin(), tolower);
            StrReplaceAll(pat, " ??", " ?");
            StrReplaceAll(pat, " ?", " ??");
            StrReplaceAll(pat, " ", "");

            std::string pattern;

            for (unsigned int i{0}; i < pat.size(); i += 2)
            {
                std::string word = pat.substr(i, 2);
                if (word == "??")
                {
                    pattern += ".";
                }
                else
                {
                    const char c{static_cast<char>(strtol(word.c_str(), nullptr, 16))};
                    const std::string reservedChars{
                        '.', '+', '*', '?', '^', '$', '(', ')', '[', ']', '{', '}', '|', '\\'
                    };
                    if (reservedChars.find(c) != std::string::npos)
                    {
                        pattern += '\\';
                    }
                    pattern += c;
                }
            }

            const std::uintptr_t modBaseAddress{GetModuleBaseAddress(moduleName).value()};
            // TODO: make a loop that starts from a bunch of bytes before the expected location and attempt to read from there, increasing the starting point until we are able to make a read
            const uint32_t start{modBaseAddress + oExpectedSigLocation - 0x0};
            const uint32_t size{0x20};
            std::string bytes(size, ' ');

            ReadBytes(static_cast<void*>(bytes.data()), start, size);

            std::smatch sm;
            std::regex_search(bytes, sm, std::regex(pattern));

            if (sm.empty())
            {
                return 0x0;
            }

            uintptr_t address{static_cast<uintptr_t>(sm.position(0))};

            address += start + offset;
            address = ReadChecked<uint32_t>(address) + extra;
            return address;
        }
    };
}
