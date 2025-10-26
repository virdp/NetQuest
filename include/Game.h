#ifndef _GAME_H_
#define _GAME_H_
#include <string>

class Game {
private:

    void show_menu() const;
    void handle_selection(char selection);
    void add_expense();
    void delete_expense();
    void view_expenses() const;
    void view_summary() const;
public:
    Game() = default;
    void run();
};

#endif // _GAME_H_
