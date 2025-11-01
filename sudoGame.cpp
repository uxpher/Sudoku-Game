#include "sudoGame.h"
#include "showWindows.h"
#include "texture.h"

bool SudokuGame::isValidPlacement(int row, int col, int num) 
{
    return board[row][col] == 0 &&
        isValidInRow(row, num) &&
        isValidInCol(col, num) &&
        isValidInBox(row - row % 3, col - col % 3, num);
}

bool SudokuGame::solveSudoku() 
{
    int row, col;

    // 如果没有空位置，数独已解决
    if (!findEmptyLocation(row, col)) return true;

    // 尝试数字1-9
    for (int num = 1; num <= 9; num++) 
    {
        if (isValidPlacement(row, col, num)) 
        {
            // 尝试放置数字
            board[row][col] = num;

            // 递归解决剩下的部分
            if (solveSudoku()) return true;

            // 如果失败，回溯
            board[row][col] = 0;
        }
    }
    return false;
}

void SudokuGame::generateSolution() 
{
    // 清空棋盘
    memset(board, 0, sizeof(board));

    // 填充对角线上的3个3x3宫格
    fillDiagonalBoxes();

    // 解决剩余部分
    solveSudoku();

    // 保存解决方案
    memcpy(solution, board, sizeof(board));
}

void SudokuGame::fillDiagonalBoxes() 
{
    for (int i = 0; i < 9; i += 3) 
    {
        fillBox(i, i);
    }
}

void SudokuGame::fillBox(int row, int col) 
{
    int num;
    for (int i = 0; i < 3; i++) 
    {
        for (int j = 0; j < 3; j++) 
        {
            do {
                num = rand() % 9 + 1;
            } while (!isValidInBox(row, col, num));

            board[row + i][col + j] = num;
        }
    }
}

void SudokuGame::createPuzzle(int difficulty) 
{
    // 复制解决方案到初始棋盘
    memcpy(initial, solution, sizeof(solution));
    memcpy(board, solution, sizeof(solution));

    // 根据难度确定要移除的数字数量
    int cellsToRemove;
    switch (difficulty) 
    {
    case 1: cellsToRemove = 40; break; // 简单
    case 2: cellsToRemove = 50; break; // 中等
    case 3: cellsToRemove = 60; break; // 困难
    default: cellsToRemove = 50;
    }

    // 随机移除数字
    int removed = 0;
    while (removed < cellsToRemove) 
    {
        int row = rand() % 9;
        int col = rand() % 9;

        if (initial[row][col] != 0) 
        {
            initial[row][col] = 0;
            board[row][col] = 0;
            removed++;
        }
    }

    // 标记固定格子
    for (int i = 0; i < 9; i++) 
    {
        for (int j = 0; j < 9; j++) 
        {
            fixed[i][j] = (initial[i][j] != 0);
        }
    }
}

bool SudokuGame::checkGameComplete() 
{
    for (int i = 0; i < 9; i++) 
    {
        for (int j = 0; j < 9; j++) 
        {
            if (board[i][j] != solution[i][j]) 
            {
                return false;
            }
        }
    }
    return true;
}

bool SudokuGame::isKeyPressed(int virtualKey) 
{
    return (GetAsyncKeyState(virtualKey) & 0x8000) != 0;
}

SudokuGame::SudokuGame(Texture text) 
{
    // 初始化图形窗口
    initgraph(800, 600);
    SetWindowText(GetHWnd(), "数独游戏");
	tex=text; // 贴图工具
    // 创建缓冲图像
    buffer = new IMAGE(800, 600);
    // 初始化游戏状态
    currentState = START_MENU;
    menuSelection = 0;
    selectedX = selectedY = 0;
    mistakes = 0;
    gameOver = false;
    currentDifficulty = 2; // 默认中等难度
    hintCount = MAX_HINTS;  //初始化提示次数
    memset(hintUsed, 0, sizeof(hintUsed));  //初始化提示标记
    hKeyPressed = false;

    // 初始化提示文字显示状态
    showHintEmptyText = false;  // 默认不显示
    hintEmptyTextTime = 0;      // 初始时间为0

    // 设置随机数种子
    srand(static_cast<unsigned int>(time(NULL)));

    generateNewGame(2);
}

