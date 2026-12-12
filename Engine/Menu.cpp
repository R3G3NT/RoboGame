#include "Menu.h"
#include <ncurses.h>

int Menu::ShowMenu(const std::string& title, const std::vector<std::string>& options) {
    int selected = 0;

    while (true) {
        erase();

        // Заголовок
        attron(A_BOLD);
        mvprintw(0, 0, "=== %s ===", title.c_str());
        attroff(A_BOLD);

        // Пункты меню
        for (int i = 0; i < options.size(); i++) {
            if (i == selected) {
                attron(A_REVERSE | A_BOLD);
                mvprintw(i + 2, 0, "%s", options[i].c_str());
                attroff(A_REVERSE | A_BOLD);
            }
            else {
                mvprintw(i + 2, 0, "%s", options[i].c_str());
            }
        }

        mvprintw(7, 0, "Use Arrow Keys / WASD to Navigate, Enter to Confirm.");

        refresh();

        int key = getch();

        switch (key) {
            case KEY_UP:
            case 'w':
            case 'W':
                selected = (selected - 1 + options.size()) % options.size();
                break;

            case KEY_DOWN:
            case 's':
            case 'S':
                selected = (selected + 1) % options.size();
                break;

            case '\n':
            case '\r':
            case KEY_ENTER:
                return selected + 1;

            case 27: // ESC
                return 0;
        }
    }
}

int Menu::ShowMainMenu() {
    return ShowMenu("ROBOGAME", {
        "New Game",
        "Load Game",
        "Exit"
    });
}

int Menu::ShowGameModeMenu() {
    return ShowMenu("SELECT GAME MODE", {
        "Fixed Levels",
        "Random Levels",
        "Infinite Mode",
        "Back"
    });
}
