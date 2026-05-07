/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GUI
*/

#ifndef GUI_HPP
    #define GUI_HPP

#include <semaphore>
#include <thread>
#include <SFML/Graphics/RenderWindow.hpp>

    #include "raytracer/IEngineAPI.hpp"

namespace SfmlPL {

    class GUI {
    public:
        explicit GUI() = default;
        ~GUI()
        {
            stop();
        }

        void start(raytracer::IEngineAPI &api);
        void stop();
        void wait();

    private:
        sf::RenderWindow _window;
        bool _stopTrigger;
        std::optional<std::thread> _thread;
        logger::Logger _logger;
        std::mutex _threadMutex;

        void _guiLoop(raytracer::IEngineAPI &api);
    };

}

#endif //GUI_HPP