/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MaterialAccesser
*/

#ifndef RAYTRACER_TACCESSER_HPP
    #define RAYTRACER_TACCESSER_HPP

    #include <memory>
    #include <optional>

    #include "core/ProgramException.hpp"

namespace core {

    template <typename T>
    class TAccesser {
    public:
        TAccesser() = default;
        explicit TAccesser(std::unique_ptr<T> obj) : _ownedObj(std::move(obj)) {}
        explicit TAccesser(const T *ptr) : _ptr(ptr) {}

        [[nodiscard]] const T &access() const
        {
            if (_ownedObj)
                return **_ownedObj;
            if (_ptr)
                return *_ptr;
            throw ProgramException("No object set");
        }

        [[nodiscard]] const T *ptr() const
        {
            if (_ownedObj)
                return _ownedObj->get();
            return _ptr;
        }

        void set(std::unique_ptr<T> obj)
        {
            _ownedObj = std::move(obj);
            _ptr = nullptr;
        }

        void set(const T *ptr)
        {
            _ownedObj = std::nullopt;
            _ptr = ptr;
        }

        TAccesser(const TAccesser &) = delete;
        TAccesser &operator=(const TAccesser &) = delete;
        TAccesser(TAccesser &&) = default;
        TAccesser &operator=(TAccesser &&) = default;

    private:
        std::optional<std::unique_ptr<T>> _ownedObj;
        const T *_ptr = nullptr;
    };


}

#endif //RAYTRACER_TACCESSER_HPP
