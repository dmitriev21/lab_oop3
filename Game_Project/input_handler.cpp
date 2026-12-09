#include "input_handler.h"
#include <termios.h>
#include <unistd.h>

bool InputHandler::LoadBindings(const std::string& filename, ILogger* logger, std::string& out_warning) {
    return bindings_.LoadFromFile(filename, logger, out_warning);
}

Command InputHandler::ReadCommand() const {
    char buf = 0;
    termios old_settings{};
    termios new_settings{};

    tcgetattr(STDIN_FILENO, &old_settings);
    new_settings = old_settings;
    new_settings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
    if (read(STDIN_FILENO, &buf, 1) < 0) {
        buf = 0;
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);

    return bindings_.Resolve(buf);
}