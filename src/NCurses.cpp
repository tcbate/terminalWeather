#include<string>
#include<ncurses.h>
#include<menu.h>
#include<vector>
#include<iostream>
#include"curses.hpp"
#include"Menu.hpp"


NCurses::NCurses(){
    initscr();
    start_color();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);

    init_pair(1, COLOR_WHITE, COLOR_RED);
}

int NCurses::printText(std::string text, int row, int col){
    //This section gets the necessary values to create the pad
    int maxRows, maxColumns;
    getmaxyx(stdscr, maxRows,maxColumns);
    text = formatText(text,maxColumns);
    size_t noLines = getNoLines(text);

    if(noLines < maxRows - 3){
        noLines = maxColumns - 3;
    }

    //this section works with the pad itself
    WINDOW *displayPad = newpad(noLines+2, maxColumns);
    if(displayPad == NULL){
        endwin();
        exit(1);
    }
    int scrollRow = 0;
    if(mvwprintw(displayPad, row, col, "%s",text.c_str()) !=OK){
        exit(20);
    }
    while(true){
    if(prefresh(displayPad,scrollRow,0,0,0,maxRows-2,maxColumns-1) != OK){
        exit(21);
    };
    char c = wgetch(displayPad);
    switch(c) {
        case 'k':
            if (scrollRow == 0){
                break;
            }
            else {
                scrollRow--;
            }
            break;
        case 'j':
            if(scrollRow == noLines-maxRows-1){
                scrollRow = scrollRow;
            } else {
                scrollRow++;
            }
            break;

        case 'q':
            delwin(displayPad);
            return 0;
        }
    
    }
    return 0;
    
    }

void NCurses::displayMenu(std::vector<MenuItem> items, std::string title){
    bool selected = false;
    ::clear();
    std::vector<ITEM*> ncursesItems(items.size() + 1);
    ncursesItems[items.size()] = NULL;
    int maxRows, maxColumns;
    getmaxyx(stdscr, maxRows,maxColumns);

    int i = 0;
    for(MenuItem& item : items){
        ITEM* newItem = new_item(item.name.c_str(), item.description.c_str());
        if(!newItem){
            std::cerr<< "New Item failed";
            exit(1);
        }
        ncursesItems[i] = newItem;
        set_item_userptr(newItem, &item.payload);
        i++;
    }

    WINDOW *menuWindow = derwin(stdscr, maxRows-4, maxColumns, 3, 0);

    MENU *menu = new_menu(ncursesItems.data());
    set_menu_sub(menu, menuWindow);
    mvprintw(0,0,"%s",title.c_str());
    post_menu(menu);
    ::refresh();
//    wrefresh(menuWindow);

    while(!selected){
    int c = getch();
    switch(c){
        case 'j':
        case KEY_DOWN:
            menu_driver(menu, REQ_DOWN_ITEM);
  break;
        case 'k':
        case KEY_UP:
            menu_driver(menu, REQ_UP_ITEM);
            break;
        case 10: {
            selected = true;
            //dereference the user pointer
            ITEM *cur = current_item(menu);
            ItemPayload *usr = static_cast<ItemPayload *>(item_userptr(cur));
            Menu *currentMenu = usr->parentMenu;
            //access the action function, and pass
            //the arguement struct 
            currentMenu->action((void*)usr->data);
            //The menu display can be freed 
            break;}
    }
    }
    unpost_menu(menu);
    free_menu(menu);
    delwin(menuWindow);
    for(ITEM *item :ncursesItems){
        if (item != nullptr){
            free_item(item);
        }
        }
    }


NCurses::~NCurses(){
    endwin();
}

void NCurses::getCursorXY(int& col, int& row){
    getyx(stdscr, row, col);
}

void NCurses::refresh() {
    ::refresh();
    getch();//This belongs to whoever is actaully handling the program
}

std::string NCurses::formatText(std::string text, size_t maxLength){
    int lastSpaceIndex = 0;
    int lineLength = 1;
    for(int i = 0; i<text.size(); i++){
        char c = text[i];
        lineLength += 1;
        if (c == ' '){
            lastSpaceIndex = i;
        }
        if(c == '\n'){
            lineLength=0;
        }
        if(lineLength >= maxLength){
            text[lastSpaceIndex] = '\n';
            lineLength = i-lastSpaceIndex;
        }
    }
    return text;
}

size_t NCurses::getNoLines(std::string text){
    size_t noLines = 1;
    for(int i=0; i<text.size(); i++){
        if (text[i] == '\n'){
            noLines += 1;
        }
    }
    return noLines;
}

void NCurses::showError(std::string text){
    size_t noLines = getNoLines(text);
    std::string formattedText = formatText(text, COLS-2);

    WINDOW * errorWindow = newwin(noLines, COLS, 1, 0);
    wbkgd(errorWindow, COLOR_PAIR(1));
    formattedText.c_str();
    mvwprintw(errorWindow, 0, 0, "%s", formattedText.c_str());

    wrefresh(errorWindow);
    wgetch(errorWindow);
    delwin(errorWindow);
}
