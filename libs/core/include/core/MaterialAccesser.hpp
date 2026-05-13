/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MaterialAccesser
*/

#ifndef RAYTRACER_MATERIALACCESSER_HPP
    #define RAYTRACER_MATERIALACCESSER_HPP

    #include <memory>
    #include <optional>

    #include "core/IMaterial.hpp"
    #include "core/ProgramException.hpp"

namespace core {

    class MaterialAccesser {
    public:
        explicit MaterialAccesser() = default;
        explicit MaterialAccesser(std::unique_ptr<IMaterial> material) : _ownedMaterial(std::move(material)) {}
        explicit MaterialAccesser(std::reference_wrapper<std::unique_ptr<IMaterial>> material) : _materialRef(material) {}

        ~MaterialAccesser() = default;

        [[nodiscard]] const IMaterial &access() const
        {
            if (_ownedMaterial.has_value()) {
                return **_ownedMaterial;
            }
            if (_materialRef.has_value()) {
                return *_materialRef->get();
            }
            throw ProgramException("No material set");
        }

        [[nodiscard]] const IMaterial *ptr() const
        {
            if (_ownedMaterial.has_value()) {
                return _ownedMaterial.value().get();
            }
            if (_materialRef.has_value()) {
                return _materialRef.value().get().get();
            }
            return nullptr;
        }

        void set(std::unique_ptr<IMaterial> material)
        {
            _ownedMaterial = std::move(material);
            _materialRef = std::nullopt;
        }

        void set(std::reference_wrapper<std::unique_ptr<IMaterial>> material)
        {
            _materialRef = material;
            _ownedMaterial = std::nullopt;
        }

        MaterialAccesser(const MaterialAccesser &) = delete;
        MaterialAccesser &operator=(const MaterialAccesser &) = delete;
        MaterialAccesser(MaterialAccesser &&other) = delete;
        MaterialAccesser &operator=(MaterialAccesser &&other) = delete;

    private:
        std::optional<std::unique_ptr<IMaterial>> _ownedMaterial;
        std::optional<std::reference_wrapper<std::unique_ptr<IMaterial>>> _materialRef;
    };

}

#endif //RAYTRACER_MATERIALACCESSER_HPP