void SudokuGame::drawBoard() 
{
    // 开始在缓冲图像上绘制
    SetWorkingImage(buffer);

    // 清空缓冲图像
    setbkcolor(RGB(240, 240, 240));  // 浅灰
    cleardevice();

    // 标题和难度显示
    settextcolor(BLUE);
    settextstyle(36, 0, _T("宋体"));
    outtextxy(300, 20, _T("数独游戏"));

    // 显示当前难度
    settextcolor(RGB(100, 100, 100));
    settextstyle(16, 0, _T("宋体"));
    const char* difficultyText = "";
    switch (currentDifficulty) 
    {
    case 1: difficultyText = "简单模式"; break;
    case 2: difficultyText = "中等模式"; break;
    case 3: difficultyText = "困难模式"; break;
    }
    char difficultyInfo[50];
    sprintf_s(difficultyInfo, "难度: %s", difficultyText);
    outtextxy(600, 60, difficultyInfo);

    // 错误计数
    settextstyle(20, 0, _T("宋体"));
    char mistakesText[50];
    sprintf_s(mistakesText, "错误: %d/%d", mistakes, MAX_MISTAKES - 1);
    outtextxy(600, 30, mistakesText);

    // 棋盘背景
    setfillcolor(WHITE);
    fillrectangle(50, 100, 500, 550);

    // 格子和数字
    for (int i = 0; i < 9; i++) 
    {
        for (int j = 0; j < 9; j++) 
        {
            int x = 50 + j * 50;
            int y = 100 + i * 50;

            // 格子背景
            if (i == selectedY && j == selectedX) 
            {
                setfillcolor(RGB(200, 230, 255)); // 选中时 浅蓝色
            }
            else if (fixed[i][j]) 
            {
                setfillcolor(RGB(240, 240, 240)); // 固定格子 浅灰色
            }
            else 
            {
                setfillcolor(WHITE);
            }
            fillrectangle(x, y, x + 50, y + 50);

            // 格子边框
            setlinecolor(BLACK);
            rectangle(x, y, x + 50, y + 50);

            // 数字
            if (board[i][j] != 0) 
            {
                if (fixed[i][j]) 
                {
                    settextcolor(BLACK); // 固定数字 黑色
                }
                else 
                {
                    if (board[i][j] == solution[i][j]) 
                    {
                        settextcolor(BLUE); // 正确（玩家输入数字） 蓝色
                    }
                    else 
                    {
                        settextcolor(RED);  // 错误（玩家输入数字） 红色
                    }
                }

                settextstyle(24, 0, _T("宋体"));
                char numStr[2];
                sprintf_s(numStr, "%d", board[i][j]);

                // 居中显示数字
                int textWidth = textwidth(numStr);
                int textHeight = textheight(numStr);
                int textX = x + (50 - textWidth) / 2;
                int textY = y + (50 - textHeight) / 2;

                outtextxy(textX, textY, numStr);
            }
        }
    }

    // 绘制粗线 分隔3x3宫格
    setlinestyle(PS_SOLID, 3);
    for (int i = 0; i <= 3; i++) 
    {
        line(50 + i * 150, 100, 50 + i * 150, 550);
        line(50, 100 + i * 150, 500, 100 + i * 150);
    }
    setlinestyle(PS_SOLID, 1);

    // 绘制提示次数（右上角）
    settextcolor(BLACK);
    settextstyle(20, 0, _T("宋体"));
    char hintStr[50];
    sprintf_s(hintStr, "剩余提示: %d/%d", hintCount, MAX_HINTS);
    outtextxy(600, 80, hintStr);  // 位置：x=600, y=50

    // 操作说明
    settextcolor(BLACK);
    settextstyle(14, 0, _T("宋体"));
    outtextxy(50, 560, _T("操作说明: 点击选择格子, 按1-9输入数字, 按0清除, 按R重新开始，按H提示"));

    // 贴图 圆头耄耋 2025/11/1
    if (mistakes >= 4) 
    {
        tex.load("hachimi\\haqi.jpg");
        tex.draw(600, 400);
    }
    else if (mistakes < 4 && mistakes>1)
    {
        tex.load("hachimi\\mild.jpg");
        tex.draw(600, 400);
    }
    else
    {
        tex.load("hachimi\\happy.jpg");
		tex.draw(600, 400);
    }


    // 游戏结束 显示
    if (gameOver) 
    {
        if (mistakes >= MAX_MISTAKES) 
        {
            isWin = false;
        }
        else 
        {
            isWin = true;
        }
    }

    // 绘制"提示次数已用完"文字（显示5秒）
    if (showHintEmptyText)
    {
        // 计算当前时间与开始显示时间的差值（毫秒）
        DWORD currentTime = GetTickCount();
        if (currentTime - hintEmptyTextTime <= 5000)  // 5000毫秒=5秒
        {
            settextcolor(RED);          // 红色文字醒目
            settextstyle(16, 0, _T("宋体"));  // 字体稍大
            outtextxy(50, 530, _T("提示次数已用完！"));  // 位置在操作说明上方
        }
        else
        {
            showHintEmptyText = false;  // 超过5秒，隐藏提示文字
        }
    }

    // 切换回屏幕并一次性显示
    SetWorkingImage(NULL);
    putimage(0, 0, buffer);
}

