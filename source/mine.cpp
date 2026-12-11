#include "field.hpp"
#include "buffer.hpp"
#include "setup.hpp"
#include "colour.hpp"
#include "display.hpp"

int main()
{
    setupConsole();
    clearScreen();
    setGameMode();
    getQuickClearSettings();

    Field field;

    std::cout << hide_cursor; //shown again by restoreConsole() on exit

    while (true)
    {
        //each frame is drawn over the previous one, as clearing the screen flickers
        std::cout << cursor_home;

        dispBanner();
        field.drawField();
        dispFlagCounter();
        
        if (gameState != RUNNING)
            dispVictoryOrDefeat();
        else
            dispControls();

        writeBuf.disp();
        writeBuf.clear();
        std::cout << clear_below << std::flush; //erase what is left of a longer frame

        if (gameState == RUNNING)
            field.getMove();
        else
            break;
    }

    std::cout << endl
              << reset;

    return 0;
}