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
        explicit TAccesser() = default;
        explicit TAccesser(std::unique_ptr<T> obj) : _ownedObj(std::move(obj)) {}
        explicit TAccesser(std::reference_wrapper<std::unique_ptr<T>> ref) : _ref(ref) {}

        ~TAccesser() = default;

        [[nodiscard]] const T &access() const
        {
            if (_ownedObj.has_value()) {
                return **_ownedObj;
            }
            if (_ref.has_value()) {
                return *_ref->get();
            }
            throw ProgramException("No material set");
        }

        [[nodiscard]] const T *ptr() const
        {
            if (_ownedObj.has_value()) {
                return _ownedObj.value().get();
            }
            if (_ref.has_value()) {
                return _ref.value().get().get();
            }
            return nullptr;
        }

        void set(std::unique_ptr<T> material)
        {
            _ownedObj = std::move(material);
            _ref = std::nullopt;
        }

        void set(std::reference_wrapper<std::unique_ptr<T>> material)
        {
            _ref = material;
            _ownedObj = std::nullopt;
        }

        TAccesser(const TAccesser &) = delete;
        TAccesser &operator=(const TAccesser &) = delete;
        TAccesser(TAccesser &&other) = delete;
        TAccesser &operator=(TAccesser &&other) = delete;

    private:
        std::optional<std::unique_ptr<T>> _ownedObj;
        std::optional<std::reference_wrapper<std::unique_ptr<T>>> _ref;
    };

}

#endif //RAYTRACER_TACCESSER_HPP