void SudokuGame::generateNewGame(int difficulty) 
{
    generateSolution();
    createPuzzle(difficulty);
    selectedX = selectedY = 0;
    mistakes = 0;
    gameOver = false;
    isWin = false;
    currentDifficulty = difficulty;
    //重置提示状态
    hintCount = MAX_HINTS;
    memset(hintUsed, 0, sizeof(hintUsed));

    // 立即隐藏提示文字
    showHintEmptyText = false;  // 强制不显示提示文字
    hintEmptyTextTime = 0;      // 重置时间标记
}

void SudokuGame::handleKey(int key) 
{
    if (gameOver || currentState != PLAYING) return;

    // 有选中的格子且不是固定格子
    if (!fixed[selectedY][selectedX]) 
    {
        if (key >= '1' && key <= '9') 
        {
            int num = key - '0';
            board[selectedY][selectedX] = num;

            // 检查输入是否正确
            if (num != solution[selectedY][selectedX]) 
            {
                mistakes++;
                if (mistakes >= MAX_MISTAKES) 
                {
                    gameOver = true;
                }
            }
            else 
            {
                // 如果正确，检查游戏是否完成
                if (checkGameComplete()) 
                {
                    gameOver = true;
                }
            }
        }
        else if (key == '0' || key == VK_DELETE) 
        {
            board[selectedY][selectedX] = 0;
        }
    }
    if (key == 'H' || key == 'h')
    {
        bool hintSuccess = generateHint();
        // 若提示失败（次数用完或无格子可提示）
        if (!hintSuccess)
        {
            showHintEmptyText = true;  // 标记需要显示提示文字
            hintEmptyTextTime = GetTickCount();  // 记录开始显示的时间（毫秒）
        }
        return;
    }
    
    // 处理功能键
    if (key == 'H' || key == 'h')
    {
        bool hintSuccess = generateHint();
        // 若提示失败（次数用完或无格子可提示）
        if (!hintSuccess)
        {
            showHintEmptyText = true;  // 标记需要显示提示文字
            hintEmptyTextTime = GetTickCount();  // 记录开始显示的时间（毫秒）
        }
        return;
    }
    switch (key) 
    {
    case 'r':
    case 'R':
        generateNewGame(currentDifficulty);
        break;
    case 's':
    case 'S':
        memcpy(board, solution, sizeof(solution));
        gameOver = true;
        break;
    case VK_ESCAPE:
        currentState = START_MENU; // 返回主菜单
        break;
    case VK_UP:
        if (selectedY > 0) selectedY--;
        break;
    case VK_DOWN:
        if (selectedY < 8) selectedY++;
        break;
    case VK_LEFT:
        if (selectedX > 0) selectedX--;
        break;
    case VK_RIGHT:
        if (selectedX < 8) selectedX++;
        break;
    }
}

