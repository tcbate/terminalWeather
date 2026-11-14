//ncurses.hpp
//Thomas Bate
//ncurses wrapper for C++
//Yes, I know these exist and I am wanting to do it myself

#ifndef CURSES_HPP
#define CURSES_HPP

#include<string>
#include<ncurses.h>
#include<menu.h>
#include<vector>
#include"Menu.hpp"

class NCurses{
    public:
        NCurses();
        ~NCurses();
        int printText(std::string text, int row, int col);
        void displayMenu(std::vector<MenuItem> items, std::string title);
        void getCursorXY(int& x, int&y);
        void refresh();
        void showError(std::string text);
        
    private:
        std::string formatText(std::string text, size_t maxLength);
        size_t getNoLines(std::string text);
};

#endif



