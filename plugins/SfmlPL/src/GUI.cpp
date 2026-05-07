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
    void GUI::start(raytracer::IEngineAPI &api)
    {
        _logger.info() << "Starting GUI..." << std::endl;
        _thread = std::thread(&GUI::_guiLoop, std::ref(*this), std::ref(api));
        _logger.info() << "GUI started..." << std::endl;
    }

    void GUI::stop()
    {
        std::lock_guard guard(_threadMutex);
        if (_thread.has_value()) {
            _stopTrigger = true;
            _logger.info() << "Stopping GUI..." << std::endl;
            wait();
            _logger.info() << "GUI Stopped..." << std::endl;
            _stopTrigger = false;
        }
    }

    void GUI::_guiLoop(raytracer::IEngineAPI &api)
    {
        sf::Image image;
        sf::Texture texture;
        sf::Sprite sprite;

        _window.create(sf::VideoMode{1920, 1080}, "Raytracer");

        while (_window.isOpen()) {
            sf::Event e;

            while (_window.pollEvent(e)) {
                if (e.type == sf::Event::Closed) {
                    _window.close();
                    break;
                }
            }

            if (_stopTrigger) {
                _window.close();
                break;
            }
            image.create(api.getCanva().getWidth(), api.getCanva().getHeight(), api.getCanva().getGrid());
            texture.loadFromImage(image);
            sprite.setTexture(texture);
            _window.clear(sf::Color::Black);
            _window.draw(sprite);
            _window.display();
        }
    }

    void GUI::wait()
    {
        if (_thread.has_value() && _thread.value().joinable()) {
            _thread.value().join();
            _thread = std::nullopt;
        }
    }
}
