/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GetTypeNameHelper
*/

#ifndef TYPENAMEHELPER_HPP
    #define TYPENAMEHELPER_HPP

    #include <cstdint>
    #include <cstring>
    #include <string>

    #ifdef _MSC_VER
        #define FUNC_NAME __FUNCSIG__
    #else
        #define FUNC_NAME __PRETTY_FUNCTION__
    #endif

namespace internal
{
    static constexpr std::uint32_t FRONT_SIZE = sizeof("static std::string helper::TypeNameHelper::getTypeName() [T = ") - 1u;
    static constexpr std::uint32_t BACK_SIZE = sizeof("]");
}

namespace helper {

    class TypeNameHelper {
    public:
        TypeNameHelper() = delete;
        ~TypeNameHelper() = default;

        template <typename T>
        static std::string getTypeName()
        {
            return std::string(FUNC_NAME).substr(internal::FRONT_SIZE, sizeof(FUNC_NAME) - internal::BACK_SIZE - internal::FRONT_SIZE);
        }
    };
}

#endif //TYPENAMEHELPER_HPP
