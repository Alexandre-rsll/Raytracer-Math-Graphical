/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ProgramException
*/

#ifndef PROGRAMEXCEPTION_HPP
    #define PROGRAMEXCEPTION_HPP

    #include <exception>
    #include <sstream>
    #include <string>

class ProgramException : public std::exception {
public:
    explicit ProgramException(const std::string &msg) : _message(msg){}
    explicit ProgramException(const std::string &msg, const std::exception &reason) : _message(msg)
    {
        std::stringstream buf;

        buf << msg << std::endl << "Because:" << std::endl << reason.what();
        _message = buf.str();
    }

    [[nodiscard]] const char *what() const noexcept override
    {
        return _message.c_str();
    }

private:
    std::string _message;
};

#endif //PROGRAMEXCEPTION_HPP