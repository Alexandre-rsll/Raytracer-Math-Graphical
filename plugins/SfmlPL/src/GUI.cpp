/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GUI
*/

#include "GUI.hpp"

#include <mutex>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Window/Event.hpp>


namespace SfmlPL {
    void GUI::start(core::IEngineAPI &api)
    {
        _logger.info() << "Starting GUI..." << std::endl;
        _thread = std::thread(&GUI::_guiLoop, std::ref(*this), std::ref(api));
        _isRunning = true;
        _logger.info() << "GUI started..." << std::endl;
    }

    void GUI::stop()
    {
        std::lock_guard guard(_threadMutex);
        if (_thread.has_value()) {
            _stopTrigger = true;
            _logger.info() << "Stopping GUI..." << std::endl;
            wait();
            _isRunning = false;
            _logger.info() << "GUI Stopped..." << std::endl;
            _stopTrigger = false;
        }
    }

    void GUI::_guiLoop(core::IEngineAPI &api)
    {
        sf::Image image;
        sf::Texture texture;
        sf::Sprite sprite;

        api.runOnMainThread([&]() {
            _logger.info() << "Creating window of size: " << api.getCanva().getWidth() << "x" << api.getCanva().getHeight() << std::endl;
            _window.create(sf::VideoMode{api.getCanva().getWidth(), api.getCanva().getHeight()}, "Raytracer");
            _window.setFramerateLimit(30);
        }).wait();

        while (_window.isOpen()) {
            api.runOnMainThread([&]() {
                sf::Event e;

                while (_window.pollEvent(e)) {
                    if (e.type == sf::Event::Closed) {
                        _stopTrigger = true;
                        break;
                    }
                }
            }).wait();

            if (_stopTrigger) {
                api.runOnMainThread([&]() {
                    _window.close();
                });
                break;
            }

            image.create(api.getCanva().getWidth(), api.getCanva().getHeight(), api.getCanva().getGrid());
            texture.loadFromImage(image);
            sprite.setTexture(texture);
            auto wSize = _window.getDefaultView().getSize();
            const float xScale = static_cast<float>(texture.getSize().x) / static_cast<float>(wSize.x);
            const float yScale = static_cast<float>(texture.getSize().y) / static_cast<float>(wSize.y);
            sprite.setScale(xScale, yScale);
            api.runOnMainThread([&]() {
                _window.clear(sf::Color::Black);
                _window.draw(sprite);
                _window.display();
            });
        }
        _isRunning = false;
    }

    void GUI::wait()
    {
        if (_thread.has_value() && _thread.value().joinable()) {
            _thread.value().join();
            _thread = std::nullopt;
        }
    }

    [[nodiscard]] bool GUI::isFinished() const
    {
        return !_window.isOpen() && !_isRunning;
    }
}
