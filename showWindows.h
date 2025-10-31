#pragma once
#include <windows.h>
#include <graphics.h>
bool showGameOverDialog(bool isWin) 
{
    const char* title = isWin ? "恭喜获胜！" : "游戏结束";
    const char* message = isWin ?
        "你成功完成了数独！\n\n是否重玩：" :
        "错误次数已超出上限！\n\n是否重玩：";

    int result = MessageBox(GetHWnd(), message, title,
        MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON1);
    // IDYES = 重玩, IDNO = 退出
    return (result == IDYES);
}