void SudokuGame::run() 
{
    while (true) 
    {
        if (currentState == START_MENU) 
        {
            drawStartMenu();

            // 处理菜单输入
            if (isKeyPressed(VK_UP)) handleMenuInput(VK_UP);
            if (isKeyPressed(VK_DOWN)) handleMenuInput(VK_DOWN);
            if (isKeyPressed(VK_RETURN)) handleMenuInput(VK_RETURN);
            if (isKeyPressed('1')) handleMenuInput('1');
            if (isKeyPressed('2')) handleMenuInput('2');
            if (isKeyPressed('3')) handleMenuInput('3');
            if (isKeyPressed(VK_ESCAPE)) handleMenuInput(VK_ESCAPE);

            // 等待按键释放
            for (int key = VK_UP; key <= '3'; key++) 
            {
                if (isKeyPressed(key)) 
                {
                    while (isKeyPressed(key)) Sleep(5);
                }
            }
        }
        else if (currentState == PLAYING) 
        {
            drawBoard();

            if (gameOver) 
            {
                bool restart = showGameOverDialog(isWin);
                if (restart)
                    generateNewGame(currentDifficulty);
                else
                    currentState = START_MENU;
            }

            // 检查数字键
            for (int key = '1'; key <= '9'; key++) 
            {
                if (isKeyPressed(key)) 
                {
                    handleKey(key);
                    while (isKeyPressed(key)) Sleep(5);
                    break;
                }
            }

            // 检查功能键
            
            bool currentHState = isKeyPressed('H') || isKeyPressed('h');
            if (currentHState && !hKeyPressed)  // 仅在按键从"未按"到"按下"时触发
            {
                handleKey('h');
            }
            hKeyPressed = currentHState;  // 更新状态
            if (isKeyPressed('R')) handleKey('r');
            if (isKeyPressed('S')) handleKey('s');
            if (isKeyPressed(VK_ESCAPE)) handleKey(VK_ESCAPE);
            if (isKeyPressed('0')) handleKey('0');

            // 检查方向键
            if (isKeyPressed(VK_UP)) handleKey(VK_UP);
            if (isKeyPressed(VK_DOWN)) handleKey(VK_DOWN);
            if (isKeyPressed(VK_LEFT)) handleKey(VK_LEFT);
            if (isKeyPressed(VK_RIGHT)) handleKey(VK_RIGHT);

            // 处理鼠标输入
            if (MouseHit()) 
            {
                MOUSEMSG msg = GetMouseMsg();
                if (msg.uMsg == WM_LBUTTONDOWN) 
                {
                    handleClick(msg.x, msg.y);
                }
            }
        }

        Sleep(5);
    }
}

