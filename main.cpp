#include "sudoGame.h"

using namespace std;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) 
{
	Texture tex;  // 贴图工具
    // 创建并运行游戏
    SudokuGame game(tex);
    game.run();
    return 0;
}
