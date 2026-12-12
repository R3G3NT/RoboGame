#ifndef MENU_H_
#define MENU_H_

#include <string>
#include <vector>

class Menu {
private:
    static int ShowMenu(const std::string& title, const std::vector<std::string>& options);

public:
    static int ShowMainMenu();
    static int ShowGameModeMenu();
};

#endif