void SudokuGame::drawStartMenu() 
{
    SetWorkingImage(buffer);
    setbkcolor(RGB(30, 30, 60)); // 深蓝色背景
    cleardevice();

    // 绘制标题
    settextcolor(RGB(255, 215, 0)); // 金色
    settextstyle(72, 0, _T("宋体"));
    outtextxy(250, 80, _T("数独游戏"));

    // 绘制副标题
    settextcolor(RGB(200, 200, 255));
    settextstyle(24, 0, _T("宋体"));
    outtextxy(300, 180, _T("Sudoku: 别让耄耋哈气哟"));

    // 绘制难度选择标题
    settextcolor(WHITE);
    settextstyle(32, 0, _T("宋体"));
    outtextxy(320, 230, _T("选择难度"));

    // 绘制选项框
    setlinestyle(PS_SOLID, 3);
    setlinecolor(RGB(255, 215, 0));

    // 简单难度
    if (menuSelection == 0) 
    {
        setfillcolor(RGB(90, 90, 150)); // 选中状态
    }
    else 
    {
        setfillcolor(RGB(70, 70, 120));
    }
    fillrectangle(250, 300, 550, 350);
    rectangle(250, 300, 550, 350);

    // 中等难度
    if (menuSelection == 1) 
    {
        setfillcolor(RGB(90, 90, 150));
    }
    else 
    {
        setfillcolor(RGB(70, 70, 120));
    }
    fillrectangle(250, 370, 550, 420);
    rectangle(250, 370, 550, 420);

    // 困难难度
    if (menuSelection == 2) 
    {
        setfillcolor(RGB(90, 90, 150));
    }
    else 
    {
        setfillcolor(RGB(70, 70, 120));
    }
    fillrectangle(250, 440, 550, 490);
    rectangle(250, 440, 550, 490);

    // 退出
    if (menuSelection == 3) 
    {
        setfillcolor(RGB(90, 90, 150));
    }
    else 
    {
        setfillcolor(RGB(70, 70, 120));
    }
    fillrectangle(250, 510, 550, 560);
    rectangle(250, 510, 550, 560);

    // 绘制选项文字
    settextstyle(28, 0, _T("宋体"));

    // 简单
    if (menuSelection == 0) settextcolor(RGB(255, 215, 0));
    else settextcolor(WHITE);
    outtextxy(340, 305, _T("简单模式"));
    settextcolor(RGB(150, 255, 150));
    settextstyle(16, 0, _T("宋体"));
    outtextxy(367, 333, _T("(easy)"));

    // 中等
    settextstyle(28, 0, _T("宋体"));
    if (menuSelection == 1) settextcolor(RGB(255, 215, 0));
    else settextcolor(WHITE);
    outtextxy(340, 375, _T("中等模式"));
    settextcolor(RGB(255, 255, 150));
    settextstyle(16, 0, _T("宋体"));
    outtextxy(367, 403, _T("(mild)"));

    // 困难
    settextstyle(28, 0, _T("宋体"));
    if (menuSelection == 2) settextcolor(RGB(255, 215, 0));
    else settextcolor(WHITE);
    outtextxy(340, 445, _T("困难模式"));
    settextcolor(RGB(255, 150, 150));
    settextstyle(16, 0, _T("宋体"));
    outtextxy(367, 473, _T("(hard)"));

    // 退出
    settextstyle(28, 0, _T("宋体"));
    if (menuSelection == 3) settextcolor(RGB(255, 215, 0));
    else settextcolor(WHITE);
    outtextxy(340, 515, _T("退出游戏"));
	settextstyle(16, 0, _T("宋体"));
	outtextxy(367, 543, _T("(exit)"));

    // 绘制操作提示
    settextcolor(RGB(180, 180, 220));
    settextstyle(16, 0, _T("宋体"));
    outtextxy(280, 575, _T("使用 ↑↓ 键选择，Enter 键确认"));

    // 绘制耄耋
	tex.load("hachimi\\maodie.jpg");
	tex.draw(600,243);

	// 切换回屏幕并一次性显示
    SetWorkingImage(NULL);
    putimage(0, 0, buffer);
}

void SudokuGame::handleMenuInput(int key) 
{
    switch (key) 
    {
    case VK_UP:
        menuSelection = (menuSelection - 1 + 4) % 4;
        break;
    case VK_DOWN:
        menuSelection = (menuSelection + 1) % 4;
        break;
    case VK_RETURN: // Enter键
        if (menuSelection == 3) 
        {
            exit(0); // 退出游戏
        }
        else 
        {
            currentDifficulty = menuSelection + 1; // 1=简单, 2=中等, 3=困难
            currentState = PLAYING;
            generateNewGame(currentDifficulty);
        }
        break;
    case '1': // 快捷键
        currentDifficulty = 1;
        currentState = PLAYING;
        generateNewGame(1);
        break;
    case '2': // 快捷键
        currentDifficulty = 2;
        currentState = PLAYING;
        generateNewGame(2);
        break;
    case '3': // 快捷键
        currentDifficulty = 3;
        currentState = PLAYING;
        generateNewGame(3);
        break;
    case VK_ESCAPE:
        exit(0);
        break;
    }
}

bool SudokuGame::generateHint()
{
    if (hintCount <= 0) return false; // 无剩余提示次数

    // 收集所有未填写且未提示过的空白格子
    vector<pair<int, int>> emptyCells;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0 && !fixed[i][j] && !hintUsed[i][j]) {
                emptyCells.push_back(std::make_pair(i, j));
            }
        }
    }

    if (emptyCells.empty()) return false; // 没有可提示的格子

    // 随机选择一个格子作为提示
    int randomIdx = rand() % emptyCells.size();
    int row = emptyCells[randomIdx].first;
    int col = emptyCells[randomIdx].second;

    // 显示提示（填充正确答案）
    board[row][col] = solution[row][col];
    hintUsed[row][col] = true; // 标记为已提示
    hintCount--;               // 减少提示次数

    // 检查游戏是否完成（提示可能直接导致完成）
    if (checkGameComplete()) {
        gameOver = true;
        isWin = true;
    }

    return true;
}