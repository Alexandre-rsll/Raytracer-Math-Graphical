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
            return std::string(__PRETTY_FUNCTION__).substr(internal::FRONT_SIZE, sizeof(__PRETTY_FUNCTION__) - internal::BACK_SIZE - internal::FRONT_SIZE);
        }
    };
}

#endif //TYPENAMEHELPER_HPP