/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GUI
*/

#ifndef GUI_HPP
    #define GUI_HPP

    #include <thread>
    #include <SFML/Graphics/RenderWindow.hpp>

    #include <core/IEngineAPI.hpp>

namespace SfmlPL {

    class GUI {
    public:
        explicit GUI() : _isRunning(false) {};
        ~GUI()
        {
            stop();
        }

        void start(core::IEngineAPI &api);
        void stop();
        void wait();
        [[nodiscard]] bool isFinished() const;

    private:
        sf::RenderWindow _window;
        bool _stopTrigger{};
        std::optional<std::thread> _thread;
        logger::Logger _logger;
        std::mutex _threadMutex;
        bool _isRunning;

        void _guiLoop(core::IEngineAPI &api);
    };

}

#endif //GUI_HPP