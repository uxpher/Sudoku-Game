#include "sudoGame.h"

using namespace std;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) 
{
    // 创建并运行游戏
    SudokuGame game;
    game.run();
    return 0;
}
